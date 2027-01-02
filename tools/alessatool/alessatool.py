import argparse
from pathlib import Path
from constants import *

from commands.generate import GenerationArgs, split_yaml
from commands.extract import ExtractionArgs, extract_mfa
from commands.annotate import AnnotationArgs, annotate_asm
from commands.patch import PatchArgs, patch_relocations
from commands.merge import MergeArgs, merge_fragments
from commands.create import CreationArgs, create_overlay_yamls
from commands.debug import DebugArgs, debug_nonmatching
from commands.migrate import MigrateArgs, migrate_data
from commands.lint import LintArgs, lint_file

from commands.util import configure_util_parser

def extract(args: ExtractionArgs):
    extract_mfa(args)

def generate(args: GenerationArgs):
    split_yaml(args)

def annotate(args: AnnotationArgs):
    annotate_asm(args)

def patch(args: PatchArgs):
    patch_relocations(args)

def merge(args: MergeArgs):
    merge_fragments(args)

def create(args: CreationArgs):
    create_overlay_yamls(args)

def debug(args: DebugArgs):
    debug_nonmatching(args)

def migrate(args: MigrateArgs):
    migrate_data(args)

def lint(args: LintArgs):
    lint_file(args)

def main():
    parser = argparse.ArgumentParser(  
        description="memory of alessa cli utility"
    )
    subparsers = parser.add_subparsers(dest="command")

    parser.add_argument(
        "--quiet",
        dest="verbose",
        action="store_false",
    )
    parser.add_argument(
        "--verbose",
        dest="verbose",
        action="store_true",
    )

    extract_parser = subparsers.add_parser(
        "extract",
        help="extract mfa archives"
    )
    extract_parser.add_argument(
        "--archive-path",
        type=Path,
        default=f"{ROM}/{SERIAL}/{MFA_ARCHIVE}"
    )
    extract_parser.add_argument(
        "--output-dir",
        type=Path,
        default=f"{ROM}"
    )
    extract_parser.add_argument(
        "--verbose",
        type=bool,
        default=True
    )
    extract_parser.add_argument(
        "--overlay",
        help="print overlay header information in verbose mode",
        action="store_true"
    )
    extract_parser.set_defaults(func=extract)

    generate_parser = subparsers.add_parser(
        "generate",
        help="split yaml and generate artifacts from the result"
    )
    generate_parser.add_argument(
        "--config-path",
        type=Path,
        default=Path(CONFIG) / SERIAL,
        help="splat will be run from this directory"
    )
    generate_parser.add_argument(
        "--template-path",
        type=Path,
        default=Path(INCLUDE) / f"{SERIAL}.inc.lcf"
    )
    generate_parser.add_argument(
        "--lcf-output-path",
        type=Path,
        default=Path(LINKERS) / f"{SERIAL}.lcf"
    )
    generate_parser.add_argument(
        "--objdiff-output-path",
        type=Path,
        default="objdiff.json"
    )
    generate_parser.add_argument(
        "--build-path",
        type=Path,
        default=Path(BUILD) / SERIAL,
        help="path to build directory"
    )
    generate_parser.add_argument(
        "--main-executable-path",
        type=Path,
        default=Path(BUILD) / SERIAL / SERIAL,
        help="path to main executable file in build folder"
    )
    generate_parser.add_argument(
        "--no-lcf",
        action="store_true",
        help="don't generate a linker command file."
    )
    generate_parser.add_argument(
        "--no-dependencies",
        action="store_true",
        help="don't generate linker dependencies."
    )
    generate_parser.add_argument(
        "--no-objdiff",
        action="store_true",
        help="don't generate an `objdiff.json`."
    )
    generate_parser.add_argument(
        "--use-cache",
        default=False,
        action="store_true",
        help="use splache."
    )
    generate_parser.add_argument(
        "--make-full-disasm-for-code",
        default=False,
        action="store_true",
        help="(see splat documentation on this option)"
    )
    generate_parser.add_argument(
        "--bss-alignment",
        type=int,
        default=8,
        help="alignment value for the bss section (must be in decimal)"
    )
    generate_parser.add_argument(
        "yamls",
        type=Path,
        nargs="+",
        help="list of yamls to give to splat"
    )
    generate_parser.set_defaults(func=generate)

    annotate_parser = subparsers.add_parser(
        "annotate",
        help="decorate asm with line numbers"
    )
    annotate_parser.add_argument(
        "--vram-start",
        type=lambda x: x is None and None or int(x, 0),
        help="start of vram range",
        default=None
    )
    annotate_parser.add_argument(
        "--vram-end",
        type=lambda x: int(x, 0),
        help="end of vram range",
        default=None
    )
    annotate_parser.add_argument(
        "--elf-path",
        type=Path,
        default=Path("rom/SLUS_202.28/SLUS_202.28"),
        help="path to the elf file"
    )
    annotate_parser.add_argument(
        "--asm-path",
        type=Path,
        default=None,
        help="path to the asm file to annotate"
    )
    annotate_parser.add_argument(
        "--out-path",
        type=Path,
        default=Path("decorated.s"),
        help="path to write the annotated output"
    )
    annotate_parser.add_argument(
        "--stdout",
        action="store_true",
        help="ignore output path, write to stdout"
    )
    annotate_parser.add_argument(
        "--addr2line-path",
        type=Path,
        default=ADDR2LINE_PATH,
        help="path to addr2line"
    )
    annotate_parser.add_argument(
        "--line-file-path",
        type=Path,
        default=None,
        help="path to file containing line numbers, packed into unsigned shorts"
    )
    annotate_parser.add_argument(
        "--encoding",
        type=str,
        default="shift-jis"
    )
    annotate_parser.add_argument(
        "--tu",
        action="store_true",
        help="arrange each function into its own text section"
    )
    annotate_parser.set_defaults(func=annotate)

    patch_parser = subparsers.add_parser(
        "patch",
        help="regenerate reloc_addrs.txt"
    )
    patch_parser.add_argument(
        "--base-elf-path",
        type=Path,
        help="path to the compiled binary",
        required=True
    )
    patch_parser.add_argument(
        "--target-elf-path",
        type=Path,
        help="path to the target binary to match",
        required=True
    )
    patch_parser.add_argument(
        "--reloc-addrs-path",
        type=Path,
        help="path to existing reloc_addrs.txt",
        required=True
    )
    patch_parser.add_argument(
        "--output-path",
        type=Path,
        default="reloc_addrs.txt"
    )
    patch_parser.set_defaults(func=patch)

    merge_parser = subparsers.add_parser(
        "merge",
        help="merge `.d` or objdiff.json fragments"
    )
    merge_subparsers = merge_parser.add_subparsers(dest="mode")
    objdiff_merge_parser = merge_subparsers.add_parser(name="objdiff")
    objdiff_merge_parser.add_argument(
        "--objdiff-output-path",
        type=Path,
        default="objdiff.json"
    )
    objdiff_merge_parser.add_argument(
        "--categories-path",
        type=Path,
        default=None
    )
    objdiff_merge_parser.add_argument(
        "--project",
        type=str,
        required=True
    )
    objdiff_merge_parser.add_argument(
        "objdiff_fragments",
        type=Path,
        nargs="+",
        help="list of json files to merge"
    )
    merge_parser.set_defaults(func=merge)

    create_parser = subparsers.add_parser(
        "create",
        help="create yamls by parsing overlay headers"
    )
    create_parser.add_argument(
        "--output-path",
        type=Path
    )
    create_parser.add_argument(
        "--input-path",
        type=Path
    )
    create_parser.add_argument(
        "--executable-path",
        type=Path
    )
    create_parser.add_argument(
        "--template-yaml-path",
        type=Path
    )
    create_parser.add_argument(
        "--filename-mapping-path",
        type=Path,
        default=None,
        help="a json map of overlay filename to c file name"
    )
    create_parser.add_argument(
        "--template-symbol-addrs-path",
        type=Path,
        default=None,
        help="a symbol_addrs template (see overlay_symbol_addrs.txt)"
    )
    create_parser.set_defaults(func=create)

    debug_parser = subparsers.add_parser(
        "debug",
        help="troubleshoot issues when the build is not matching"
    )
    debug_parser.add_argument(
        "--project",
        default="silent-hill-3",
        help="name of the project to debug (e.g., `silent-hill-2`)"
    )
    debug_parser.add_argument(
        "--all",
        action="store_true",
        default=False,
        help="print all mismatches"
    )
    debug_parser.set_defaults(func=debug)

    migrate_parser = subparsers.add_parser(
        "migrate",
        help="migrate data to c"
    )
    migrate_parser.add_argument(
        "--project",
        default="silent-hill-3",
        help="name of the project folder to work in (e.g., `silent-hill-2`)"
    )
    migrate_group = migrate_parser.add_mutually_exclusive_group(required=True)
    migrate_group.add_argument(
        "--name",
        type=str,
        help="name of the symbol to migrate (must be in `PROJECT_DATA_CONFIG`)"
    )
    migrate_group.add_argument(
        "--update",
        action="store_true",
        help="update alessastruct and rebuild kaitai types"
    )
    migrate_group.add_argument(
        "--clean",
        action="store_true",
        help="clean alessastruct dependencies"
    )
    migrate_group.add_argument(
        "--asm-path",
        type=Path,
        help="path to the asm file to migrate (experimental)"
    )
    migrate_parser.add_argument(
        "--output-path",
        type=Path,
        default=Path("ctx.c"),
        help="path to output file"
    )
    migrate_parser.set_defaults(func=migrate)

    lint_parser = subparsers.add_parser(
        "lint",
        help="automatically detect and fix code diagnostics with clang"
    )
    lint_parser.add_argument(
        "--project",
        default="silent-hill-3",
        help="name of the project to debug (e.g., `silent-hill-2`)"
    )
    lint_parser.add_argument(
        "--clang-path",
        type=str,
        default="clang",
        help="path to a clang frontend binary"
    )
    lint_parser.add_argument(
        "source_paths",
        type=str,
        nargs="+",
        help="path to source file(s)"
    )
    lint_parser.set_defaults(func=lint)

    util_parser = subparsers.add_parser(
        "util",
        help="run general utilities"
    )
    configure_util_parser(util_parser)

    args = parser.parse_args()
    if hasattr(args, "func"):
        args.func(args)
    else:
        parser.print_help()

if __name__ == "__main__":
    main()
