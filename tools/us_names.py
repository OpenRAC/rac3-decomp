#!/usr/bin/env python3
"""us_names.py: the NTSC-U value of every name the core programs' C uses.

The export uses PAL address keys, including for mp_core (D_001DBC58, func_0039B470, the
aliases D_00142430_0039B470 and the short D_142430). The NTSC-U build reads each name's value
from the disc's bytes (tools/asm_build.py --version us --c, tools/level_symbols.py derive()) and
writes them into its linker scripts, build/us/<program>/<program>.ld. This keeps them in
config/us/names.tsv, so a tool that reads the C for NTSC-U without building it (OpenRAC's port)
knows them too:

    python3 tools/asm_build.py --version us --c -P 16     # after tools/c_objects.py
    python3 tools/us_names.py --write
    python3 tools/us_names.py --levels         # config/us/levels/names.tsv
    python3 tools/us_names.py --candidates     # nonmatching/functional.tsv

Columns: program (frontbin, boot_elf, i5bootn, mp_core), the exact PAL key, its NTSC-U value,
and where the value comes from:

- `build`: the NTSC-U build read it from the disc's bytes (the C that uses it builds there);
- `pair`: a global only C the build leaves as assembly uses (a near miss in nonmatching/, a
  function that differs): every twin function (config/us/map.tsv, the same code on both discs)
  that reaches its PAL address (a lui and its low half, or a $gp offset) reaches this NTSC-U
  address at the same instruction;
- `shift`: no twin reaches it, but the paired addresses nearest below and above it, in the same
  program, are both moved by this one distance.

`--candidates` writes nonmatching/functional.tsv (name, file): the drafts in nonmatching/ that are
C the NTSC-U decompilation this project started from matched on NTSC-U (`/* US draft`; most with
flags of their own for the one function, which this repository does not allow), for a function
NTSC-U has (config/us/map.tsv) and src/us/ gives no C for. The port reads them in place of the
assembly (OpenRAC's hostgen "candidates"); the matching build never does.

`--levels` does the same for the 51 levels (config/us/levels/names.tsv: level number, name, value):
every global a level's C uses (the D_ names, the level-prefixed D_Lnn_ ones among them) with the
value the level's NTSC-U build reads from the disc, from build/us/level_NN/level_NN.ld. Functions
are config/us/map.tsv's (its levels rows); a name of the resident core that is its own address
is left out.

A name has one value per program (one per level in a level). Functions are in config/us/map.tsv (PAL name, NTSC-U name and
place); a global none of these place has no NTSC-U value yet.
"""
import argparse
import bisect
import os
import symbols
import re
import struct
import sys
from collections import Counter, defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import inventory  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "config", "us", "names.tsv")
PROGRAMS = ("frontbin", "boot_elf", "i5bootn", "mp_core")
LINE = re.compile(r"^([A-Za-z_]\w*) = 0x([0-9A-Fa-f]+);$")
GLOBAL = re.compile(r"\bD_([0-9A-F]{8})\b")
LEVEL_DATA = 0x1D5680  # the resident core ends here; a level's own data can keep its PAL address too
GP = 0x1DC8B0  # both discs' $gp in every core program but mp_core (config/gp.tsv, program_gp())
STORE_OR_LOAD = inventory.MEM | {0x09}  # loads, stores and addiu: base + offset

HEADER = """\
# The NTSC-U value of every name the core programs' C uses (tools/us_names.py --write;
# docs/build/versions.md): program, name (as src/ and nonmatching/ write it), value, from where (build:
# the NTSC-U build's linker script; pair: twin functions reach it; shift: its paired neighbours).
"""


def read(program):
    path = os.path.join(ROOT, "build", "us", program, program + ".ld")
    if not os.path.exists(path):
        sys.exit("%s: missing; build NTSC-U with C first (tools/asm_build.py --version us --c)" % path)
    out = {}
    for line in open(path):
        m = LINE.match(line.strip())
        if m and m.group(1) != "_gp":
            out[symbols.key(m[1])] = int(m[2], 16)
    return out


def image(path):
    """address -> bytes of each section of an ELF."""
    return [(a, b) for _name, a, b, _flags in inventory.elf_sections(path)]


def at(img, address, size):
    for a, b in img:
        if a <= address and address + size <= a + len(b):
            return b[address - a:address - a + size]
    return None


def program_gp(program, v):
    """PROGRAM's $gp on disc V: GP, but mp_core's own (level 39's) on each disc."""
    import gp
    return gp.gp_of(program, v) if program == "mp_core" else GP


def reached(b, start, gp=GP):
    """(instruction index, address) of every address a function's lui/low-half pairs and $gp
    (GP) offsets reach."""
    out, hi = [], {}
    for k, (x,) in enumerate(struct.iter_unpack("<I", b)):
        op, rs, rt, imm = x >> 26, (x >> 21) & 31, (x >> 16) & 31, x & 0xFFFF
        low = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F:
            hi[rt] = imm << 16
            continue
        if op in STORE_OR_LOAD:
            if rs == 28:
                out.append((k, gp + low))
            elif rs in hi:
                out.append((k, (hi[rs] + low) & 0xFFFFFFFF))
        # a register written by anything else no longer holds a high half
        if op in (0x09, 0x0D, 0x0A, 0x0B, 0x0C, 0x0E) or (op in inventory.MEM and op < 0x28):
            hi.pop(rt, None)
        elif op == 0:
            hi.pop((x >> 11) & 31, None)
    return out


def pairs(program):
    """PAL address -> NTSC-U address, from every twin function of PROGRAM (map.tsv)."""
    pal = image(os.path.join(ROOT, "baserom", program + ".elf"))
    us = image(os.path.join(ROOT, "baserom", "us", program + ".elf"))
    votes = defaultdict(Counter)
    for line in open(os.path.join(ROOT, "config", "us", "map.tsv")):
        c = line.rstrip("\n").split("\t")
        if line.startswith("#") or len(c) < 7 or c[1] != program or c[3] == "-" or c[6] in ("differs", "none"):
            continue
        if not symbols.is_function(c[0]):
            continue
        size = int(c[4])
        a, b = at(pal, symbols.function_address(c[0]), size), at(us, int(c[3], 16), size)
        resident = inventory.resident_end(program)
        if a is None or b is None or inventory.identity(a, 0, resident) != inventory.identity(b, 0, resident):
            continue
        ra, rb = reached(a, 0, program_gp(program, "pal")), reached(b, 0, program_gp(program, "us"))
        if [k for k, _ in ra] != [k for k, _ in rb]:
            continue
        for (_, p), (_, u) in zip(ra, rb):
            if p >= inventory.resident_end(program):
                votes[p][u] += 1
    return {p: c.most_common(1)[0][0] for p, c in votes.items() if len(c) == 1}


def used(program):
    """The plain global names (D_XXXXXXXX, past the resident core) PROGRAM's C uses, in src/ and
    in the drafts in nonmatching/."""
    roots = [os.path.join("src", program), os.path.join("nonmatching", program)]
    out = set()
    reverse = {v: k for k, v in symbols.tables()[0].get(program, {}).items()}
    for root in roots:
        for d, _, files in os.walk(os.path.join(ROOT, root)):
            for f in files:
                if f.endswith(".c"):
                    text = open(os.path.join(d, f), errors="replace").read()
                    for m in GLOBAL.finditer(symbols.translate(text, reverse)):
                        if int(m.group(1), 16) >= inventory.resident_end(program):
                            out.add(m.group(0))
    return out


def values(program):
    """name -> (value, from where)."""
    out = {name: (v, "build") for name, v in read(program).items()}
    missing = sorted(n for n in used(program) if n not in out)
    if not missing:
        return out
    pair = pairs(program)
    keys = sorted(pair)
    for name in missing:
        p = symbols.address(name)
        if p in pair:
            out[name] = (pair[p], "pair")
            continue
        i = bisect.bisect_left(keys, p)
        if 0 < i < len(keys):
            lo, hi = keys[i - 1], keys[i]
            if pair[lo] - lo == pair[hi] - hi and hi - lo <= 0x1000:
                out[name] = (p + pair[lo] - lo, "shift")
    return out


def table():
    rows = []
    for p in PROGRAMS:
        for name, (value, how) in sorted(values(p).items()):
            rows.append("%s\t%s\t%08X\t%s\n" % (p, name, value, how))
    return "".join(rows)


def candidates():
    us_own = set()
    for program in PROGRAMS:
        d = os.path.join(ROOT, "src", "us", program)
        us_own.update((program, os.path.splitext(f)[0]) for f in (os.listdir(d) if os.path.isdir(d) else ())
                      if f.endswith(".c"))
    twins = {}
    for line in open(os.path.join(ROOT, "config", "us", "map.tsv")):
        c = line.rstrip("\n").split("\t")
        if not line.startswith("#") and len(c) >= 7 and c[1] in PROGRAMS and c[2] != "-":
            twins.setdefault((c[1], c[0]), c[3])
    rows = []
    for program in PROGRAMS:
        d = os.path.join(ROOT, "nonmatching", program)
        for f in sorted(os.listdir(d)) if os.path.isdir(d) else ():
            name = os.path.splitext(f)[0]
            if not f.endswith(".c") or not open(os.path.join(d, f)).read(12).startswith("/* US draft"):
                continue
            place = twins.get((program, name))
            if place is None or (program, place.upper()) in us_own:
                continue
            rows.append("%s\tnonmatching/%s/%s\n" % (name, program, f))
    return ("# C for functions the matching build still has as assembly, for OpenRAC's native port of NTSC-U\n"
            "# (hostgen.json \"candidates\"): the US drafts in nonmatching/ (tools/us_names.py --candidates).\n"
            "# name\tfile\n" + "".join(rows))


LEVELS_OUT = os.path.join(ROOT, "config", "us", "levels", "names.tsv")
LEVELS_HEADER = """\
# The NTSC-U value of every name a level's C uses (tools/us_names.py --levels; docs/build/versions.md):
# level number, global's name (as src/levels/ writes it), value. Read from the disc's bytes by the NTSC-U build of
# each level (tools/asm_build.py --version us --c); config/us/names.tsv has the core programs'.
"""


def levels_table():
    rows = []
    base = os.path.join(ROOT, "build", "us")
    for d in sorted(os.listdir(base)):
        m = re.match(r"^level_(\d+)$", d)
        path = os.path.join(base, d, d + ".ld")
        if not m or not os.path.exists(path):
            continue
        for line in open(path):
            x = LINE.match(line.strip())
            if not x or not x.group(1).startswith("D_"):
                continue            # functions are config/us/map.tsv's (its levels rows)
            name, value = x.group(1), int(x.group(2), 16)
            same = re.match(r"^D_([0-9A-F]{8})$", name)
            if same and int(same.group(1), 16) == value < LEVEL_DATA:
                continue            # a resident name: its own address
            rows.append((int(m.group(1)), name, value))
    return LEVELS_HEADER + "".join("%02d\t%s\t%08X\n" % r for r in sorted(rows))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--write", action="store_true", help="write config/us/names.tsv")
    ap.add_argument("--check", action="store_true", help="fail when config/us/names.tsv differs from the build's")
    ap.add_argument("--levels", action="store_true", help="write config/us/levels/names.tsv")
    ap.add_argument("--candidates", action="store_true", help="write nonmatching/functional.tsv")
    a = ap.parse_args()
    if a.levels:
        text = levels_table()
        open(LEVELS_OUT, "w", newline="\n").write(text)
        print("%s: %d names" % (os.path.relpath(LEVELS_OUT, ROOT), text.count("\n") - LEVELS_HEADER.count("\n")))
        return
    if a.candidates:
        text = candidates()
        open(os.path.join(ROOT, "nonmatching", "functional.tsv"), "w").write(text)
        print("nonmatching/functional.tsv: %d drafts" % (text.count("\n") - 3))
        return
    text = HEADER + table()
    if a.write:
        open(OUT, "w", newline="\n").write(text)
        print("%s: %d names" % (os.path.relpath(OUT, ROOT), text.count("\n") - HEADER.count("\n")))
    elif a.check:
        if not os.path.exists(OUT) or open(OUT).read() != text:
            sys.exit("config/us/names.tsv is behind the build: run tools/us_names.py --write")
        print("config/us/names.tsv: up to date")
    else:
        sys.stdout.write(text)


if __name__ == "__main__":
    main()
