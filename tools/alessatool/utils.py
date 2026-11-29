import sys
from pathlib import Path
from io import TextIOBase
from subprocess import run
from os import stat, remove
from json import load as read_json
from collections.abc import Callable
from dataclasses import dataclass, field
from yaml import safe_load as safe_load_yaml

from constants import ASM, READELF_PATH, SRC, VSM

def normalize_object_path(path: Path, prefix_path: Path):
    '''
    Standardize an object file path. For example, if
    `path/to/src/folder/file.c.o` is passed, return
    `{prefix_path}/src/folder/file.c.o`.
    '''
    path_str = path.as_posix()
    if path_str.endswith(".c.o"):
        path_str = relative_to_name(path_str, SRC)
    elif path_str.endswith(".s.o"):
        path_str = relative_to_name(path_str, ASM)
    elif path_str.endswith(".o"):
        path_str = relative_to_name(path_str, VSM)
    else:
        raise Exception(f"unhandled object file extension: {path_str}")

    return (prefix_path / path_str).as_posix()

def relative_to_name(path_str: str, folder: str, include_base=True):
    '''
    Get path after and including a certain folder name. Similar to
    `Path.relative_to`, but works with a string instead of a known path.
    '''
    folder = f"{folder}/"
    result = path_str
    if folder in path_str:
        result = include_base and folder or ""
        result += path_str.split(folder, 1)[1]
    return result

def to_expected_path(base_path: str):
    '''
    Convert a compiled source file's object path to a corresponding expected
    path, assembled from an `.s` file of the same name.
    '''
    base_path = base_path.replace(".c.o", ".s.o")
    base_path = base_path.replace(f"{SRC}/", f"{ASM}/")
    return Path(base_path)

def to_source_path(base_path: str):
    '''
    Convert an assembled expected file's object path to a corresponding source
    path, compiled from an `.c` file of the same name.
    '''
    base_path = base_path.replace(".s.o", ".c.o")
    base_path = base_path.replace(f"{ASM}/", f"{SRC}/")
    return Path(base_path)

def ensure_path_and_write(output_path: Path, contents: str):
    output_path.parent.mkdir(exist_ok=True, parents=True)
    with open(output_path, "w") as f:
        f.write(contents)

def append_to_file(output_path: Path, contents: str):
    with open(output_path, "a") as f:
        f.write(contents)

def remove_file(path: Path):
    remove(path)

def get_file_size(file_path: Path):
    return stat(file_path).st_size

def hex_format(number: int) -> str:
    return f"0x{number:X}"

def get_target_platform():
    return sys.platform == "darwin" and "macos" or "linux"

def get_library_ext():
    return get_target_platform() == "macos" and "dylib" or "so"

@dataclass
class SplatSymbol:
    name: str
    addr: int
    duplicate_by_name: bool
    duplicate_by_addr: bool
    attributes: dict | None
    metadata: dict | None

@dataclass
class SplatSymbolAddrsAtlas:
    syms: list[SplatSymbol] = field(default_factory=list)
    syms_by_name: dict[str, SplatSymbol] = field(default_factory=dict)
    syms_by_addr: dict[int, SplatSymbol] = field(default_factory=dict)

def insert_into_atlas(atlas: SplatSymbolAddrsAtlas, name: str, addr: int, attributes=None, metadata=None):
    syms = atlas.syms
    syms_by_addr = atlas.syms_by_addr
    syms_by_name = atlas.syms_by_name

    duplicate_by_name = name in syms_by_name
    if duplicate_by_name:
        syms_by_name[name].duplicate_by_name = True

    duplicate_by_addr = addr in syms_by_addr
    if duplicate_by_addr:
        syms_by_addr[addr].duplicate_by_addr = True

    splat_symbol = SplatSymbol(
        name=name,
        addr=addr,
        duplicate_by_name=duplicate_by_name,
        duplicate_by_addr=duplicate_by_addr,
        attributes=attributes,
        metadata=metadata
    )

    syms_by_name[name] = splat_symbol
    syms_by_addr[addr] = splat_symbol

    syms.append(splat_symbol)

def parse_symbol_addrs(symbol_addrs: Path | TextIOBase,
                       atlas: SplatSymbolAddrsAtlas = None,
                       parse_attributes = False) -> SplatSymbolAddrsAtlas:
    atlas = atlas or SplatSymbolAddrsAtlas()
    syms = atlas.syms
    syms_by_name = atlas.syms_by_name
    syms_by_addr = atlas.syms_by_addr

    with open(symbol_addrs, "r") as symbol_addrs_file:
        symbol_addrs_lines: list[str] = symbol_addrs_file.readlines()

        for line in symbol_addrs_lines:
            line = line.strip()

            if not line or line.startswith("//"):
                continue

            statement, comment = line.split(";")
            name, addr_hex = statement.split("=")

            name = name.strip()
            addr_hex = addr_hex.strip().replace("0x", "").upper()
            addr = int(addr_hex, 16)

            attributes = None

            if parse_attributes:
                attributes = dict()
                key_value_pairs = comment.strip().split()
                for pair in key_value_pairs:
                    if ":" not in pair:
                        continue

                    (key, value) = pair.split(":")
                    if not key or not value:
                        continue

                    value = value.startswith("0x") \
                        and int(value, 16) \
                        or value.isnumeric() \
                        and int(value) or value
                    attributes[key] = value

            insert_into_atlas(atlas, name, addr, attributes)

    return atlas

key_weights = dict(
    type=1,
    size=2,
    align=3,
    default=666,
    allow_duplicated=999,
)
get_key_weight = lambda key : key in key_weights and key_weights[key] or key_weights["default"]

def _filter_and_sort_items(items):
    items = filter(lambda item : item[0] is not None and item[1] is not None, items)
    items = sorted(items, key=lambda item : get_key_weight(item[0]))
    return items

def write_symbol_addrs(
        atlas: SplatSymbolAddrsAtlas,
        justify=64,
        align=True,
        no_splat_relocs=False,
        exclude_jumptable_align=True
):
    symbol_addrs_lines = []

    for symbol in atlas.syms:
        attributes = symbol.attributes or dict()

        if symbol.duplicate_by_addr or symbol.duplicate_by_name:
            attributes["allow_duplicated"] = True
        else:
            attributes["allow_duplicated"] = None

        symbol_type = "type" in attributes and attributes["type"] or None
        is_jumptable = symbol.name.startswith("jtbl") or symbol_type == "jtbl"
        is_func = symbol_type == "func"

        if no_splat_relocs and not is_func:
            attributes["can_reference"] = False

        if align and not is_func:
            if not (is_jumptable and exclude_jumptable_align):
                if   symbol.addr & 0x7F == 0:
                    attributes["align"] = 128
                elif symbol.addr & 0x3F == 0:
                    attributes["align"] = 64
                elif symbol.addr & 0x0F == 0:
                    attributes["align"] = 16
            elif is_jumptable:
                attributes["type"] = "jtbl"

        line = f"{symbol.name:<64} = 0x{symbol.addr:08x};"
        if attributes:
            items = _filter_and_sort_items(attributes.items())
            attributes = " ".join(map(lambda item : ":".join(map(lambda value : str(value), item)), items))
            line += f" // {attributes}"

        symbol_addrs_lines.append(line)

    return "\n".join(symbol_addrs_lines) + "\n"

SYMTAB_READELF_FLAGS = ["-s", "--wide"]
SECTION_HEADER_READELF_FLAGS = ["-S"]

def read_symtab(filepath: Path | str, readelf_path: Path | str = READELF_PATH):
    proc = run([Path(readelf_path), *SYMTAB_READELF_FLAGS, Path(filepath).as_posix()], capture_output=True)
    if proc.returncode != 0:
        raise Exception(proc.stderr.decode())
    return proc.stdout.decode()

def read_section_headers(filepath: Path | str, readelf_path: Path | str = READELF_PATH):
    proc = run([Path(readelf_path), *SECTION_HEADER_READELF_FLAGS, Path(filepath).as_posix()], capture_output=True)
    if proc.returncode != 0:
        raise Exception(proc.stderr.decode())
    return proc.stdout.decode()

def parse_symtab_as_atlas(symtab_str: str) -> SplatSymbolAddrsAtlas:
    symtab_lines = symtab_str.splitlines()
    symtab = SplatSymbolAddrsAtlas()

    for line in symtab_lines:
        line = line.replace("<processor specific>: ", "")
        columns = line.split()

        if len(columns) != 8:
            continue

        (number, address, size, typeof, bind, visibility, sh_index, name) = columns

        if not number[0].isnumeric():
            continue

        attributes = dict(
            size=int(size, size.startswith("0x") and 16 or 10),
            type=typeof == "FUNC" and "func" or None
        )

        metadata = dict(sh_index=sh_index, visibility=visibility, bind=bind)

        insert_into_atlas(symtab, name, int(address, 16), attributes, metadata)

    return symtab

def parse_section_header_indices(section_headers_str: str):
    section_headers_lines = section_headers_str.splitlines()

    section_names_by_index = dict()

    for line in section_headers_lines:
        if "[" not in line: continue

        columns = line[line.index("[")+1:].strip().split()
        index = columns[0][:-1]

        if not index.isnumeric(): continue

        name = columns[1]
        section_names_by_index[index] = name

    return section_names_by_index

def get_configured_deduplications():
    undollar = lambda name, target :                    \
            "$" in name                                 \
                and target.endswith(name.split("$")[1]) \
                    and name.replace("$", "_")          \
                    or name.split("$")[0]               \
                or name

    transform_source_symbol_name =                   \
        lambda name, target : undollar(name, target) \
            .replace(".", "_")

    transform_target_symbol_name = \
        lambda name : name         \
            .replace(".", "_")     \
            .replace("$", "_")     \
            .rsplit("_0x", maxsplit=1)[0]

    return (transform_source_symbol_name, transform_target_symbol_name)

def atlas_diff(source: SplatSymbolAddrsAtlas, target: SplatSymbolAddrsAtlas):
    IGNORE_RODATA = True
    TRANSFORM_SYMBOLS = True
    VERBOSE = False
    FIX_ISSUES = True

    if TRANSFORM_SYMBOLS:
        (transform_source_symbol_name, transform_target_symbol_name) = get_configured_deduplications()
    else:
        transform_source_symbol_name = lambda name : name
        transform_target_symbol_name = lambda name : name

    source_syms = source.syms
    source_syms_by_addr = source.syms_by_addr
    source_syms_by_name = source.syms_by_name

    target_syms = target.syms
    target_syms_by_addr = target.syms_by_addr
    target_syms_by_name = target.syms_by_name

    for source_sym in source_syms:
        source_sym_name = source_sym.name
        source_sym_addr = source_sym.addr

        if not source_sym.duplicate_by_addr:
            if source_sym_addr in target_syms_by_addr:
                target_sym = target_syms_by_addr[source_sym_addr]

                target_sym_name = target_sym.name
                target_sym_addr = target_sym.addr

                if target_sym.duplicate_by_addr:
                    print("".join([
                        f"🟠 {source_sym_name} is the unique symbol at 0x{source_sym_addr:X}, ",
                        f"but {target_sym_name} is duplicated in target",
                    ]))
                    continue

                transformed_target_name = transform_target_symbol_name(target_sym_name)
                transformed_source_name = transform_source_symbol_name(source_sym_name, transformed_target_name) 

                if transformed_target_name != transformed_source_name \
                    and (not source_sym.name.startswith("@") or not IGNORE_RODATA):
                    print("".join([
                        f"🟠 {source_sym_name} is the unique symbol at 0x{source_sym_addr:X}, ",
                        f"but target has {target_sym_name} (transformed: {transformed_target_name} vs {transformed_source_name})",
                    ]))
                    continue

                if VERBOSE:
                    print(f"✅ address verified for {target_sym_name}!")

                if target_sym.attributes and "size" in target_sym.attributes:
                    target_size: int = target_sym.attributes["size"]
                else:
                    target_size = 0

                if source_sym.attributes and "size" in source_sym.attributes:
                    source_size: int = source_sym.attributes["size"]
                else:
                    source_size = 0

                if source_size and target_size != source_size:
                    print("".join([
                        f"🔴 size mismatch: {target_size} != {source_size} ",
                        f"({transformed_target_name} vs {transformed_source_name})",
                    ]))

                    if FIX_ISSUES and source_size:
                        if not target_sym.attributes:
                            target_sym.attributes = dict()
                        target_sym.attributes["size"] = source_size
                        print(target_sym)

                    continue

type AddressConversion = Callable[[int], int]

def get_to_vram_conversion(yaml: dict, rom=False) -> AddressConversion:
    '''
    From a parsed Splat YAML, get the function converting file offsets to
    virtual addresses.

    If `rom` is `True`, return a function assuming the binary has been
    `objcopy`'d (so do not subtract a start offset).
    '''

    vram_start, offset = _read_yaml_for_vram_conversion(yaml, rom)

    to_vram=lambda x, start=offset, vram=vram_start : x + vram - start

    return to_vram

def get_from_vram_conversion(yaml: dict, rom=False) -> AddressConversion:
    '''
    From a parsed Splat YAML, get the function converting virtual addresses to
    file offsets.

    If `rom` is `True`, return a function assuming the binary has been
    `objcopy`'d (so do not subtract a start offset).
    '''

    vram_start, offset = _read_yaml_for_vram_conversion(yaml, rom)

    to_vram=lambda x, start=offset, vram=vram_start : x - vram + start

    return to_vram

def _read_yaml_for_vram_conversion(yaml: dict, rom=False) -> tuple[int, int]:
    segments: list = yaml["segments"]
    first_code_segment = next(filter(lambda s : isinstance(s, dict) and s["type"] == "code", segments))
    file_start = first_code_segment["start"]
    vram_start = first_code_segment["vram"]
    offset = not rom and file_start or 0
    return vram_start, offset

def load_yaml(yaml_path: Path):
    with open(yaml_path) as yaml_file:
        yaml = safe_load_yaml(yaml_file)
    return yaml

def load_json(json_path: Path):
    with open(json_path) as json_file:
        json = read_json(json_file)
    return json

@dataclass
class ExecutableInfo:
    name: str
    atlas: SplatSymbolAddrsAtlas
    target_path: Path
    yaml_path: Path
    to_vram: Callable

type ExeInfoByName = dict[str, ExecutableInfo]

def get_exe_info_by_name(root: Path, main_name: str, filter=None, exe_info_by_name=None, parse_attributes=False):
    exe_info_by_name: dict[str, ExecutableInfo] = exe_info_by_name or dict()

    for yaml_path in root.glob("**/*.yaml"):
        yaml = load_yaml(yaml_path)

        yaml_opts = yaml["options"]
        if "basename" not in yaml_opts:
            continue

        basename = yaml_opts["basename"]
        if filter and filter != basename:
            continue

        target_path = Path(yaml_opts["target_path"])
        name = basename == main_name and "main" or target_path.name

        atlas = SplatSymbolAddrsAtlas()
        info = ExecutableInfo(
            name=name, 
            atlas=atlas,
            target_path=target_path,
            yaml_path=yaml_path,
            to_vram=get_to_vram_conversion(yaml, rom=True)
        )
        exe_info_by_name[name] = info

        sym_paths = "symbol_addrs_path" in yaml_opts and yaml_opts["symbol_addrs_path"] or "symbol_addrs.txt"
        sym_paths = isinstance(sym_paths, list) and sym_paths or [sym_paths]

        for sym_path in sym_paths:
            parse_symbol_addrs(root / sym_path, atlas, parse_attributes=parse_attributes)

    return exe_info_by_name

def parse_kind_defines(header_file_lines: str) -> dict:
    defines = dict()
    DEFINE_SEARCH_STRING = "#define"
    CHARA_KIND_SEARCH_STRING = "CHARA_KIND"

    for line in header_file_lines:
        line = line.strip()
        if not line:
            continue

        if line.startswith(DEFINE_SEARCH_STRING) and "0x" in line:
            line = line[len(DEFINE_SEARCH_STRING):].strip()
            symbol, value = line.split(" ", 1)

            if not symbol.endswith(CHARA_KIND_SEARCH_STRING):
                continue

            value = value[value.index("0x") + 2:]

            if not value.isalnum():
                continue

            defines[value] = symbol
    
    return defines
