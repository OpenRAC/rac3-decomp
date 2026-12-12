"""Isolate one function and its relocations from a Sony level object."""
from pathlib import Path
import struct

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

R32, R26, HI16, LO16 = 2, 4, 5, 6
LOW16 = 0xFFFF
LOW26 = 0x3FFFFFF
TABLE_LOW_OPS = (9, 0x23)  # addiu or lw


def word(blob, at):
    return struct.unpack_from("<I", blob, at)[0]


def replace_word_field(blob, at, mask, value):
    current = word(blob, at)
    struct.pack_into("<I", blob, at, (current & ~mask) | (value & mask))


def signed_half(half):
    return (half & 0x7FFF) - (half & 0x8000)


def function_relocations(records, text, begin, end, sections=()):
    """Keep a HI16 before its equivalent LO16 when ee-as paired it across functions."""
    # MIPS REL takes the low addend of each HI16 from the next LO16 for
    # that symbol in relocation order. ee-as can interleave uses of a
    # global across a unit. Only substitute a local low with the same addend.
    next_low = {}
    kept = []
    pending = {}
    for rec in reversed(records):
        at, kind, symbol = rec
        if kind == LO16:
            next_low[symbol] = at
        if not begin <= at < end:
            continue
        if kind == HI16:
            low = next_low.get(symbol)
            if low is None:
                raise ValueError("incomplete HI16/LO16 pair in original object")
            if not begin <= low < end:
                if symbol in sections or low % 4 or not 0 <= low <= len(text) - 4:
                    raise ValueError("invalid cross-function HI16/LO16 pair")
                pending.setdefault(symbol, []).append((rec, word(text, low) & LOW16))
                continue
        kept.append(rec)
    kept.reverse()
    if not pending:
        return kept
    ordered = []
    for rec in kept:
        at, kind, symbol = rec
        if kind == LO16 and symbol in pending:
            for high, addend in reversed(pending.pop(symbol)):
                if word(text, at) & LOW16 != addend:
                    raise ValueError("cross-function HI16 has a different low addend")
                ordered.append(high)
        ordered.append(rec)
    if pending:
        raise ValueError("cross-function HI16 lacks a local LO16")
    return ordered


def select_jump_table(relocs, rodata, text_section_symbol, begin, end, alignment,
                      text_relocs, text, ro_symbol):
    if any(at % 4 or at + 4 > len(rodata) or (kind, sym) != (R32, text_section_symbol)
           for at, kind, sym in relocs):
        raise ValueError("unsupported jump table relocation")
    touched = {at for at, _, _ in relocs}
    if len(touched) != len(relocs):
        raise ValueError("overlapping jump table relocations")
    if (len(rodata) % 4 or any(word(rodata, at) % 4 or word(rodata, at) >= len(text) for at in touched)
            or any(word(rodata, at) for at in range(0, len(rodata), 4) if at not in touched)):
        raise ValueError("read-only data is not a set of jump tables and zero padding")

    # Each whole-run address load identifies a table boundary independently of the
    # values that table holds. Exclude the LO16 of each paired reference.
    references = {}
    remaining = set(i for i, (_, _, symbol) in enumerate(text_relocs) if symbol == ro_symbol)
    for i in sorted(remaining):
        if i not in remaining:
            continue
        hi, lo, start = section_pair(text_relocs, i, text, ".rodata", low_ops=TABLE_LOW_OPS)
        if start % alignment or not 0 <= start < len(rodata):
            raise ValueError("misaligned jump table reference")
        if (begin <= hi < end) != (begin <= lo < end):
            raise ValueError("jump table reference crosses a function boundary")
        references.setdefault(start, set()).add(begin <= hi < end)
        remaining.remove(i)
        remaining.remove(i + 1)
    starts = sorted(references)
    if not starts or starts[0] != 0:
        raise ValueError("read-only data has no first jump table reference")
    selected = [(first, owners) for first, owners in references.items() if True in owners]
    if selected and (len(selected) != 1 or selected[0][1] != {True}):
        raise ValueError("selected function must own one jump table exclusively")
    # A sibling can be the only function with a switch. Still check every
    # table and reject any target that would enter the selected function.
    selected_start = selected[0][0] if selected else None
    selected_span = None
    for first, after in zip(starts, starts[1:] + [len(rodata)]):
        entries = sorted(at for at in touched if first <= at < after)
        limit = entries[-1] + 4 if entries else first
        padding = (-limit) % alignment
        if not entries or entries != list(range(first, limit, 4)) or (
                after - limit != (padding if after < len(rodata) else 0)):
            raise ValueError("jump table is incomplete or has unsupported padding")
        if any((begin <= word(rodata, at) < end) != (first == selected_start) for at in entries):
            raise ValueError("jump table contains a target from the wrong function")
        if first == selected_start:
            selected_span = first, limit
    return selected_span


def section_pair(relocs, index, payload, section, low_ops=(9,)):
    at, kind, sym = relocs[index]
    if kind != HI16 or index + 1 >= len(relocs):
        raise ValueError("orphan section-relative half")
    other, second, other_sym = relocs[index + 1]
    if at % 4 or other % 4 or other + 4 > len(payload) or at >= other:
        raise ValueError(f"unaligned or out-of-order {section} relocation")
    hi, lo = word(payload, at), word(payload, other)
    if ((second, other_sym) != (LO16, sym)
            or hi >> 26 != 0x0F or lo >> 26 not in low_ops or (hi >> 16 & 31) != (lo >> 21 & 31)):
        raise ValueError(f"unsupported {section} HI16/LO16 pair")
    return at, other, ((hi & LOW16) << 16) + signed_half(lo & LOW16)


def isolate(source, destination, name, size, sibling_is_known, verify_original=None):
    data = bytearray(Path(source).read_bytes())
    with Path(source).open("rb") as stream:
        elf = ELFFile(stream)
        if (elf.elfclass, elf.little_endian, elf["e_machine"], elf["e_type"], elf["e_shentsize"]) != (
                32, True, "EM_MIPS", "ET_REL", 40):
            raise ValueError("requires MIPS ELF32 relocatable object")
        sections = list(elf.iter_sections())
        text_id = elf.get_section_index(".text")
        symtab_id = elf.get_section_index(".symtab")
        ro_id = elf.get_section_index(".rodata")
        if text_id is None or symtab_id is None:
            raise ValueError("missing text or symbol table")
        text, symtab = sections[text_id], sections[symtab_id]
        if text["sh_type"] != "SHT_PROGBITS" or text["sh_flags"] & 6 != 6 or symtab["sh_entsize"] != 16:
            raise ValueError("unexpected text or symbol table layout")
        if any(s["sh_size"] and s["sh_flags"] & 2 and i not in (text_id, ro_id)
               for i, s in enumerate(sections)):
            raise ValueError("unsupported allocated data")
        symbols = list(symtab.iter_symbols())
        requested = [s for s in symbols if s.name == name and s["st_shndx"] == text_id
                     and s["st_info"]["type"] == "STT_FUNC" and s["st_info"]["bind"] == "STB_GLOBAL"]
        if len(requested) != 1:
            raise ValueError("selected function needs one exported definition")
        entry, = requested
        begin = entry["st_value"]
        end = begin + size
        if not (size > 0 and size % 4 == begin % 4 == 0 and entry["st_size"] == size
                and end <= text["sh_size"]):
            raise ValueError("wrong selected symbol span")
        definitions = {i: s for i, s in enumerate(symbols) if s["st_shndx"] == text_id
                       and s["st_info"]["type"] != "STT_SECTION"}
        if any(s.name != name and s["st_value"] < end
               and s["st_value"] + max(1, s["st_size"]) > begin
               and (s["st_info"]["type"] == "STT_FUNC" or s["st_info"]["bind"] != "STB_LOCAL")
               for s in definitions.values()):
            raise ValueError("exported or function symbol overlaps selected span")
        text_section_ids = [i for i, s in enumerate(symbols) if s["st_shndx"] == text_id
                            and s["st_info"]["type"] == "STT_SECTION" and s["st_value"] == 0]
        if len(text_section_ids) != 1:
            raise ValueError("ambiguous .text section symbol")
        text_section_id, = text_section_ids
        indexed_relocs = {}
        for i, sec in enumerate(sections):
            if not isinstance(sec, RelocationSection) or not sec["sh_size"]:
                continue
            target = sec["sh_info"]
            if (target not in (text_id, ro_id) or target in indexed_relocs or sec["sh_link"] != symtab_id
                    or sec["sh_type"] != "SHT_REL" or sec["sh_entsize"] != 8):
                raise ValueError("unsupported relocations outside the text or supported jump table")
            indexed_relocs[target] = (i, [(r["r_offset"], r["r_info_type"], r["r_info_sym"])
                                           for r in sec.iter_relocations()])
        text_reloc_id, all_text_relocs = indexed_relocs[text_id]
        section_ids = {i for i, s in enumerate(symbols) if s["st_info"]["type"] == "STT_SECTION"}
        relocs = function_relocations(all_text_relocs, text.data(), begin, end, section_ids)
        if len({at for at, _, _ in relocs}) != len(relocs) or any(at % 4 for at, _, _ in relocs):
            raise ValueError("duplicate or unaligned relocation")
        if any(kind not in (R26, HI16, LO16) or sym >= len(symbols) for _, kind, sym in relocs):
            raise ValueError("unsupported Sony text relocation")

        ro_layout = None
        if ro_id is not None and sections[ro_id]["sh_size"]:
            ro = sections[ro_id]
            if any(s["st_shndx"] == ro_id and s["st_info"]["type"] != "STT_SECTION" for s in symbols):
                raise ValueError("named read-only symbols are unsupported")
            if ro["sh_type"] != "SHT_PROGBITS" or ro["sh_flags"] != 2 or ro["sh_addralign"] < 4:
                raise ValueError("unsupported read-only section")
            ro_reloc_id, ro_relocs = indexed_relocs.get(ro_id, (None, ()))
            if ro_reloc_id is None:
                raise ValueError("read-only section is not a verified jump table")
            ro_symbols = [i for i, s in enumerate(symbols)
                          if s["st_shndx"] == ro_id and s["st_info"]["type"] == "STT_SECTION"
                          and s["st_value"] == 0]
            if len(ro_symbols) != 1:
                raise ValueError("ambiguous read-only section symbol")
            ro_layout = select_jump_table(ro_relocs, ro.data(), text_section_id, begin, end,
                                          ro["sh_addralign"], all_text_relocs, text.data(), ro_symbols[0])
        payload = text.data()
        text_file_begin = text["sh_offset"]

        def change(at, mask, value):
            replace_word_field(data, text_file_begin + at, mask, value)

        def set_section(i, offset, width):
            hdr = elf["e_shoff"] + i * elf["e_shentsize"]
            struct.pack_into("<II", data, hdr + 16, offset, width)

        def write_relocations(i, records):
            sec = sections[i]
            offset = sec["sh_offset"]
            packed = b"".join(struct.pack("<II", at, symbol << 8 | kind) for at, kind, symbol in records)
            assert len(packed) <= sec["sh_size"]
            data[offset:offset + len(packed)] = packed
            set_section(i, offset, len(packed))

        output = []
        table_references = 0
        i = 0
        while i < len(relocs):
            at, kind, sym_id = relocs[i]
            target = symbols[sym_id]
            section = target["st_shndx"]
            if target["st_info"]["type"] == "STT_SECTION":
                if section == text_id and kind == R26:
                    instruction = word(payload, at)
                    if instruction >> 26 not in (2, 3):
                        raise ValueError("R_MIPS_26 does not address a jump")
                    addend = (instruction & LOW26) << 2
                    if begin <= addend < end:
                        change(at, LOW26, (addend - begin) >> 2)
                    else:
                        matches = [(id_, s.name) for id_, s in definitions.items()
                                   if s["st_value"] == addend and s["st_info"]["bind"] == "STB_GLOBAL"
                                   and s["st_info"]["type"] == "STT_FUNC"]
                        # Both jal and a tail j can target a sibling's entry.
                        if len(matches) != 1 or not sibling_is_known(matches[0][1], addend):
                            raise ValueError("unsupported outside call target or missing canonical twin")
                        sym_id = matches[0][0]
                        change(at, LOW26, 0)
                elif section == text_id or (ro_layout and section == ro_id):
                    low_ops = TABLE_LOW_OPS if section == ro_id else (9,)
                    hi, low, addend = section_pair(relocs, i, payload, sections[section].name, low_ops)
                    if section == text_id:
                        if not begin <= addend < end:
                            raise ValueError("section-relative address leaves the selected function")
                        addend -= begin
                    else:
                        if addend != ro_layout[0]:
                            raise ValueError("text reads the wrong jump table")
                        addend = 0
                        table_references += 1
                    change(hi, LOW16, (addend + 0x8000) >> 16)
                    change(low, LOW16, addend)
                else:
                    raise ValueError("unsupported section-relative relocation")
            elif section == text_id:
                raise ValueError("named defined text relocations are unsupported")
            elif section not in ("SHN_UNDEF", text_id):
                raise ValueError("unsupported named relocation section")
            output.append((at - begin, kind, sym_id))
            if target["st_info"]["type"] == "STT_SECTION" and kind == HI16:
                output.append((low - begin, LO16, sym_id))
                i += 1
            i += 1

        if ro_layout:
            if table_references != 1:
                raise ValueError("expected one reference to the selected jump table")
            first, limit = ro_layout
            for at in range(first, limit, 4):
                replace_word_field(data, ro["sh_offset"] + at, 0xFFFFFFFF, word(ro.data(), at) - begin)
            set_section(ro_id, ro["sh_offset"] + first, limit - first)
            write_relocations(ro_reloc_id, [(at - first, kind, sym) for at, kind, sym in ro_relocs
                                            if first <= at < limit])
        elif ro_id is not None and sections[ro_id]["sh_size"]:
            set_section(ro_id, ro["sh_offset"], 0)
            write_relocations(ro_reloc_id, [])
        set_section(text_id, text_file_begin + begin, size)
        write_relocations(text_reloc_id, output)
        for i, s in definitions.items():
            at = symtab["sh_offset"] + i * 16
            if begin <= s["st_value"] < end:
                struct.pack_into("<I", data, at + 4, s["st_value"] - begin)
            else:
                struct.pack_into("<II", data, at + 4, 0, 0)
                section = 0xFFF1 if s["st_info"]["bind"] == "STB_LOCAL" else 0
                struct.pack_into("<H", data, at + 14, section)
    if verify_original is not None:
        verify_original(begin, ro_layout)
    Path(destination).write_bytes(data)
