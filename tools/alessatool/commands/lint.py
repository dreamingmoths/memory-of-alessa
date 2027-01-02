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

class Diagnostic:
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

diagnostics = [
    EnumSwitchDiagnostic()
]

def query_diagnostics(ast_string: str):
    if not ast_string.strip():
        return

    ast_json = loads(ast_string)

    assert "kind" in ast_json, "unexpected clang ast format"

    kind = ast_json["kind"]
    assert kind == f"TranslationUnitDecl", \
        "expected top-level node to be a translation unit (kind = {kind})"

    for diagnostic in diagnostics:
        diagnostic.traverse(ast_json, diagnostic.check)
    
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
        print(f"linting {source_path}...")

        (stdout, stderr) = clang.compile(source_path)

        if len(stderr):
            errors.append((source_path, stderr))

        query_diagnostics(stdout)

    for error in errors:
        (source_path, stderr) = error
        print(f"🟠 {source_path}:")
        print(stderr)
