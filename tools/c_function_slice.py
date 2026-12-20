"""Copy one compiler-emitted function and its ELF relocations into a linkable slice."""
from pathlib import Path
import struct

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection


def verify_placement(obj, retail, address, gp, known):
    """Verify every instruction and relocation, including local symbols in the slice."""
    import level_symbols
    symbols = level_symbols.derive(obj["text"], retail, obj["relocs"], address, gp)
    for name, value in symbols.items():
        expected = address + obj["defined"][name] if name in obj["defined"] else known(name)
        if expected is not None and value != expected:
            raise ValueError("%s resolves to 0x%08X, expected 0x%08X" % (name, value, expected))


# relocation types whose field holds no addend when it is zero: R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16
NO_ADDEND = {2: 0xFFFFFFFF, 4: 0x03FFFFFF, 5: 0xFFFF, 6: 0xFFFF}
R_MIPS_HI16, R_MIPS_LO16 = 5, 6


def section_addend(relocations, at, text_data):
    """The addend of RELOCATIONS[AT] (a list of (r_offset, r_info)) as the linker reads it from
    the instruction fields: R_MIPS_32 the word, R_MIPS_26 the field times four, a R_MIPS_HI16 /
    R_MIPS_LO16 pair (the next LO16 after a HI16, the last HI16 before a LO16, against the same
    symbol) the high half plus the sign-extended low half. None when it cannot be read."""
    offset, info = relocations[at]
    kind, symbol = info & 0xFF, info >> 8

    def field(where, mask):
        return struct.unpack_from("<I", text_data, where)[0] & mask

    if kind == 2:
        return field(offset, 0xFFFFFFFF)
    if kind == 4:
        return field(offset, 0x03FFFFFF) << 2
    if kind == R_MIPS_HI16:
        lows = [o for o, i in relocations[at + 1:] if i & 0xFF == R_MIPS_LO16 and i >> 8 == symbol]
        high = offset
    elif kind == R_MIPS_LO16:
        highs = [o for o, i in relocations[:at] if i & 0xFF == R_MIPS_HI16 and i >> 8 == symbol]
        lows, high = [offset], highs[-1] if highs else None
    else:
        return None
    if not lows or high is None:
        return None
    low = field(lows[0], 0xFFFF)
    return ((field(high, 0xFFFF) << 16) + low - (0x10000 if low & 0x8000 else 0)) & 0xFFFFFFFF


def slice_text_function(source, destination, name, size, calls_out=False, function_addends=False):
    """Keep an isolated .text symbol with its relocation addends unchanged.

    Decline a slice with allocated data or relocations that depend on bytes
    outside the function, including .text section-relative addends.

    CALLS_OUT (a native NTSC-U function compiled after others of its unit,
    config/us/joins.txt): a relocation against a global function defined
    elsewhere in the object, whose field holds no addend, stays a reference to
    that symbol, undefined in the slice; the build resolves it by name, as any
    other external, and checks its value at every placement.

    FUNCTION_ADDENDS (a function compiled in its whole source file, tools/c_objects.py): the
    assembler writes a reference to a function defined earlier in the same file as one against
    .text, the function's offset as the addend in the field (`jal .text+0x1D0`, `%hi(.text)`).
    Such a relocation (R_MIPS_32, R_MIPS_26 or a R_MIPS_HI16/R_MIPS_LO16 pair) whose addend is
    exactly the start of a global function elsewhere in the object becomes a reference to that
    function with no addend in its field, which links to the same bytes; the build resolves and
    checks the name as with CALLS_OUT. Empty relocation sections (SN's assembler leaves an empty
    .rela.text) hold nothing and are ignored.
    """
    with open(source, "rb") as stream:
        elf = ELFFile(stream)
        if (elf.elfclass != 32 or not elf.little_endian or elf["e_machine"] != "EM_MIPS"
                or elf["e_type"] != "ET_REL" or elf["e_shentsize"] != 40):
            raise ValueError("expected a little-endian MIPS ELF32 relocatable object")

        text_index = elf.get_section_index(".text")
        symbol_index = elf.get_section_index(".symtab")
        if text_index is None or symbol_index is None:
            raise ValueError("the compiler object needs .text and .symtab")
        text = elf.get_section(text_index)
        symtab = elf.get_section(symbol_index)
        candidates = symtab.get_symbol_by_name(name) or []
        if len(candidates) != 1:
            raise ValueError("the compiler object needs one definition of the requested symbol")
        function = candidates[0]
        begin = function["st_value"]
        end = begin + size
        if (text["sh_type"] != "SHT_PROGBITS" or text["sh_flags"] & 6 != 6
                or symtab["sh_type"] != "SHT_SYMTAB" or symtab["sh_entsize"] != 16
                or function["st_shndx"] != text_index or function["st_info"]["type"] != "STT_FUNC"
                or function["st_info"]["bind"] == "STB_LOCAL"
                or function["st_size"] != size or size <= 0 or size % 4 or begin % 4
                or end > text["sh_size"]):
            raise ValueError("the compiler symbol does not cover the expected function")

        sections = list(elf.iter_sections())
        if any(sec["sh_flags"] & 2 and sec["sh_size"] for i, sec in enumerate(sections)
               if i != text_index):
            raise ValueError("a text-only slice cannot preserve the compiler object's allocated data")
        symbols = list(symtab.iter_symbols())
        text_symbols = [s for s in symbols if s["st_shndx"] == text_index]
        if any(s.name != name and s["st_info"]["type"] != "STT_SECTION"
               and s["st_value"] < end and s["st_value"] + max(1, s["st_size"]) > begin
               and (s["st_info"]["type"] == "STT_FUNC" or s["st_info"]["bind"] != "STB_LOCAL")
               for s in text_symbols):
            raise ValueError("another exported symbol or function shares the requested .text span")

        retained_relocations = {}
        text_data = text.data()
        cleared = []                 # (offset in .text, field mask) of the addends moved to a symbol
        starts = {s["st_value"]: i for i, s in enumerate(symbols)
                  if s["st_shndx"] == text_index and s["st_info"]["type"] == "STT_FUNC"
                  and s["st_info"]["bind"] != "STB_LOCAL" and s.name
                  and (s["st_value"] + s["st_size"] <= begin or s["st_value"] >= end)}
        for index, sec in enumerate(sections):
            if not isinstance(sec, RelocationSection):
                continue
            if not sec["sh_size"]:
                continue
            if (sec["sh_info"] != text_index or sec["sh_link"] != symbol_index
                    or sec["sh_type"] != "SHT_REL" or sec["sh_entsize"] != 8):
                raise ValueError("the object has relocations outside its .text symbol table")
            retained = bytearray()
            pairs = [(rel["r_offset"], rel["r_info"]) for rel in sec.iter_relocations()]
            for at, rel in enumerate(sec.iter_relocations()):
                address = rel["r_offset"]
                info = rel["r_info"]
                if not begin <= address < end:
                    continue
                if address % 4:
                    raise ValueError("an unaligned relocation is inside the function")
                sym_index = rel["r_info_sym"]
                target = symbols[sym_index]
                if target["st_shndx"] == text_index and (target["st_info"]["type"] == "STT_SECTION"
                        or not begin <= target["st_value"] < end
                        or target["st_value"] + target["st_size"] > end):
                    field = struct.unpack_from("<I", text_data, address)[0]
                    outside_call = (calls_out and target["st_info"]["type"] == "STT_FUNC"
                                    and target["st_info"]["bind"] != "STB_LOCAL"
                                    and (target["st_value"] + target["st_size"] <= begin
                                         or target["st_value"] >= end)
                                    and rel["r_info_type"] in NO_ADDEND
                                    and field & NO_ADDEND[rel["r_info_type"]] == 0)
                    addend = (section_addend(pairs, at, text_data)
                              if function_addends and target["st_info"]["type"] == "STT_SECTION"
                              and rel["r_info_type"] in NO_ADDEND else None)
                    if addend in starts:
                        # the same reference, made against the function's own symbol
                        info = (starts[addend] << 8) | rel["r_info_type"]
                        cleared.append((address, NO_ADDEND[rel["r_info_type"]]))
                    elif not outside_call:
                        raise ValueError("a relocation depends on .text outside the isolated function")
                retained += struct.pack("<II", address-begin, info)
            retained_relocations[index] = retained

        stream.seek(0)
        data = bytearray(stream.read())
        for address, mask in cleared:
            at = text["sh_offset"] + address
            struct.pack_into("<I", data, at, struct.unpack_from("<I", data, at)[0] & ~mask & 0xFFFFFFFF)
        header = elf["e_shoff"] + text_index*elf["e_shentsize"]
        struct.pack_into("<II", data, header+16, text["sh_offset"]+begin, size)
        for index, relocs in retained_relocations.items():
            header = elf["e_shoff"] + index*elf["e_shentsize"]
            offset = sections[index]["sh_offset"]
            data[offset:offset+len(relocs)] = relocs
            struct.pack_into("<I", data, header+20, len(relocs))

        for index, symbol in enumerate(symbols):
            if symbol["st_shndx"] != text_index or symbol["st_info"]["type"] == "STT_SECTION":
                continue
            offset = symtab["sh_offset"] + index*symtab["sh_entsize"]
            if begin <= symbol["st_value"] < end:
                struct.pack_into("<I", data, offset+4, symbol["st_value"]-begin)
            else:
                # Keep symbol indices stable for the retained relocations.
                struct.pack_into("<II", data, offset+4, 0, 0)
                section = 0xFFF1 if symbol["st_info"]["bind"] == "STB_LOCAL" else 0
                struct.pack_into("<H", data, offset+14, section)

    Path(destination).write_bytes(data)
