"""Compile and verify a selected symbol in its original Sony PAL run."""
from pathlib import Path
from shutil import copyfile
import tempfile

import dnas
import ee296
import eeas
import gp
import level_catalogue
import level_symbols
import level_tree
import levels
import targets
import version_map


def verify_view(obj, offset, size, table_span, address, retail, target_gp, known):
    """Verify the selected bytes in the original object or its rebased slice."""
    import c_sony_slice

    base, text, data = retail
    origin = address - offset
    selected = c_sony_slice.function_relocations(obj["relocs"], obj["text"], offset, offset + size)
    relocs = [(at-offset, kind, symbol) for at, kind, symbol in selected]
    original = obj["text"][offset:offset + size]
    reference = text[address - base:address - base + size]
    if len(original) != size or len(reference) != size:
        raise ValueError("selected function extends outside text")
    values = level_symbols.derive(original, reference, relocs, address, target_gp)
    if ("§.rodata" in values) != bool(table_span):
        raise ValueError("selected jump table lacks a matching text relocation")
    for symbol, value in values.items():
        if symbol == "§.rodata":
            first, end = table_span
            table, = obj["rodata"]
            selected = dict(table, data=table["data"][first:end],
                            relocs=[(at-first, kind, name) for at, kind, name in table["relocs"]
                                    if first <= at < end])
            level_symbols.jump_table(selected, value + first, origin, len(obj["text"]), data)
            continue
        if symbol.startswith("§") and symbol != "§.text":
            raise ValueError("unsupported section in the original Sony unit")
        if symbol == "§.text":
            expected = origin
        elif symbol in obj["defined"]:
            expected = origin + obj["defined"][symbol]
        else:
            expected = known(symbol)
        if expected is not None and expected != value:
            raise ValueError("%s resolves to 0x%08X, expected 0x%08X" % (symbol, value, expected))
    return values


def retail_sections(path):
    _, sections = levels.read_elf(Path(path).read_bytes())
    return sections[-1][0], sections[-1][3], [(a, b) for a, _, kind, b in sections[:-1] if kind != 8]


def check_and_slice(args, name, rel, flags, size, sites, mapping, build_as_options):
    """Use stock Sony flags and each disc's existing protection step, then verify both views."""
    import c_sony_slice

    target = targets.get("level_39")
    if len(sites) != 1 or 39 not in sites:
        raise ValueError("Sony context requires a single Level 39 placement on each disc")
    start, source, siblings = level_tree.sony_context_source(name, rel, target)
    pal_address = siblings[name]
    # This check runs under --version us, where the default catalogue is NTSC-U's.
    pal_names = level_symbols.Level(39, rows=level_catalogue.read_catalogue(version_map.cat_path("pal")),
                                    gp=gp.gp_of("level_39", "pal"))
    us_names = version_map.UsNames(mapping, "levels", 39)
    us_address = sites[39]
    with tempfile.TemporaryDirectory(prefix="try_func_") as tmp:
        source_path = Path(tmp) / ("%06X.c" % start)
        asm = source_path.with_suffix(".s")
        obj = source_path.with_suffix(".o")
        source_path.write_text(source, newline="")
        cflags = ["-I", "include", "-I", ".", "-DINCLUDE_ASM_USE_MACRO_INC=1"]
        eeas.check_flags(flags)
        compiled = ee296.to_asm(flags, cflags, str(source_path), str(asm), path=args.ee296, capture=True)
        if compiled.returncode:
            raise ValueError("Sony context compilation failed: " + compiled.stderr.strip())
        assembled = eeas.assemble(flags, [build_as_options], str(asm), str(obj), path=args.eeas, capture=True)
        if assembled.returncode:
            raise ValueError("Sony context assembly failed: " + assembled.stderr.strip())
        for disc, address, names, path in (
            ("pal", pal_address, pal_names, target.path("elf")),
            ("us", us_address, us_names, levels.elf_path(39)),
        ):
            original = Path(tmp) / (disc + ".o")
            keep = Path(tmp) / (disc + ".slice.o")
            copyfile(obj, original)
            name_of = None if disc == "pal" else lambda fn: (us_names.level_pair(fn) or {}).get("us")
            notes = []
            try:
                dnas.protect_object(original, name_of=name_of, v=disc, notes=notes)
            except dnas.DnasError as error:
                raise ValueError(f"Sony context DNAS protection failed: {error}") from error
            if notes:
                raise ValueError("Sony context protection shape differs: " + "; ".join(notes))
            retail = retail_sections(path)
            target_gp = gp.gp_of("level_39", disc)
            whole = level_symbols.read_object(original)

            def known_sibling(callee, addend):
                return (callee in siblings and callee != name and siblings[callee] == start + addend
                        and pal_names.expected(callee) == siblings[callee]
                        and us_names.expected(callee) is not None)

            def verify_original(offset, table_span):
                if start + offset != pal_address:
                    raise ValueError("compiler symbol does not occupy its PAL run position")
                values = verify_view(whole, offset, size, table_span, address, retail, target_gp, names.expected)
                for at, kind, symbol in whole["relocs"]:
                    if symbol != "§.text" or kind != level_symbols.R_MIPS_26 or not offset <= at < offset + size:
                        continue
                    addend = (c_sony_slice.word(whole["text"], at) & c_sony_slice.LOW26) << 2
                    if offset <= addend < offset + size:
                        continue
                    candidates = [fn for fn, a in siblings.items() if a == start + addend]
                    if len(candidates) != 1 or names.expected(candidates[0]) != values["§.text"] + addend:
                        raise ValueError("original sibling relocation does not identify its known twin")

            c_sony_slice.isolate(original, keep, name, size, known_sibling, verify_original)
            isolated = level_symbols.read_object(keep)
            table = (0, len(isolated["rodata"][0]["data"])) if isolated["rodata"] else None
            verify_view(isolated, 0, size, table, address, retail, target_gp, names.expected)
        if args.keep_object:
            destination = Path(args.keep_object)
            destination.parent.mkdir(parents=True, exist_ok=True)
            copyfile(keep, destination)
