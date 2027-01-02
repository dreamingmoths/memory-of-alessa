from abc import abstractmethod
from dataclasses import dataclass
from functools import cached_property
from pathlib import Path
from subprocess import run
from json import loads
from typing import Callable

from constants import INCLUDE, SRC

class ClangFrontend:
    '''
    Clang frontend wrapper to compile to AST JSON.
    '''

    ENCODING = "shift-jis"

    @cached_property
    def command_base(self) -> list[str]:
        return [
            self.path,
            "-Xclang",
            "-ast-dump=json",
            "-std=gnu89",
            "-fsyntax-only",
            "--target=mips64el",
            *[f"-I{include}" for include in self.includes]
        ]

    def __init__(self, path: str = "clang", includes: list[str] = []):
        self.path = path
        self.includes = includes

    def compile(self, source_path: str) -> tuple[str, str]:
        process = run(
            self.get_command(source_path),
            capture_output=True,
            encoding=self.ENCODING
        )
        return (process.stdout, process.stderr)

    def get_command(self, file_path: str) -> list[str]:
        return [*self.command_base, file_path]

@dataclass
class DiagnosticIssue:
    ast_node: dict
    from_this: str
    to_that: str

class Diagnostic:
    issues: list[DiagnosticIssue]

    def __init__(self):
        self.issues = []

    @abstractmethod
    def check(self, ast_node: dict):
        ...

    def traverse(self, ast_node: dict, node_callback: Callable[[dict], any]):
        node_callback(ast_node)

        if "inner" not in ast_node:
            return

        for descendant in ast_node["inner"]:
            self.traverse(descendant, node_callback)

    def search(self, ast_node: dict, node_callback: Callable[[dict], bool]) -> dict | None:
        result = node_callback(ast_node)

        if result:
            return ast_node

        if "inner" not in ast_node:
            return None

        for descendant in ast_node["inner"]:
            result = self.search(descendant, node_callback)
            if result:
                break

        return result

    def filter(self, result: list[dict], ast_node: dict, node_callback: Callable[[dict], bool]):
        node_result = node_callback(ast_node)
        if node_result:
            result.append(ast_node)

        if "inner" not in ast_node:
            return

        for descendant in ast_node["inner"]:
            self.filter(result, descendant, node_callback)

        return result


    def fix_issues(self, source_path: str):
        with open(source_path) as source_file:
            source_text = source_file.read()

        result = source_text
        edits  = []

        for issue in self.issues:
            range = issue.ast_node["range"]
            begin = range["begin"]["offset"]
            end   = range["end"]["offset"]

            sourcemapped_text = source_text[begin:end]

            if " " in sourcemapped_text:
                (left, right) = sourcemapped_text.rsplit(" ", maxsplit=1)
                right = " " + right
            else:
                left  = sourcemapped_text
                right = ""

            offset = 0

            diff = len(issue.to_that) - len(issue.from_this)
            edits.append({"at": begin + len(issue.to_that), "diff": diff})

            for edit in edits:
                if begin >= edit["at"]:
                    offset += edit["diff"]

            for edit in edits:
                pass

            replaced_text = left.replace(issue.from_this, issue.to_that)

            result = result[:offset + begin] + f"{replaced_text}{right}" + result[offset + end:]

        if result != source_text:
            with open(source_path, "w") as source_file:
                source_file.write(result)

class EnumSwitchDiagnostic(Diagnostic):
    def check(self, ast_node: dict):
        if not "kind" in ast_node:
            return

        kind = ast_node["kind"]

        if kind != "SwitchStmt":
            return

        decl_ref_expr = self.search(ast_node, lambda node : node["kind"] == "DeclRefExpr")

        if not decl_ref_expr:
            return

        special_names = ("glb_crd", "room_name")
        if decl_ref_expr["referencedDecl"]["name"] not in special_names:
            # print(decl_ref_expr)
            expr_type = decl_ref_expr["type"]
            if not "desugaredQualType" in expr_type:
                return
            if not expr_type["desugaredQualType"].startswith("enum "):
                return

        issues = []

        cases = self.filter([], ast_node, lambda node : node["kind"] == "CaseStmt")

        for case in cases:
            enum_expr = self.search(
                case,
                lambda node : node["kind"] == "DeclRefExpr" and node["referencedDecl"]["kind"] == "EnumConstantDecl"
            )
            if enum_expr is None:
                issues.append(case)

        if not len(issues):
            print("no switch/case issues found")
        else:
            print("issues found:")
            for issue in issues:
                print("*", issue["range"])

class TypeNameDiagnostic(Diagnostic):
    def check(self, ast_node: dict):
        if "type" not in ast_node: return
        if "kind" not in ast_node: return
        
        node_kind = ast_node["kind"]
        if not "Decl" in node_kind: return
        
        if "loc" not in ast_node: return
        if "includedFrom" in ast_node["loc"]: return

        node_type = ast_node["type"]
        if "qualType" not in node_type: return

        qual_type = node_type["qualType"]

        match qual_type:
            case "f32" | "u8" | "u16" | "u32" | "u64" | "s8" | "s16" | "s32" | "s64":
                result = node_type["desugaredQualType"]

            case "char":
                result = "s_char"

            case _:
                result = None

        if result is not None:
            result = result.replace("unsigned ", "u_")
            result = result.replace("signed", "")
            self.issues.append(
                DiagnosticIssue(
                    to_that=result,
                    ast_node=ast_node,
                    from_this=qual_type
                )
            )

def query_diagnostics(diagnostics: list[Diagnostic], ast_string: str, source_path: str):
    if not ast_string.strip():
        return

    ast_json = loads(ast_string)

    assert "kind" in ast_json, "unexpected clang ast format"

    kind = ast_json["kind"]
    assert kind == f"TranslationUnitDecl", \
        "expected top-level node to be a translation unit (kind = {kind})"

    for diagnostic in diagnostics:
        diagnostic.traverse(ast_json, diagnostic.check)
        diagnostic.fix_issues(source_path)
    
@dataclass
class LintArgs:
    project: str
    clang_path: str
    source_paths: list[str]

def lint_file(args: LintArgs):
    project = args.project
    clang   = ClangFrontend(
        includes=[INCLUDE, Path(project) / SRC, Path(project) / INCLUDE]
    )
    errors  = []

    for source_path in args.source_paths:
        diagnostics = [
            # EnumSwitchDiagnostic(),
            TypeNameDiagnostic()
        ]

        print(f"linting {source_path}...")

        (stdout, stderr) = clang.compile(source_path)

        if len(stderr) and "error:" in stderr.splitlines()[0]:
            print(f"🟠 {source_path}:")
            print(stderr)
            errors.append((source_path, stderr))

        query_diagnostics(diagnostics, stdout, source_path)
