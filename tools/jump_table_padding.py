"""Locate the end of a Ps2EeAs switch table in a cut level translation unit."""
import os
from pathlib import Path
import re
import struct
import tempfile

END_SYMBOL = "__rac3_switch_payload_end"
R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16 = 2, 5, 6
_RDATA = re.compile(r"(?m)^[ \t]*\.rdata[ \t]*$")
_OTHER_SECTIONS = re.compile(r"(?m)^[ \t]*\.(?:section|pushsection|popsection|previous|subsection|include|incbin)\b")
_TABLE = re.compile(
    r"(?m)^[ \t]*\.rdata[ \t]*\n[ \t]*\.align[ \t]+4[ \t]*\n"
    r"\$L\d+:[ \t]*\n(?P<words>(?:[ \t]*\.word[ \t]+\$L\d+[ \t]*\n)+)(?=[ \t]*\.text\b)"
)


def mark_end(assembly):
    """Give the assembler a local label after the last compiler-emitted word."""
    if ".rdata" not in assembly or END_SYMBOL in assembly or _OTHER_SECTIONS.search(assembly):
        return assembly
    if len(_RDATA.findall(assembly)) != 1:
        return assembly
    table = _TABLE.search(assembly)
    if not table or table["words"].count(".word") % 4 == 0:
        return assembly
    return assembly[:table.end()] + END_SYMBOL + ":\n" + assembly[table.end():]


def marked_size(symbols, section_index):
    local = [s for s in symbols if s["st_shndx"] == section_index]
    ends = [s["st_value"] for s in local if s.name == END_SYMBOL and s["st_info"]["bind"] == "STB_LOCAL"]
    if len(ends) == 1 and all(s.name == END_SYMBOL or s["st_value"] < ends[0] for s in local):
        return ends[0]
    return None


def link_size(obj, sec, at, values):
    """Use the emitted extent only when this object also reads the next level global."""
    data = sec["data"]
    size = len(data)
    end = sec.get("switch_end")
    if not end or len(obj["rodata"]) != 1 or sec["align"] != 16 or end % 4 or end >= size:
        return size
    if size != (end + 15) // 16 * 16 or any(data[end:]):
        return size
    if sec["relocs"] != [(off, R_MIPS_32, "§.text") for off in range(0, end, 4)]:
        return size
    if not any(v == at + end and re.fullmatch(r"D_L\d\d_[0-9A-Fa-f]{8}", name) for name, v in values.items()):
        return size
    for offset, kind, symbol in obj["relocs"]:
        if symbol != "§" + sec["name"]:
            continue
        if (kind not in (R_MIPS_HI16, R_MIPS_LO16) or offset < 0 or offset + 4 > len(obj["text"])
                or struct.unpack_from("<H", obj["text"], offset)[0]):
            return size
    return end


def link_copy(source, dest, section_name, end):
    """Shorten the ELF section header in the linker's copy. Preserve alignment and relocations."""
    from elftools.elf.elffile import ELFFile
    with open(source, "rb") as f:
        elf = ELFFile(f)
        if elf.elfclass != 32 or not elf.little_endian or elf["e_machine"] != "EM_MIPS" or elf["e_type"] != "ET_REL":
            raise ValueError("expected a little-endian MIPS ELF32 relocatable object")
        index = elf.get_section_index(section_name)
        if index is None or section_name not in (".rodata", ".rdata"):
            raise ValueError("no matching read-only section")
        sec = elf.get_section(index)
        symbols = elf.get_section_by_name(".symtab")
        if (end <= 0 or end % 4 or sec["sh_type"] != "SHT_PROGBITS" or sec["sh_flags"] & 7 != 2
                or sec["sh_addralign"] != 16 or sec["sh_size"] != (end + 15) // 16 * 16
                or end >= sec["sh_size"] or any(sec.data()[end:])
                or not symbols or marked_size(symbols.iter_symbols(), index) != end):
            raise ValueError("switch table has no verified terminal alignment padding")
        size_offset = elf["e_shoff"] + index * elf["e_shentsize"] + 20
        f.seek(0)
        data = bytearray(f.read())
    struct.pack_into("<I", data, size_offset, end)
    dest = Path(dest)
    dest.parent.mkdir(parents=True, exist_ok=True)
    fd, tmp = tempfile.mkstemp(dir=dest.parent)
    try:
        with os.fdopen(fd, "wb") as out:
            out.write(data)
        os.replace(tmp, dest)
    finally:
        Path(tmp).unlink(missing_ok=True)
    return str(dest)
