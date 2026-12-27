"""Assign readable C spellings to PAL linker aliases, one file at a time."""
from collections import Counter, defaultdict
from pathlib import Path
import re

import gp
import srcnames

PREFIX = "variants/"
DECL = re.compile(r"\bextern\b[^;{}]*;|^[A-Za-z_][\w \t*]*?\b\w+\s*\([^;{}]*\)\s*;", re.M)


def part(path):
    # The source path is stable across regenerations. Keep it legible in the include.
    rel = Path(path).relative_to("src").with_suffix("").as_posix().lower()
    return PREFIX + re.sub("[^a-z0-9_/]", "_", rel)


def slot_name(key, table, levels):
    """A small-data slot denotes an offset. Resolve it under each resident $gp."""
    if not levels:
        return None
    found = set()
    for value in {gp.gp_of(f"level_{n:02}") for n in levels}:
        addr = gp.sda_value(key + "_sda", value)
        if addr is None:
            return None
        # Prefer a documented placement in one of this file's overlays.
        placed = {table[k] for n in levels if gp.gp_of(f"level_{n:02}") == value
                  and (k := f"D_L{n:02}_{addr:08X}") in table}
        if not placed:
            placed.add(table.get(f"D_{addr:08X}"))
        found.update(placed)
    return found.pop() if len(found) == 1 else None


def placed(key, places):
    """The catalogue key of a level's own copy of a routine, and a suffix that tells the copy apart."""
    if key.startswith("fe_"):
        return srcnames.padded(key[3:]), "_front"
    if key in places:
        return places[key], "_" + key[5:8].lower()
    return key, ""


def plan(text, words, old, table, common, levels, slots, places=()):
    """Map exact spellings, including short addresses, to unoccupied names."""
    from version_map import RESIDENT_END
    previous = {}
    for header in srcnames.INCLUDE.findall(text):
        if header.startswith(PREFIX):
            previous.update(srcnames.part(header))
    keys = {old.get(w, w) for w in words}
    forms = defaultdict(set)
    bases = {}
    for key in keys:
        fe = "fe_" if key.startswith("fe_func_") else ""
        m = srcnames.ADDRESS.fullmatch(key[len(fe):])
        if not m:
            continue
        base = srcnames.padded(m[1])
        own = base
        copy = ""
        if fe or base not in table:
            base, copy = placed(fe + base, places)
        if base.startswith("D_L") and base not in table and int(base[6:], 16) < RESIDENT_END:
            base = "D_" + base[6:]
        forms[base].add(key)
        if (m[2] or key != base) and key not in table:
            bases[key] = base, m[2] or "", own, copy
    if not bases:
        return {}, []

    # Only rename a real declaration. Leave macro arguments, arbitrary local
    # names and words appearing only in comments alone.
    code = srcnames.PROTECTED.sub(" ", text)
    decls = Counter(previous.get(w, w) for decl in set(DECL.findall(code))
                    for w in srcnames.WORD.findall(decl))
    labels = {previous.get(word, word): label for word, label in srcnames.labeled(text)}
    taken = keys | {table[k] for k in keys if k in table}
    mapping, omitted = {}, []
    for word, (base, suffix, own, copy) in sorted(bases.items()):
        if not decls[word] or (word in labels and srcnames.padded(labels[word]) != own):
            continue
        if suffix.startswith("_sda"):
            name = slot_name(base, table, levels) or slots.get(base + "_sda")
        else:
            name = table.get(base)
        if not name:
            continue
        plain = (len(forms[base]) == 1 and decls[word] == 1 and name not in taken
                 and name not in common)
        # A short, unsuffixed key can be the primary declaration alongside
        # a typed alias. Qualify it only if the ordinary spelling is taken.
        new = name if plain else name + suffix
        if new in taken and not copy and len(srcnames.ADDRESS.fullmatch(word)[1].rsplit("_", 1)[1]) < 8:
            new = name + "_short" + suffix
        if copy and (new in common or new in taken):
            new = name + copy + suffix
        if new in common or new in taken:
            omitted.append(f"{word}: {new} already in use")
            continue
        mapping[word] = new
        taken.add(new)
    return mapping, omitted
