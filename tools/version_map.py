#!/usr/bin/env python3
"""version_map.py: every PAL function on the NTSC-U disc, and whether its source matches there.

    python3 tools/version_map.py --write -j 16 --toolchain DIR --runner WIBO   # config/us/map.tsv (dumps + toolchain)
    python3 tools/version_map.py --pairs-only                                  # only the twins (no checks)
    python3 tools/version_map.py --check                                       # the map is current (CI, no disc)

The two versions share one source tree (docs/build/versions.md). src/ is PAL's: its names are PAL
addresses and catalogue names. A function whose code is the same on both discs is the same C,
in the same file, compiled with that file's flags; it is never copied. C for NTSC-U alone, where
the bytes differ, is in src/us/ (config/us/text_parts.txt).

1. **Twins.** Each PAL function is paired with the NTSC-U function with the same code: equal
   inventory.identity() (only address fields masked: jump targets, address halves, $gp offsets;
   constants, stack slots and field offsets compared) and equal size. Core programs: per code
   section, the unique pairs first as anchors, then repeated code copy by copy between them
   (level_catalogue.pair_in_order(), as boot_elf's front end is paired with frontbin). Levels:
   catalogue row against catalogue row (config/levels/functions.tsv, config/us/levels/
   functions.tsv) with the same identity and size; copies in canonical order.
2. **Status on NTSC-U.** A PAL function with final source (C, ASM_FUNC, LINKER_REMNANT,
   DNAS_KEY_TABLE) and a
   twin is `match` when, for C, the stock checker gives MATCH at the twin's place
   (`tools/check.py --version us`: its file's flags, its file's context, the names as the NTSC-U
   disc has them; a name whose NTSC-U value is not known is masked). ASM_FUNC, LINKER_REMNANT and
   DNAS_KEY_TABLE are final source on both discs by their twin's code. A C function that does not check is
   `nomatch` (its diff count gives the closeness), a twin of INCLUDE_ASM is `asm`, a PAL function
   with no twin is `none` (its NTSC-U counterpart, if any, has other bytes: src/us/). A near
   miss of nonmatching/ with a twin is `near`, with the closeness it checks to there.
   A function with protected DNAS blocks (tools/dnas.py) stores other bytes on each disc for
   the same code (the blocks' random words): its counterpart with the same blocks is its twin,
   `match`, when the shared C checks MATCH there.
3. **Staying in step.** Every row keeps a hash of its source file and flags line. `--check`
   (run by tests/check_repository.py and CI, with no disc) fails when src/ changed since the map
   was written (a PAL change or match not carried), when a function final on one disc and
   identical on the other is not final there (`nomatch`), or when src/us/ has C for a function
   that has a PAL twin (shared code must be one source). `--write` carries every change: run it
   (with tools/progress.py --version us --write) before every push.

config/us/map.tsv holds names, addresses, sizes, statuses and hashes: no retail bytes.
"""
import argparse
import collections
import hashlib
import os
import srcnames
import symbols
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import memo  # noqa: E402
import version  # noqa: E402

MAP = version.cfg("map.tsv", v="us")
CORE = ("frontbin", "boot_elf", "i5bootn", "mp_core")
FINAL = ("C", "ASM_FUNC", "LINKER_REMNANT", "DNAS_KEY_TABLE")
HEAD = """# PAL's functions on the NTSC-U disc (tools/version_map.py --write; docs/build/versions.md): PAL name,
# program (frontbin, boot_elf, i5bootn, mp_core or levels), NTSC-U name, NTSC-U place (level:address or
# address), size, PAL state, status on NTSC-U (match, nomatch, asm, near; differs: no function has
# the same code, the NTSC-U name is the function in its place, whose C goes in src/us/; none; us-only:
# an NTSC-U function no PAL function pairs with, PAL name and state "-"), closeness
# (percent), source hash (its file and flags line, for --check).
"""
RESIDENT_END = 0x1D5680          # below: the engine core, the same on both discs (not mp_core's: resident_end())


def resident_end(program):
    """inventory.resident_end(): 0 for mp_core, whose engine core sits at other addresses on each disc."""
    return 0 if program == "mp_core" else RESIDENT_END


# --- reading the tables ---------------------------------------------------------------------

def cat_path(v):
    return version.cfg("levels", "functions.tsv", v=v)


class Map:
    """config/us/map.tsv, with lookups."""

    def __init__(self, path=MAP):
        self.rows = []
        if os.path.exists(path):
            with open(path, encoding="utf-8") as fh:
                for line in fh:
                    if line.startswith("#") or not line.strip():
                        continue
                    f = line.rstrip("\n").split("\t")
                    self.rows.append({"pal": f[0], "program": f[1], "us": f[2], "place": f[3], "size": int(f[4]),
                                      "state": f[5], "status": f[6], "closeness": float(f[7]), "hash": f[8]})
        self.by_pal = {}
        self.supplemental = collections.defaultdict(list)
        for row in self.rows:
            program, name = row["program"], row["pal"]
            if name == "-":
                continue
            key = (program, name)
            if program == "levels" and key in self.by_pal:
                self.supplemental[name].append(row)
            # Keep the current C entry when a historical draft has its own row.
            elif row["state"] != "near" or self.by_pal.get(key, {}).get("state") != "C":
                self.by_pal[key] = row

    def level_pair_rows(self, name):
        """The primary row followed by any additional US rows of a PAL level source."""
        return (self.by_pal[("levels", name)], *self.supplemental.get(name, ()))

    def us_place(self, program, name, level=None):
        """(level number or None, NTSC-U address, size) of a PAL name's twin, or of an NTSC-U name.
        The primary place is the default. LEVEL picks the actual site of a supplemented PAL twin."""
        name = symbols.key(name)
        r = self.by_pal.get((program, name))
        if program == "levels" and level is not None and name in self.supplemental:
            address = UsNames(self, program, level).expected(name)
            return (level, address, r["size"]) if address is not None else None
        if r is None and program in CORE and re.match(r"^func_[0-9A-F]{8}$", name):
            # a later source entry of a function split in src/: at its offset in the twin
            a = symbols.function_address(name)
            for x in self.rows:
                if x["program"] == program and x["pal"] != "-" and x["state"] != "near" and x["us"] != "-" \
                        and ":" not in x["place"]:
                    pa = symbols.function_address(x["pal"])
                    if pa < a < pa + x["size"]:
                        for n, off, size in covered(program, pa, x["size"]):
                            if n == name:
                                return None, int(x["place"], 16) + off, size
        if r is None:
            native = us_name(name) if name.startswith("func_U_L") else name
            r = next((x for x in self.rows if x["pal"] == "-" and x["us"] == native
                      and x["program"] == program), None)
        if r is None or r["us"] == "-":
            return None
        if program in CORE and ":" not in r["place"] and r["pal"] != "-" and r["state"] != "near":
            parts = covered(program, symbols.function_address(r["pal"]), r["size"])
            if len(parts) > 1 and parts[0][0] == name:
                return None, int(r["place"], 16), parts[0][2]
        if ":" in r["place"]:
            n, a = r["place"].split(":")
            return int(n), int(a, 16), r["size"]
        return None, int(r["place"], 16), r["size"]

    def us_level_rows(self):
        import level_catalogue as lc
        return lc.read_catalogue(cat_path("us"))


@memo.kept()
def load():
    return Map()


class UsNames:
    """The NTSC-U value of each name PAL's C uses, where it is known (tools/check.py --version us):
    a function's name is its twin's address (in a level: the twin's place in that level, a
    front-end function the level's copy of its twin); plain resident names use their own
    address (below 0x1D5680). For caller-specific data aliases the linker reads the
    address from retail when it resolves the object's relocations."""

    def __init__(self, m, program, number):
        import gp
        import levels
        self.m, self.program, self.number = m, program, number
        self.gp = gp.gp_of(levels.target_name(number) if number is not None else program, "us")
        self.level_place = {}
        if number is not None:
            rows = m.us_level_rows()
            self.level_place = {r[0]: a for r in rows for n, a in r[5] if n == number}
        self.supplemental = {name: row for name, rows in m.supplemental.items()
                             for row in rows if row["us"] in self.level_place}

    def level_pair(self, name):
        return self.supplemental.get(name) or self.m.by_pal.get(("levels", name))

    def expected(self, name):
        import gp
        name = symbols.key(name)
        sda = gp.SDA_NAME.match(name)
        if sda and self.gp != gp.STORY_GP:
            return None           # a $gp slot in a program with its own $gp: read from the bytes
        m = ALIAS.match(name)
        if m:
            if m.group(2) == "D_" and not sda:
                return None       # another copy of the data; read its address from retail
            # Resident function and jump-table aliases and story $gp slots name fixed addresses.
            a = int(m.group(3), 16) if m.group(2) != "func_L" else None
            return a if a is not None and a < resident_end(self.program) else None
        fe = name.startswith("fe_")
        base = name[3:] if fe else name
        m = re.match(r"^(?:D|func|jtbl)_([0-9A-F]{8})$", base)
        if m and int(m.group(1), 16) < resident_end(self.program):
            return int(m.group(1), 16)
        if self.number is None:
            r = self.m.by_pal.get((self.program, base))
            return int(r["place"], 16) if r and r["us"] != "-" and ":" not in r["place"] else None
        if fe or re.match(r"^func_[0-9A-F]{8}$", base):
            r = self.m.by_pal.get(("frontbin", base))
            return self.level_place.get(r["us"]) if r and r["us"] != "-" else None
        r = self.level_pair(base)
        return self.level_place.get(r["us"]) if r and r["us"] != "-" else None


ALIAS = re.compile(r"^(fe_)?(D_|func_|jtbl_|func_L)(?:\d\d_)?([0-9A-F]{8})_[0-9A-Za-z]+$")


US_PARTS = version.cfg("text_parts.txt", v="us")
US_SRC = os.path.join(ROOT, "src", "us")


def us_parts():
    """{src/us/ file: flags} of config/us/text_parts.txt"""
    out = {}
    if os.path.exists(US_PARTS):
        with open(US_PARTS) as fh:
            for line in fh:
                if line.strip() and not line.startswith("#"):
                    rel, flags = line.rstrip("\n").split("\t", 1)
                    out[rel] = flags
    return out


def us_sources():
    """{(program, source name): src/us/ file} of the C written for NTSC-U alone:
    src/us/<frontbin|boot_elf|i5bootn|mp_core>/*.c. Its names are NTSC-U's own, with their own
    prefix so they never meet src/'s PAL names in one build: func_U_XXXXXXXX, D_U_XXXXXXXX (NTSC-U
    addresses); a name in the resident engine core (below 0x1D5680, the same on both discs) is
    written plainly, except in mp_core, which has none (resident_end()). native_name() / us_name() convert between func_U_ and the inventory's name."""
    out = {}
    for d, _, fs in os.walk(US_SRC):
        for f in sorted(fs):
            if not f.endswith(".c"):
                continue
            rel = os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, "/")
            program = rel.split("/")[2]
            with open(os.path.join(d, f)) as fh:
                names = re.findall(r"localdecomp:start (func_\w+)", fh.read())
            for name in names:
                key = program, name
                if key in out and out[key] != rel:
                    raise ValueError("duplicate NTSC-U C symbol %s in %s and %s" % (name, out[key], rel))
                out[key] = rel
    return out


def native_name(us):
    """func_XXXXXXXX (an NTSC-U inventory name) -> func_U_XXXXXXXX (its src/us/ name)"""
    return "func_U_" + us[5:] if re.match(r"^func_[0-9A-F]{8}$", us) else us


def us_name(native):
    """Remove the NTSC-U source prefix to recover the inventory or catalogue name."""
    return "func_" + native[7:] if native.startswith("func_U_") else native


def native_level_counterpart(name, rows=None):
    """The unique PAL source name paired with a prefixed native level function."""
    if not name.startswith("func_U_L"):
        return None
    raw = us_name(name)
    pairs = {row["pal"] for row in (load().rows if rows is None else rows)
             if row["program"] == "levels" and row["us"] == raw
             and row["pal"] != "-" and row["state"] != "near"}
    return next(iter(pairs)) if len(pairs) == 1 else None


def native_sources_by_us_name():
    """{(program, raw NTSC-U name): (C symbol, source file)} for the native source markers."""
    sources = {}
    for (program, symbol), rel in us_sources().items():
        key = program, us_name(symbol)
        if key in sources:
            raise ValueError("two NTSC-U C definitions for %s %s" % key)
        sources[key] = symbol, rel
    return sources


US_JOINS = version.cfg("joins.txt", v="us")


def us_joins():
    """The src/us/levels/ files config/us/joins.txt lists (the format of config/levels/joins.txt)."""
    import level_tree
    return level_tree.read_joins(US_JOINS)


def c_run_before(places, at, pal_of, unit, has_c):
    """The names of the NTSC-U functions right before places[at] (a level's [(address, name)] in
    address order) that were compiled before it in its unit, in address order: back from it while a
    function's PAL counterpart (pal_of(name)) is in `unit` (the PAL names the counterpart's unit holds
    before it, in order), before the one found last, and the function has C on NTSC-U (has_c)."""
    out, limit = [], len(unit)
    for _, name in reversed(places[:at]):
        pal = pal_of(name)
        if pal not in unit[:limit] or not has_c(name):
            break
        limit = unit.index(pal)
        out.append(name)
    return out[::-1]


def native_owner_prefix(name, owner, rows):
    """The real contiguous C before NAME in its original owner, without crossing assembly.

    Later chunks cannot affect the compiler state before NAME, even if they are remnants.
    The prefix must follow the canonical catalogue exactly; no arbitrary source concatenation.
    """
    import level_tree
    if level_tree.source_entries().get(name) != (owner, "C"):
        return None
    _, chunks = level_tree.parse_source(owner)
    at = next((i for i, (n, _, _) in enumerate(chunks) if n == name), None)
    if at is None or at == 0 or any(kind != "C" for _, kind, _ in chunks[:at + 1]):
        return None
    names = [n for n, _, _ in chunks[:at + 1]]
    number = int(name[6:8])
    places = sorted((a, r[0]) for r in rows for level, a in r[5] if level == number)
    for i, (address, first) in enumerate(places):
        if first == names[0]:
            return names[:-1] if address % 8 == 0 and [n for _, n in places[i:i + len(names)]] == names else None
    return None


def native_joined_context(rel, m=None, *, sources=None, native=None):
    """(sources, context) of a native level file config/us/joins.txt lists (docs/build/versions.md,
    "Native C compiled after other functions"): its PAL counterpart is in a joined file or a
    real original C prefix, compiled after the functions before it in its unit. On NTSC-U the
    context is the C right before the function in its canonical level that belongs to that unit
    (c_run_before()): a twin's
    PAL C (level_tree.c_functions_text(), as one unit holds it), a native file's text. `sources`: the
    files it comes from. A ValueError says why the file has none."""
    import level_catalogue as lc
    import level_tree
    m = m or load()
    if native is None:
        native = native_sources_by_us_name()
    symbol = next((s for (p, _), (s, r) in native.items() if r == rel and p == "levels"), None)
    if symbol is None:
        raise ValueError("%s defines no NTSC-U level function" % rel)
    raw = us_name(symbol)
    rows = lc.read_catalogue(cat_path("us"))
    row = next((r for r in rows if r[0] == raw), None)
    if row is None:
        raise ValueError("%s is not in config/us/levels/functions.tsv" % raw)
    number, address = row[5][0]
    pals = {r["pal"] for r in m.rows if r["program"] == "levels" and r["us"] == raw
            and r["pal"] != "-" and r["state"] != "near"}
    # A newly documented regional counterpart may not have a generated map row yet.
    pals.update(p for p, u in distinct_level_pairs() if u == raw)
    pal = next(iter(pals)) if len(pals) == 1 else None
    if sources is None:
        sources = level_tree.source_entries()
    owner = sources.get(pal, (None, None))[0] if pal else None
    joined = owner in level_tree.read_joins()
    pal_rows = lc.read_catalogue(cat_path("pal"))
    unit = native_owner_prefix(pal, owner, pal_rows) if owner and not joined else None
    if not joined and unit is None:
        raise ValueError("%s: its PAL counterpart (%s) has no joined or complete original C prefix"
                         % (raw, pal or "none"))
    if int(pal[6:8]) != number:
        raise ValueError("%s is first in level %02d, its PAL counterpart %s in another" % (raw, number, pal))
    if joined:
        _, runs = level_tree.joined_runs(pal, owner, pal_rows)
        unit = [r[0] for _, fns in runs for _, _, r, _ in fns]
    counterpart, twin = collections.defaultdict(set), {}
    for r in m.rows:
        if r["program"] == "levels" and r["pal"] != "-" and r["us"] != "-" and r["state"] != "near":
            counterpart[r["us"]].add(r["pal"])
            if r["status"] == "match" and sources.get(r["pal"], (None, None))[1] == "C":
                twin[r["us"]] = r["pal"]
    places = sorted((a, r[0]) for r in rows for n, a in r[5] if n == number)
    before = c_run_before(places, places.index((address, raw)),
                          lambda n: next(iter(counterpart[n])) if len(counterpart[n]) == 1 else None,
                          unit, lambda n: n in twin or ("levels", n) in native)
    if not before:
        raise ValueError("%s: NTSC-U has no C right before it in its unit (level %02d)" % (raw, number))
    flags = us_parts().get(rel)
    if flags is None:
        raise ValueError("%s has no line in config/us/text_parts.txt" % rel)
    if not joined and sorted(flags.split()) != sorted(level_tree.read_parts().get(owner, "").split()):
        raise ValueError("%s and its complete PAL owner %s must hold the same flags" % (rel, owner))
    groups = []                     # [(source file, [names])]: the runs before it
    for n in before:
        src = native[("levels", n)][1] if ("levels", n) in native else sources[twin[n]][0]
        if groups and groups[-1][0] == src:
            groups[-1][1].append(n)
        else:
            groups.append((src, [n]))
    import build_text
    fe = level_tree.front_end_names(pal_rows)
    parts, text = level_tree.read_parts(), []
    for src, names in groups:
        line = us_parts().get(src) if src.startswith("src/us/") else parts.get(src, level_tree.BASE_FLAGS)
        if sorted((line or "").split()) != sorted(flags.split()):
            raise ValueError("%s is compiled after %s on NTSC-U: their lines in config/%s must hold "
                             "the same flags" % (rel, src, "us/text_parts.txt" if src.startswith("src/us/")
                                                 else "levels/text_parts.txt and config/us/text_parts.txt"))
        if src.startswith("src/us/"):
            with open(os.path.join(ROOT, src)) as fh:
                piece = srcnames.canon(fh.read()).rstrip("\n") + "\n\n"
        else:
            # PAL's level names spelled apart (pal_): they never meet the native file's NTSC-U names,
            # which can spell another value the same way; the context's code is not kept
            piece = PAL_LEVEL_NAME.sub(r"pal_\1", level_tree.c_functions_text(src, [twin[n] for n in names], fe))
        # one unit: a typedef an earlier file defines the same way is defined once (C allows one)
        text.append(build_text.drop_repeated_typedefs("".join(text), piece))
    return [src for src, _ in groups], "".join(text)


PAL_LEVEL_NAME = re.compile(r"\b((?:func|D|jtbl)_L\d\d_[0-9A-F]{8}\w*)")


class NativeNames:
    """NTSC-U C's names (src/us/): func_U_/D_U_XXXXXXXX are NTSC-U addresses, plain func_/D_ names
    the resident engine core's. NUMBER is the level (None for a core program), PROGRAM the core
    program: the resident core ends where resident_end() says, so mp_core, whose engine core sits
    at other addresses on each disc, has none and names every address of its own with func_U_/D_U_
    (a plain name there is not pinned to the address it spells)."""

    def __init__(self, number, program=None):
        self.number = number
        self.resident_end = RESIDENT_END if number is not None else resident_end(program)
        self.place = {}
        if number is not None:
            import level_catalogue as lc
            self.place = {r[0]: a for r in lc.read_catalogue(cat_path("us")) for n, a in r[5] if n == number}

    def expected(self, name):
        if name.startswith("func_U_L"):
            name = us_name(name)
        if ALIAS.match(name):
            return None
        if name in self.place:
            return self.place[name]
        m = re.match(r"^(?:D|func|jtbl)_L(\d\d)_([0-9A-F]{8})$", name)
        if m:
            return int(m.group(2), 16) if int(m.group(1)) == self.number else None
        m = re.match(r"^(?:D|func|jtbl)_U_([0-9A-F]{8})$", name)
        if m:
            return int(m.group(1), 16)
        m = re.match(r"^(?:D|func|jtbl)_([0-9A-F]{8})$", name)
        return int(m.group(1), 16) if m and int(m.group(1), 16) < self.resident_end else None


def native_function(names, t, path, us):
    """tools/check.py --version us --native: (flags, the NTSC-U dump) for NTSC-U names, placing them
    in US['places'] and the resolver in US['names']."""
    import inventory as inv
    import level_catalogue as lc
    import levels
    m = re.match(r"^func_L(\d\d)_", us_name(names[0]))
    number = None
    if m:
        rows = {r[0]: r for r in lc.read_catalogue(cat_path("us"))}
        for n in names:
            row = rows.get(us_name(n))
            if row is None:
                sys.exit("%s is not in config/us/levels/functions.tsv" % n)
            number, address = row[5][0]
            us["places"][n] = (address, row[2])
        program = "levels"
    else:
        program = t.name
        sizes = {a: n for sec, a, n, k in inv.read_inventory(version.cfg("inventory.tsv", v="us"))[program]}
        for n in names:
            a = symbols.function_address(us_name(n))
            if a not in sizes:
                sys.exit("%s is not a function of NTSC-U %s (config/us/inventory.tsv)" % (n, program))
            us["places"][n] = (a, sizes[a])
    for n in names:
        print("%s: NTSC-U %s at 0x%08X, %d bytes" % (n, "level %02d" % number if number else program, *us["places"][n]))
    us["names"] = NativeNames(number, None if number else program)
    rel = os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, "/")
    flags = us_parts().get(rel) or counterpart_flags(program, us_name(names[0]))
    if flags is None:
        sys.exit("%s: no flags (a src/us/ file needs its line in config/us/text_parts.txt)" % rel)
    return flags.split(), levels.elf_path(number) if number else levels.core_elf_path(program)


def counterpart_flags(program, us_name):
    """The flags of the PAL source file whose function stands where `us_name` does (its counterpart):
    the file an NTSC-U-only function belongs to."""
    r = next((x for x in Map().rows if x["program"] == program and x["us"] == us_name and x["pal"] != "-"), None)
    if r is None:
        return None
    if program == "levels":
        import level_tree
        e = level_tree.source_entries().get(r["pal"])
        return level_tree.read_parts().get(e[0]) if e else None
    import targets
    t = targets.EXECUTABLES[program]
    best = None
    with open(t.path("parts")) as fh:
        for line in fh:
            f = line.split("#", 1)[0].split(None, 1)
            if len(f) == 2 and int(f[0], 16) <= symbols.function_address(r["pal"]) and (best is None or int(f[0], 16) >= best[0]):
                best = (int(f[0], 16), f[1].strip())
    return best[1] if best else None


def proven(program):
    """{start: end} on NTSC-U of the twins of PAL C that checks MATCH (tools/inventory.py); and
    where NTSC-U's cut starts a counterpart on linker fill (0xCDCDCDCD) before code that is PAL's
    C function word for word, that function's start after the fill; and a PAL C function of the
    engine core whose words NTSC-U has at the same address (the core sits at the same addresses on
    both discs): where PAL's cut leaves a linker remnant or a padding word before it, NTSC-U's cut
    has no twin of it to prove the start by, and would keep the two as one function."""
    out = {}
    try:
        import struct
        import inventory as inv
        import levels
        secs = inv.elf_sections(levels.core_elf_path(program, v="us"))
        pal_secs = inv.elf_sections(levels.core_elf_path(program, v="pal"))
        states = pal_states()
    except Exception:
        secs = None
    if secs:
        def words(ss, a, n):
            for _, base, d, _ in ss:
                if base <= a and a + n <= base + len(d):
                    return d[a - base:a - base + n]
        for r in Map().rows:
            if r["program"] != program or r["status"] != "differs" or r["state"] != "C" or ":" in r["place"]:
                continue
            a = int(r["place"], 16)
            st = states.get((program, r["pal"]))
            head = words(secs, a, 4)
            if not st or head != b"\xcd\xcd\xcd\xcd":
                continue
            k = 4
            while words(secs, a + k, 4) == b"\xcd\xcd\xcd\xcd":
                k += 4
            if words(secs, a + k, st[2]) == words(pal_secs, st[3], st[2]):
                out[a + k] = a + k + st[2]
        for (prog, _), (kind, _, size, addr) in states.items():
            if prog == program and kind == "C" and size and addr < resident_end(program):
                w = words(secs, addr, size)
                if w is not None and w == words(pal_secs, addr, size):
                    out.setdefault(addr, addr + size)
        # a PAL C function that follows a linker remnant of its own (a class's 8-byte type-id getter
        # after the last word of the function the linker stripped): NTSC-U's cut joins the two, as
        # nothing proves where the function starts. When the remnant, its padding and the function
        # occur once, together and word for word, in NTSC-U's section, the function starts there.
        by_end = {}
        for (prog, _), (kind, _, size, addr) in states.items():
            if prog == program and size:
                by_end.setdefault(addr + size, []).append((kind, addr, size))
        twinned = {r["pal"] for r in Map().rows if r["program"] == program and r["place"] != "-"}
        for (prog, pname), (kind, _, size, addr) in states.items():
            if prog != program or kind != "C" or not size or addr < resident_end(program) or pname in twinned:
                continue
            for gap in (0, 4):
                prev = [p for p in by_end.get(addr - gap, []) if p[0] == "LINKER_REMNANT"]
                if not prev:
                    continue
                _, paddr, psize = prev[0]
                pal_b = words(pal_secs, paddr, addr + size - paddr)
                if pal_b is None or len(pal_b) < 8:
                    break
                hits = []
                for _, base, d, _ in secs:
                    i = d.find(pal_b)
                    while i >= 0:
                        hits.append(base + i)
                        i = d.find(pal_b, i + 4)
                if len(hits) == 1 and hits[0] % 8 == 0:
                    a = hits[0] + (addr - paddr)
                    out.setdefault(a, a + size)
                break
        if program == "mp_core":
            for a, end in shifted_extents(program, secs, pal_secs, states).items():
                out.setdefault(a, end)
    for r in Map().rows:
        # a twin, or a counterpart PAL's C checks MATCH at (the inventory cut it otherwise)
        ok = r["status"] == "match" or r["status"] == "differs" and r["closeness"] == 100.0
        if r["program"] == program and ok and r["state"] == "C" and ":" not in r["place"]:
            a = int(r["place"], 16)
            out[a] = a + r["size"]
    return out


def shifted_extents(program, secs, pal_secs, states):
    """{start: end} on NTSC-U of PAL functions of PROGRAM (mp_core) whose source is C or ASM_FUNC
    (PAL's inventory cut them where their source entries start and end) found at their PAL place
    moved by the distance of the code around them. mp_core is one link on both discs, its
    functions in the same order; where NTSC-U's cut does not find a function PAL's C proves (a
    wrapper only a tail call reaches, a function after a linker remnant of its own), no twin can
    prove it either. The anchors are the functions whose code (inventory.identity(), every address
    masked) occurs once in each disc's section, kept in order (level_catalogue.lis()); such a PAL
    function between two anchors moved by one distance starts there on NTSC-U when the code there,
    of its size, has its identity."""
    import bisect
    import inventory as inv
    import level_catalogue as lc
    resident = inv.resident_end(program)
    out = {}

    def words(ss, a, n):
        for _, base, d, _ in ss:
            if base <= a and a + n <= base + len(d):
                return d[a - base:a - base + n]
    for section in inv.CORE_SECTIONS[program]:
        try:
            pal_items = section_items(program, section, "pal")
            us_items = section_items(program, section, "us")
        except (KeyError, StopIteration, OSError):
            continue
        keys = collections.Counter(k for _, k in pal_items)
        ukeys = collections.Counter(k for _, k in us_items)
        upos = {k: a for a, k in us_items if ukeys[k] == 1}
        anchors = lc.lis(sorted((a, upos[k]) for a, k in pal_items if keys[k] == 1 and k in upos))
        starts = [a for a, _ in anchors]
        lo_sec, hi_sec = next((b, b + len(d)) for n, b, d, _ in pal_secs if n == section)
        for (prog, _), (kind, _, size, addr) in states.items():
            if prog != program or kind not in ("C", "ASM_FUNC") or not size or not lo_sec <= addr < hi_sec:
                continue
            i = bisect.bisect_right(starts, addr) - 1
            j = bisect.bisect_left(starts, addr + size)
            if i < 0 or j >= len(anchors):
                continue
            delta = anchors[i][1] - anchors[i][0]
            if anchors[j][1] - anchors[j][0] != delta:
                continue
            pal_b, us_b = words(pal_secs, addr, size), words(secs, addr + delta, size)
            if pal_b and us_b and inv.identity(pal_b, 0, resident) == inv.identity(us_b, 0, resident):
                out[addr + delta] = addr + delta + size
    return out


# --- PAL's state ----------------------------------------------------------------------------

def file_hashes(*, legacy_levels=None):
    """Hash address-spelled C and its flags, independent of readable names."""
    out = {}
    import level_tree
    parts = level_tree.read_parts()
    native_parts = us_parts()
    for root in ("src",):
        for d, _, fs in os.walk(os.path.join(ROOT, root)):
            for f in fs:
                if f.endswith(".c"):
                    rel = os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, "/")
                    with open(os.path.join(d, f), "rb") as fh:
                        data = fh.read()
                    named = b'"names/' in data
                    if named:
                        data = srcnames.canon(data.decode()).encode()
                    suffix = parts.get(rel, "").encode() + native_parts.get(rel, "").encode()
                    if b"DNAS_BEGIN(" in data:
                        # C with protected DNAS blocks also depends on both discs' tables of their
                        # random words (tools/dnas.py): a table written again is a change to carry
                        suffix += dnas_tables()
                    out[rel] = hashlib.sha1(data + suffix)
                    # .gitattributes converts older level files to LF on their
                    # first edit. Check the old CRLF representation with exactly
                    # the same flags and tables until the next carry writes LF.
                    if legacy_levels is not None and named and rel in parts and b"\r" not in data:
                        legacy_levels[rel] = hashlib.sha1(data.replace(b"\n", b"\r\n") + suffix).hexdigest()[:12]
    # a native file config/us/joins.txt lists also depends on the C it is compiled after
    source_hashes = {rel: h.digest() for rel, h in out.items()}
    # Read the owners on each disc once for the entire set of joined files.
    joins = us_joins()
    if joins:
        pal, native = level_tree.source_entries(), native_sources_by_us_name()
    for rel in joins:
        if rel in out:
            try:
                sources, context = native_joined_context(rel, sources=pal, native=native)
                out[rel].update(context.encode())
                for src in sources:
                    out[rel].update(src.encode() + b"\0" + source_hashes[src])
            except ValueError as error:
                out[rel].update(("<%s>" % error).encode())
    # a core file's flags are its text_parts.txt line at its start address
    import srcfiles as sf
    import targets
    for name in CORE:
        t = targets.EXECUTABLES[name]
        with open(t.path("parts")) as fh:
            flags = [l for l in fh if l.strip() and not l.startswith("#")]
        for rel, start in sf.read_file_list(t.path("files")):
            if rel in out:
                fl = [l for l in flags if int(l.split()[0], 16) == start]
                out[rel].update("".join(fl).encode())
    return {k: v.hexdigest()[:12] for k, v in out.items()}


def pal_states():
    """{(program, PAL name): (state, source file, size, address)} for the core inventory's
    functions and the level catalogue's shared and level functions."""
    import inventory
    import level_catalogue as lc
    import level_tree
    import progress
    import targets
    out = {}
    inv = inventory.read_inventory(version.cfg("inventory.tsv", v="pal"))
    for name in CORE:
        for rel, (u, fns) in progress.core_functions(targets.EXECUTABLES[name], inv).items():
            for f in fns:
                out[(name, f["name"])] = (f["kind"], rel, f["size"], f["addr"])
    # second entries: an INCLUDE_ASM source entry inside another function (src/ splits a function
    # in two: func_003D3154 is the last word of func_003D30F8). It has no inventory row of its own;
    # its place on NTSC-U is its function's twin plus the same offset.
    import bisect
    for name in CORE:
        fns = sorted((a, n) for (p, _), (k, _, n, a) in out.items() if p == name and n)
        starts = [a for a, _ in fns]
        es = entries_of(name)
        for i, (a, k, rel) in enumerate(es):
            j = bisect.bisect_right(starts, a) - 1
            if k != "INCLUDE_ASM" or j < 0 or a == fns[j][0] or a >= fns[j][0] + fns[j][1]:
                continue
            end = min(es[i + 1][0] if i + 1 < len(es) else 1 << 32, fns[j][0] + fns[j][1])
            out[(name, "func_%08X" % a)] = ("INCLUDE_ASM", rel, end - a, a)
    sources = level_tree.source_entries()
    for name, kind, size, _, remnant, places in lc.read_catalogue(cat_path("pal")):
        if kind not in ("shared", "level"):
            continue
        rel, k = sources.get(name, (None, "INCLUDE_ASM"))
        k = "LINKER_REMNANT" if remnant and k == "INCLUDE_ASM" else k
        out[("levels", name)] = (k, rel, size, places[0][1])
    return out



def entries_of(program):
    """[(address, kind, file)] of a core program's source entries, in address order (PAL)."""
    import progress
    import targets
    return [(a, k, rel) for rel, u, a, k in progress.entries(targets.EXECUTABLES[program])]


def covered(program, addr, size, es=None):
    """[(entry name, offset, size)] of the source entries a PAL core function covers (a function can
    be split into several entries in src/: each is checked at its offset)."""
    import bisect
    es = es or entries_of(program)
    starts = [e[0] for e in es]
    i = max(0, bisect.bisect_right(starts, addr) - 1)
    out = []
    while i < len(es) and es[i][0] < addr + size:
        a = es[i][0]
        end = min(es[i + 1][0] if i + 1 < len(es) else addr + size, addr + size)
        if a >= addr:
            out.append(("func_%08X" % a, a - addr, end - a))
        i += 1
    return out



# --- twins (needs both discs' dumps) ----------------------------------------------------------

def section_items(program, section, v):
    import inventory as inv
    import levels
    secs = inv.elf_sections(levels.core_elf_path(program, v=v))
    base, data = next((a, d) for n, a, d, _ in secs if n == section)
    rows = inv.read_inventory(version.cfg("inventory.tsv", v=v))[program]
    out = []
    for sec, a, n, kind in rows:
        if sec == section:
            body = data[a - base:a - base + n]
            out.append((a, (inv.fingerprint(body, a, inv.resident_end(program)), n)))
    return out


def core_twins():
    """{(program, PAL address): NTSC-U address}"""
    import inventory as inv
    import level_catalogue as lc
    out = {}
    for program in CORE:
        for section in inv.CORE_SECTIONS[program]:
            pairs = align(section_items(program, section, "pal"), section_items(program, section, "us"))
            if program == "mp_core":
                # one link on both discs, its functions in the same order: a copy of repeated code
                # align() pairs out of that order (a far-away stub with the same masked code) is not
                # its twin
                pairs = dict(lc.lis(sorted(pairs.items())))
            for a, b in pairs.items():
                out[(program, a)] = b
    return out


def level_twins():
    """{PAL catalogue name: NTSC-U catalogue row}: in each level, the two discs' places of equal code
    paired in order (unique code as anchors, copies between them: level_catalogue.pair_in_order());
    each PAL row takes the NTSC-U row most of its levels pair it with."""
    import level_catalogue as lc
    pal_rows = [r for r in lc.read_catalogue(cat_path("pal")) if r[1] in ("shared", "level")]
    us_rows = lc.read_catalogue(cat_path("us"))
    key = lambda r: (r[3], r[2])
    pal_lv, us_lv = collections.defaultdict(list), collections.defaultdict(list)
    for r in pal_rows:
        for n, a in r[5]:
            pal_lv[n].append((a, key(r), r[0]))
    us_name = {}
    for r in us_rows:
        for n, a in r[5]:
            us_lv[n].append((a, key(r), r[0]))
            us_name[(n, a)] = r[0]
    pal_name = {(n, a): nm for n, v in pal_lv.items() for a, _, nm in v}
    votes = collections.defaultdict(collections.Counter)
    import difflib
    for n in pal_lv:
        pa = sorted(pal_lv[n])
        ua = sorted(us_lv.get(n, []))
        # the two sequences of code aligned in order (equal code, the longest common runs first)
        sm = difflib.SequenceMatcher(None, [k for _, k, _ in pa], [k for _, k, _ in ua], autojunk=False)
        for i, j, size in sm.get_matching_blocks():
            for t in range(size):
                votes[pa[i + t][2]][ua[j + t][2]] += 1
    by = {r[0]: r for r in us_rows}
    out, taken = {}, set()
    for pn, c in sorted(votes.items(), key=lambda x: -max(x[1].values())):
        for un, _ in c.most_common():
            if un not in taken:
                out[pn] = by[un]
                taken.add(un)
                break
    # code unique on both discs that the alignment missed (moved far): paired by its code alone
    pk, uk = collections.defaultdict(list), collections.defaultdict(list)
    for r in pal_rows:
        pk[key(r)].append(r[0])
    for r in us_rows:
        uk[key(r)].append(r[0])
    for k, v in pk.items():
        if len(v) == 1 and len(uk.get(k, ())) == 1 and v[0] not in out and uk[k][0] not in taken:
            out[v[0]] = by[uk[k][0]]
            taken.add(uk[k][0])
    # copies left over on both sides: in canonical order
    canon = {r[0]: r[5][0] for r in pal_rows}
    ucanon = {r[0]: r[5][0] for r in us_rows}
    for k, v in pk.items():
        left = sorted((n for n in v if n not in out), key=canon.get)
        free = sorted((n for n in uk.get(k, ()) if n not in taken), key=ucanon.get)
        for pn, un in zip(left, free):
            out[pn] = by[un]
            taken.add(un)
    return out


def dnas_tables():
    """The bytes of both versions' tables of the protected DNAS blocks' random words."""
    import dnas
    out = b""
    for v in ("pal", "us"):
        path = dnas.table_path(v)
        if os.path.exists(path):
            with open(path, "rb") as f:
                out += f.read()
    return out


_DNAS_SHAPES = {}


def dnas_shapes(v):
    """{function: [(offset, length) of each protected DNAS block, in order]} of a version's table
    (config/[us/]levels/dnas_blocks.tsv, tools/dnas.py)."""
    if v not in _DNAS_SHAPES:
        import dnas
        out = collections.defaultdict(list)
        for (function, block), row in sorted(dnas.read_table(v).items()):
            out[function].append((row.offset, row.length))
        _DNAS_SHAPES[v] = dict(out)
    return _DNAS_SHAPES[v]


def same_dnas_shape(pal, us, pal_size, us_size):
    """Both discs protect the same spans of equal-size functions."""
    shape = dnas_shapes("pal").get(pal)
    return bool(shape) and pal_size == us_size and dnas_shapes("us").get(us) == shape


def align(pal_items, us_items):
    """level_catalogue.align(): the two sequences of code aligned in order."""
    import level_catalogue as lc
    return lc.align(pal_items, us_items)


def gap_pairs(pal_order, us_order, twin):
    """Counterparts by position: PAL functions with no twin, between two PAL functions whose twins
    are in US_ORDER, against the NTSC-U functions between those twins, when there are as many of
    each. PAL_ORDER, US_ORDER: [name] in address order; TWIN: {PAL name: NTSC-U name}."""
    upos = {n: i for i, n in enumerate(us_order)}
    out = {}
    anchors = [(i, upos[twin[n]]) for i, n in enumerate(pal_order) if twin.get(n) in upos]
    for (i0, j0), (i1, j1) in zip(anchors, anchors[1:]):
        if i1 - i0 > 1 and j1 - j0 == i1 - i0 and j1 > j0:
            for k in range(1, i1 - i0):
                out[pal_order[i0 + k]] = us_order[j0 + k]
    return out


def documented_remnant_pairs(pal_rows, us_rows, twin, requested):
    """Confirm named counterparts across a gap containing an unpaired linker remnant."""
    if not requested:
        return {}
    pal_by = {r[0]: r for r in pal_rows}
    us_by = {r[0]: r for r in us_rows}
    us_anchors = set(twin.values())

    def ordered_functions(rows, anchors):
        by_level = collections.defaultdict(list)
        for name, _, _, _, remnant, places in rows:
            if not remnant or name in anchors:
                for level, address in places:
                    by_level[level].append((address, name))
        return {level: [name for _, name in sorted(items)] for level, items in by_level.items()}

    pal_order = ordered_functions(pal_rows, twin)
    us_order = ordered_functions(us_rows, us_anchors)
    per_level = {}
    confirmed = {}
    for pal, us in requested:
        left, right = pal_by.get(pal), us_by.get(us)
        if not left or not right or left[4] or right[4] or pal in twin or us in us_anchors:
            continue
        sites = dict(right[5])
        if not sites or sites.keys() != dict(left[5]).keys():
            continue
        for level in sites:
            if level not in per_level:
                per_level[level] = gap_pairs(pal_order[level], us_order[level], twin)
            if per_level[level].get(pal) != us:
                break
        else:
            level = left[5][0][0]
            confirmed["levels", pal] = us, "%02d:%08X" % (level, sites[level]), right[2]
    return confirmed


def counterparts(states, ct, lt, documented=()):
    """{(program, PAL name): (NTSC-U name, place, size)} for PAL functions with no twin: the NTSC-U
    function in the same place between twinned neighbours (its code differs: 50 Hz against 60 Hz
    constants, a moved field, other code). Its NTSC-U C goes in src/us/."""
    import inventory as inv
    import level_catalogue as lc
    out = {}
    pal_inv = inv.read_inventory(version.cfg("inventory.tsv", v="pal"))
    us_inv = inv.read_inventory(version.cfg("inventory.tsv", v="us"))
    for program in CORE:
        for section in inv.CORE_SECTIONS[program]:
            po = ["func_%08X" % a for sec, a, n, k in pal_inv[program] if sec == section]
            uo = ["func_%08X" % a for sec, a, n, k in us_inv[program] if sec == section]
            usize = {"func_%08X" % a: n for sec, a, n, k in us_inv[program] if sec == section}
            twin = {"func_%08X" % a: "func_%08X" % b for (p, a), b in ct.items() if p == program}
            for pn, un in gap_pairs(po, uo, twin).items():
                out[(program, pn)] = (un, un[5:], usize[un])
    pal_rows = lc.read_catalogue(cat_path("pal"))
    us_rows = lc.read_catalogue(cat_path("us"))
    us_by = {r[0]: r for r in us_rows}
    twin = {p: r[0] for p, r in lt.items()}
    pal_lv, us_lv = collections.defaultdict(list), collections.defaultdict(list)
    for r in pal_rows:
        for n, a in r[5]:
            pal_lv[n].append((a, r[0]))
    for r in us_rows:
        for n, a in r[5]:
            us_lv[n].append((a, r[0]))
    canon = {r[0]: r[5][0][0] for r in pal_rows if r[1] in ("shared", "level")}
    for n in pal_lv:
        po = [x for _, x in sorted(pal_lv[n])]
        uo = [x for _, x in sorted(us_lv.get(n, []))]
        for pn, un in gap_pairs(po, uo, twin).items():
            if canon.get(pn) == n and ("levels", pn) not in out and us_by[un][1] in ("shared", "level"):
                place = dict(us_by[un][5])[n]
                out[("levels", pn)] = (un, "%02d:%08X" % (n, place), us_by[un][2])
    assigned = {row[0] for (program, _), row in out.items() if program == "levels"}
    missing = [(p, u) for p, u in documented if ("levels", p) not in out and u not in assigned]
    out.update(documented_remnant_pairs(pal_rows, us_rows, twin, missing))
    return out


def read_level_pairs(filename, *, include_evidence=False):
    """Read a table of PAL and NTSC-U level functions with evidence for each pair."""
    path = version.cfg("levels", filename, v="us")
    pairs = []
    if not os.path.exists(path):
        return pairs
    with open(path, encoding="utf-8") as stream:
        for number, line in enumerate(stream, 1):
            if not line.strip() or line.startswith("#"):
                continue
            fields = line.rstrip("\n").split("\t", 2)
            if len(fields) != 3 or not fields[2].strip():
                sys.exit("%s:%d: expected PAL name, NTSC-U name and evidence" % (path, number))
            pairs.append(tuple(fields if include_evidence else fields[:2]))
    return pairs


def distinct_level_pairs():
    """Documented regional differences, including pairs separated by linker remnants."""
    return read_level_pairs("distinct_pairs.tsv")


def distinct_core_pairs():
    """{(program, PAL name): NTSC-U name} of executable pairs with a proven scalar difference."""
    path = version.cfg("distinct_core_pairs.tsv", v="us")
    pairs = {}
    used = set()
    if not os.path.exists(path):
        return pairs
    with open(path, encoding="utf-8") as stream:
        for number, line in enumerate(stream, 1):
            if not line.strip() or line.startswith("#"):
                continue
            fields = line.rstrip("\n").split("\t", 3)
            if len(fields) != 4:
                sys.exit("%s:%d: expected program, PAL name, NTSC-U name and evidence" % (path, number))
            program, pal, us, evidence = fields
            if program not in CORE or not evidence.strip() \
                    or not all(re.fullmatch(r"func_[0-9A-F]{8}", name) for name in (pal, us)):
                sys.exit("%s:%d: distinct core pairs need two executable function names and evidence" % (path, number))
            if (program, pal) in pairs or (program, us) in used:
                sys.exit("%s:%d: a function appears in more than one distinct core pair" % (path, number))
            pairs[program, pal] = us
            used.add((program, us))
    return pairs


def relocated_level_pairs():
    """Pairs whose catalogue fingerprints include a verified address operand."""
    return read_level_pairs("relocated_pairs.tsv")


def level_anchors(filename):
    """Optional PAL=NTSC-U anchor columns after each pair's evidence in a level pair table."""
    return {(pal, us): evidence.split("\t")[1:]
            for pal, us, evidence in read_level_pairs(filename, include_evidence=True)
            if "\t" in evidence}


def relocated_level_anchors():
    """Optional PAL=NTSC-U anchor columns after each relocated pair's evidence."""
    return level_anchors("relocated_pairs.tsv")


def distinct_level_anchors():
    """Optional anchor columns of a distinct pair that its neighbours do not place, for example
    when the function before it is an identical linker remnant paired in another position."""
    return level_anchors("distinct_pairs.tsv")


def relocated_anchors_agree(pal, us, anchors, pal_rows, us_rows):
    """Two unique exact-code anchors at consistent displacements in both catalogues."""
    left, right = pal_rows.get(pal), us_rows.get(us)
    if not left or not right or left[4] or right[4] or left[2] != right[2] or len(anchors) != 2:
        return False
    pal_sites, us_sites = dict(left[5]), dict(right[5])
    if not pal_sites or not pal_sites.keys() <= us_sites.keys():
        return False
    used_pal, used_us = {pal}, {us}
    for spec in anchors:
        p, sep, u = spec.partition("=")
        a, b = pal_rows.get(p), us_rows.get(u)
        if not sep or not a or not b or a[4] or b[4] or a[2:4] != b[2:4] or p in used_pal or u in used_us:
            return False
        used_pal.add(p)
        used_us.add(u)
        offsets = set()
        for anchor, sites, rows in ((a, pal_sites, pal_rows), (b, us_sites, us_rows)):
            positions = dict(anchor[5])
            copies = collections.Counter(n for r in rows.values() if not r[4] and r[2:4] == anchor[2:4]
                                         for n, _ in r[5] if n in sites)
            if not sites.keys() <= positions.keys() or any(copies[n] != 1 for n in sites):
                return False
            offsets.update(positions[n] - addr for n, addr in sites.items())
        if len(offsets) != 1 or 0 in offsets:
            return False
    return True


def pair_versions(states):
    """Build the primary twins, positional counterparts and additional level twins for the US map."""
    cores = core_twins()
    levels = level_twins()
    distinct_core = distinct_core_pairs()
    distinct = distinct_level_pairs()
    for (program, pal), us in distinct_core.items():
        key = program, symbols.function_address(pal)
        if cores.get(key) == symbols.function_address(us):
            del cores[key]
    for pal, us in distinct:
        if levels.get(pal, (None,))[0] == us:
            del levels[pal]
    different = counterparts(states, cores, levels, distinct)
    for key, us in distinct_core.items():
        if different.get(key, (None,))[0] != us:
            sys.exit("%s %s and %s are named in distinct_core_pairs.tsv but do not pair by position" % (*key, us))
    anchored = distinct_level_anchors()
    for pal, us in distinct:
        key = "levels", pal
        if different.get(key, (None,))[0] == us:
            continue
        proof = anchored.get((pal, us))
        taken = {row[0] for (program, _), row in different.items() if program == "levels"}
        if proof and key not in different and us not in taken:
            import level_catalogue as lc
            pal_rows = {row[0]: row for row in lc.read_catalogue(cat_path("pal"))}
            us_rows = {row[0]: row for row in lc.read_catalogue(cat_path("us"))}
            if relocated_anchors_agree(pal, us, proof, pal_rows, us_rows):
                level = pal_rows[pal][5][0][0]
                different[key] = us, "%02d:%08X" % (level, dict(us_rows[us][5])[level]), us_rows[us][2]
                continue
        sys.exit("%s and %s are named in distinct_pairs.tsv but do not pair by position" % (pal, us))
    relocated = relocated_level_pairs()
    supplemental = {}
    if relocated:
        import level_catalogue as lc
        us_rows = {row[0]: row for row in lc.read_catalogue(cat_path("us"))}
        pal_rows = {row[0]: row for row in lc.read_catalogue(cat_path("pal"))}
        anchors = relocated_level_anchors()
        assigned = {row[0] for row in levels.values()}
        assigned.update(name for program, name in native_sources_by_us_name() if program == "levels")
        for pal, us in relocated:
            key = ("levels", pal)
            state = states.get(key)
            counterpart = different.get(key)
            row = us_rows.get(us)
            proof = anchors.get((pal, us))
            if proof:
                if not relocated_anchors_agree(pal, us, proof, pal_rows, us_rows):
                    sys.exit("%s and %s in relocated_pairs.tsv have inconsistent or ambiguous anchors" % (pal, us))
                if not counterpart and pal not in levels:
                    counterpart = us, "%02d:%08X" % row[5][0], row[2]
            if (pal, us) in distinct or not state or state[0] != "C" or not counterpart \
                    or counterpart[0] != us or counterpart[2] != state[2] or not row \
                    or row[2] != state[2] or row[1] not in ("shared", "level") or row[4]:
                sys.exit("%s and %s in relocated_pairs.tsv must be equal-sized positional counterparts with PAL C"
                         % (pal, us))
            if us in assigned or any(p != key and p[0] == "levels" and pair[0] == us
                                     for p, pair in different.items()):
                sys.exit("%s in relocated_pairs.tsv already has a PAL twin" % us)
            if pal in levels:
                new_levels = {n for n, _ in row[5]}
                original_levels = {n for n, _ in levels[pal][5]}
                pal_levels = {n for n, _ in pal_rows[pal][5]}
                if len(new_levels) != len(row[5]) or new_levels & original_levels \
                        or not new_levels <= pal_levels:
                    sys.exit("%s in relocated_pairs.tsv must add distinct PAL source levels" % us)
                supplemental[pal] = row
            else:
                levels[pal] = row
            assigned.add(us)
            different.pop(key, None)
    return cores, levels, different, supplemental


# --- checks ------------------------------------------------------------------------------------

def chunk_text(program, rel, name, block_only=False):
    """The block of `name` in its source file (its C and its own declarations); BLOCK_ONLY: only
    from its localdecomp:start marker (the text before it is its file's context already)."""
    if block_only:
        text = chunk_text(program, rel, name)
        i = text.find("/* localdecomp:start %s " % symbols.source(program, name))
        return text[i:] if i >= 0 else text
    if program == "levels":
        import level_tree
        _, chunks = level_tree.parse_source(rel)
        return next(body for n, _, body in chunks if n == name)
    import srcfiles as sf
    _, _, chunks = sf.split_file(srcnames.canon(sf.read_source(rel)))
    addr = symbols.function_address(name)
    return "".join(body for a, _, body in chunks if a == addr)


RESULT = re.compile(r"^(func_\w+): (MATCH|(\d+) diff)", re.M)


def ps2as(program, rel):
    """True when the PAL core file `rel` is compiled with @ps2as (its text_parts.txt line)."""
    import srcfiles as sf
    import targets
    t = targets.EXECUTABLES[program]
    start = dict(sf.read_file_list(t.path("files"))).get(rel)
    with open(t.path("parts")) as fh:
        for line in fh:
            f = line.split("#", 1)[0].split()
            if f and start is not None and int(f[0], 16) == start:
                return "@ps2as" in f
    return False


def run_check(program, names, path, a, extra=()):
    """{name: (MATCH?, diffs)} of functions on NTSC-U through tools/check.py --version us; a name
    with no result maps to (None, the output's tail)."""
    cmd = [sys.executable, os.path.join(ROOT, "tools", "check.py"), "--version", "us", path] + list(names) + \
        ["--quiet"] + list(extra) + ["--toolchain", a.toolchain] + (["--runner", a.runner] if a.runner else []) + \
        (["--ee29", a.ee29] if a.ee29 else []) + (["--ee296", a.ee296] if a.ee296 else []) + \
        (["--eeas", a.eeas] if getattr(a, "eeas", None) else [])
    if program != "levels":
        cmd += ["--target", program]
    env = dict(os.environ, UYA_VERSION="us")
    try:
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=600, env=env)
        out = p.stdout + p.stderr
    except subprocess.TimeoutExpired:
        out = "timeout"
    got = {x[0]: (x[1] == "MATCH", int(x[2] or 0)) for x in RESULT.findall(out if out != "timeout" else "")}
    return {n: got.get(n, (None, out[-300:])) for n in names}


def near_misses():
    """[(program, PAL name, path)] of nonmatching/<program>/func_*.c"""
    out = []
    for program in CORE:
        d = os.path.join(ROOT, "nonmatching", program)
        if os.path.isdir(d):
            for f in sorted(os.listdir(d)):
                if re.match(r"^func_[0-9A-F]{8}\.c$", f):
                    out.append((program, f[:-2], os.path.join(d, f)))
    return out


def write(a):
    old = Map()
    def row_key(r):
        return r["program"], r["pal"], r["us"], r["state"]

    old_rows = {row_key(r): r for r in old.rows}
    states = pal_states()
    hashes = file_hashes()
    ct, lt, cp, supplemental = pair_versions(states)
    rows = []
    for (program, name), (state, rel, size, addr) in sorted(states.items()):
        if program == "levels":
            tw = lt.get(name)
            twin_name = tw[0] if tw else "-"
            place = "%02d:%08X" % tw[5][0] if tw else "-"
        else:
            b = ct.get((program, addr))
            if b is None and state == "INCLUDE_ASM":      # a second entry: its function's twin, same offset
                host = [a for (p, _), (_, _, n, a) in states.items() if p == program and a < addr < a + n
                        and (p, a) in ct]
                if host:
                    b = ct[(program, host[0])] + addr - host[0]
            twin_name = ("func_%08X" % b) if b is not None else "-"
            place = "%08X" % b if b is not None else "-"
        h = hashes.get(rel, "-") if state == "C" else "-"
        status = "none" if twin_name == "-" else ("match" if state in FINAL[1:] else
                                               "asm" if state == "INCLUDE_ASM" else "check")
        rows.append({"pal": name, "program": program, "us": twin_name, "place": place, "size": size,
                     "state": state, "status": status, "closeness": 100.0 if status == "match" else 0.0,
                     "hash": h, "rel": rel})
        if program == "levels" and name in supplemental:
            extra = supplemental[name]
            rows.append(dict(rows[-1], us=extra[0], place="%02d:%08X" % extra[5][0],
                             check_levels=[n for n, _ in extra[5]]))
    for program, name, path in near_misses():
        st = states.get((program, name))
        if st is None:
            continue
        b = ct.get((program, st[3]))
        with open(path, "rb") as fh:
            h = hashlib.sha1(fh.read()).hexdigest()[:12]
        rows.append({"pal": name, "program": program, "us": "func_%08X" % b if b is not None else "-",
                     "place": "%08X" % b if b is not None else "-", "size": st[2], "state": "near",
                     "status": "near" if b is not None else "none", "closeness": 0.0, "hash": h,
                     "rel": os.path.relpath(path, ROOT), "path": path})
    # NTSC-U's own C (src/us/), checked with --native
    import inventory as inv
    import level_catalogue as lc
    us_inv = inv.read_inventory(version.cfg("inventory.tsv", v="us"))
    us_cat = {r[0]: r for r in lc.read_catalogue(cat_path("us"))}
    native_sources = native_sources_by_us_name()
    for (program, name), (src_name, rel) in sorted(native_sources.items()):
        if program == "levels":
            r = us_cat.get(name)
            place, size = ("%02d:%08X" % r[5][0], r[2]) if r else ("-", 0)
        else:
            size = next((n for sec, a, n, k in us_inv.get(program, []) if "func_%08X" % a == name), 0)
            place = name[5:] if size else "-"
        rows.append({"pal": "-", "program": program, "us": name, "place": place, "size": size, "state": "C",
                     "status": "check", "closeness": 0.0, "hash": hashes.get(rel, "-"), "rel": rel,
                     "source_name": src_name})
    # PAL functions with no twin: their NTSC-U counterpart, whose bytes differ (src/us/)
    for r in rows:
        if r["us"] == "-" and r["state"] != "near" and (r["program"], r["pal"]) in cp:
            r["us"], r["place"], us_size = cp[(r["program"], r["pal"])]
            r["status"] = "differs"
            r["counterpart"] = True
            # a function with protected DNAS blocks (tools/dnas.py): Sony's tool drew other random
            # words for each disc, so the stored bytes differ where the code is the same. With the
            # same blocks at the same places on both discs it is a twin when the shared C checks
            # MATCH there (the check protects the object with NTSC-U's words), as any twin is.
            r["dnas"] = r["program"] == "levels" and same_dnas_shape(r["pal"], r["us"], r["size"], us_size)
    # NTSC-U's own functions that no PAL function pairs with (no twin, no counterpart, no src/us/ C):
    # a row each, so that their names exist in the NTSC-U view (the port roots them)
    named = {(r["program"], r["us"]) for r in rows if r["us"] != "-"}
    for program in CORE:
        for sec, ua, n, kind in us_inv.get(program, []):
            name = "func_%08X" % ua
            if kind == "function" and (program, name) not in named:
                rows.append({"pal": "-", "program": program, "us": name, "place": "%08X" % ua, "size": n,
                             "state": "-", "status": "us-only", "closeness": 0.0, "hash": "-", "rel": "-"})
    # checks: C with a twin, and near misses with one; unchanged rows keep their result
    jobs = []
    tmp = tempfile.mkdtemp(prefix="version_map_")
    whole = collections.defaultdict(list)       # (program, file) -> rows: PAL C checked in its whole file
    for r in rows:
        if r["status"] not in ("check", "near") and not (r["status"] == "differs" and r["state"] == "C"):
            continue
        prev = old_rows.get(row_key(r))
        if not r.get("check_levels") and prev and prev["hash"] == r["hash"] \
                and prev["place"] == r["place"] and prev["status"] != "check" \
                and (prev["status"] == "match" or prev["status"] != "nomatch" and prev["closeness"] > 0) \
                and not a.recheck:
            # the earlier result, when it was a result of the same kind of check
            if r["status"] == "check" and prev["status"] in ("match", "nomatch") or prev["status"] == r["status"] \
                    or r.get("dnas") and prev["status"] == "match":
                r["status"], r["closeness"] = prev["status"], prev["closeness"]
                continue
        if a.pairs_only:
            r["status"] = "nomatch" if r["state"] == "C" else "near"
            continue
        if r.get("source_name"):
            jobs.append(([r], r["program"], [r["source_name"]], os.path.join(ROOT, r["rel"]), ["--native"]))
        elif r["state"] == "near":
            jobs.append(([r], r["program"], [r["pal"]], r["path"], []))
        elif r["program"] != "levels" and not ps2as(r["program"], r["rel"]):
            # the way the build compiles it: the whole source file, alone, with its flags (not an
            # @ps2as file: the build assembles its INCLUDE_ASM blocks apart, Ps2EeAs cannot read them)
            whole[(r["program"], r["rel"])].append(r)
        elif r["program"] != "levels":
            path = os.path.join(tmp, "%s_%s.c" % (r["program"], r["pal"]))
            with open(path, "w") as fh:
                fh.write(chunk_text(r["program"], r["rel"], r["pal"], block_only=True))
            jobs.append(([r], r["program"], [r["pal"]], path, []))
        else:
            path = os.path.join(tmp, "%s_%s.c" % (r["program"], r["pal"]))
            with open(path, "w") as fh:
                fh.write(chunk_text(r["program"], r["rel"], r["pal"]))
            jobs.append(([r], r["program"], [r["pal"]], path, []))
    ents = {p: entries_of(p) for p in CORE}
    for (program, rel), rs in whole.items():
        names = []
        for r in rs:
            r["parts"] = [n for n, _, _ in covered(program, symbols.function_address(r["pal"]), r["size"], ents[program])
                          if any(e[0] == symbols.function_address(n) and e[1] == "C" for e in ents[program])] or [r["pal"]]
            names += r["parts"]
        jobs.append((rs, program, list(dict.fromkeys(names)), os.path.join(ROOT, rel), ["--no-context"]))

    def apply(r, ok, diffs):
        words = max(1, r["size"] // 4)
        if ok is not None and r["hash"] == "unchecked":     # a later fallback got a result
            r["hash"] = hashes.get(r["rel"], "-")
        if ok is None:
            r["status"] = "nomatch" if r["state"] == "C" else "near"
            r["closeness"] = 0.0
            r["hash"] = "unchecked"           # checked again by the next --write
            print("%s %s: no result (%s)" % (r["program"], r["pal"], str(diffs).strip()[-200:]), flush=True)
        elif r["state"] == "near" or r["status"] == "differs" and not (ok and r.get("dnas")):
            # a near miss, or PAL's C at the NTSC-U function with other bytes: a fuzzy figure only
            r["closeness"] = round(max(0.0, 100.0 * (1 - diffs / words)), 2) if not ok else 100.0
        else:
            r["status"] = "match" if ok else "nomatch"
            r["closeness"] = 100.0 if ok else round(max(0.0, 100.0 * (1 - diffs / words)), 2)

    def evaluate(job):
        rs, program, names, path, extra = job
        check_levels = rs[0].get("check_levels")
        if not check_levels:
            return run_check(program, names, path, a, extra)
        name, = names
        results = [run_check(program, names, path, a, [*extra, "--target", "level_%02d" % number])[name]
                   for number in check_levels]
        missing = next((result for result in results if result[0] is None), None)
        return {name: missing or (all(ok for ok, _ in results), max(diffs for _, diffs in results))}

    # tools/check.py --version us reads the map: the twins and counterparts go to disk first
    save(rows)
    print("%d checks to run on NTSC-U (%d compiles)" % (sum(len(j[2]) for j in jobs), len(jobs)), flush=True)
    retry = []
    with ThreadPoolExecutor(a.jobs) as ex:
        for (rs, program, names, path, extra), res in zip(jobs, ex.map(evaluate, jobs)):
            for r in rs:
                if r.get("parts"):
                    got = [res[n] for n in r["parts"]]
                    ok = None if any(g[0] is None for g in got) else all(g[0] for g in got)
                    diffs = next((g[1] for g in got if g[0] is None), None) if ok is None else sum(g[1] for g in got)
                else:
                    ok, diffs = res[r.get("source_name", r["pal"])]
                if ok is None and "--no-context" in extra:
                    retry.append(r)          # then as a block in its file's context
                else:
                    apply(r, ok, diffs)
        rjobs = []
        for r in retry:
            path = os.path.join(tmp, "%s_%s.c" % (r["program"], r["pal"]))
            with open(path, "w") as fh:
                fh.write(chunk_text(r["program"], r["rel"], r["pal"]))
            rjobs.append((r, path))
        again = []
        for (r, path), res in zip(rjobs, ex.map(lambda j: run_check(j[0]["program"], [j[0]["pal"]], j[1], a), rjobs)):
            if res[r["pal"]][0] is None and "<source file context>" in str(res[r["pal"]][1]):
                p2 = path[:-2] + "_block.c"
                with open(p2, "w") as fh:
                    fh.write(chunk_text(r["program"], r["rel"], r["pal"], block_only=True))
                again.append((r, p2))
            else:
                apply(r, *res[r["pal"]])
        for (r, path), res in zip(again, ex.map(lambda j: run_check(j[0]["program"], [j[0]["pal"]], j[1], a), again)):
            apply(r, *res[r["pal"]])
        # Some functions need the compiler state of their complete PAL level owner.
        # Only the selected function is sliced and checked, including every US placement.
        if not a.pairs_only:
            import level_tree
            level_slices = [r for r in rows if r["program"] == "levels" and r["state"] == "C"
                            and r["pal"] != "-" and r["us"] != "-"
                            and ("levels", r["us"]) not in native_sources
                            and ((r["status"] == "nomatch" and level_tree.whole_c_owner(r["pal"], r["rel"]))
                                 or ((r["status"] == "nomatch" or r["status"] == "differs" and r.get("dnas"))
                                     and level_tree.sony_context_owner(r["rel"])))]
            def check_slice(r):
                return run_check("levels", [r["pal"]], os.path.join(ROOT, r["rel"]), a,
                                 ["--whole-level"])[r["pal"]]

            for r, result in zip(level_slices, ex.map(check_slice, level_slices)):
                if result[0]:
                    print("levels %s: checked as a whole PAL owner slice: MATCH" % r["pal"], flush=True)
                    apply(r, *result)
    # last resort for core C the checker could not reproduce in isolation (a file of several
    # functions in one entry, an @ps2as file's slices): the full build's own object of the file
    last = [
        r for r in rows
        if r["program"] in CORE
        and r["pal"] != "-"
        and r["state"] == "C"
        and r["status"] == "nomatch"
    ]
    if last and not a.pairs_only:
        import targets
        import srcfiles as sf

        def obj(r):
            t = targets.EXECUTABLES[r["program"]]
            u = t.unit_for(symbols.function_address(r["pal"]))
            return os.path.join(ROOT, t.workdir(u), sf.object_stem(r["rel"]) + ".o")
        todo = [r for r in last if os.path.exists(obj(r))]
        with ThreadPoolExecutor(a.jobs) as ex:
            for r, res in zip(todo, ex.map(lambda r: run_check(r["program"], [r["pal"]], os.path.join(ROOT, r["rel"]), a,
                                                               ["--object", obj(r), "--no-context"]), todo)):
                if res[r["pal"]][0] is not None:
                    print("%s %s: checked in the build's object: %s" % (r["program"], r["pal"],
                          "MATCH" if res[r["pal"]][0] else "%d diff" % res[r["pal"]][1]), flush=True)
                    apply(r, *res[r["pal"]])
    # a check without a result, or one through the build's object, says nothing about src/us/: PAL's C
    # at an NTSC-U function with other bytes still differs there
    for r in rows:
        if r.get("counterpart") and r["status"] == "nomatch":
            r["status"] = "differs"
    save(rows)
    c = collections.Counter((r["state"] if r["state"] != "near" else "near", r["status"]) for r in rows)
    for k in sorted(c):
        print("%-16s %-8s %d" % (k[0], k[1], c[k]))
    print("wrote", os.path.relpath(MAP, ROOT))


def exceptions():
    """{(program, PAL name): why} of config/us/exceptions.tsv"""
    out = {}
    p = version.cfg("exceptions.tsv", v="us")
    if os.path.exists(p):
        with open(p, encoding="utf-8") as fh:
            for line in fh:
                if line.strip() and not line.startswith("#"):
                    prog, name, why = line.rstrip("\n").split("\t", 2)
                    out[(prog, name)] = why
    return out


def save(rows):
    lines = [HEAD.rstrip("\n")]
    for r in rows:
        lines.append("\t".join([r["pal"], r["program"], r["us"], r["place"], str(r["size"]), r["state"],
                                r["status"], "%.2f" % r["closeness"], r["hash"]]))
    with open(MAP, "w", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")


def check():
    """The map agrees with src/ (no disc needed). Returns the problems."""
    m = Map()
    if not m.rows:
        return ["config/us/map.tsv is missing (python3 tools/version_map.py --write)"]
    states = pal_states()
    legacy_levels = {}
    hashes = file_hashes(legacy_levels=legacy_levels)
    problems = []
    seen = set()
    exc = exceptions()
    for key, us in distinct_core_pairs().items():
        row = m.by_pal.get(key)
        if not row or (row["us"], row["place"], row["status"]) != (us, us[5:], "differs"):
            problems.append("%s %s and %s in distinct_core_pairs.tsv are out of step with the US map" % (*key, us))
    for pal, us in distinct_level_pairs():
        row = m.by_pal.get(("levels", pal))
        if not row or row["us"] != us or row["status"] != "differs":
            problems.append("%s and %s in distinct_pairs.tsv are out of step with the US map" % (pal, us))
    relocated = set(relocated_level_pairs())
    carried = {(r["pal"], r["us"]) for r in m.rows if r["program"] == "levels"
               and (r["state"], r["status"]) == ("C", "match")}
    for pal, us in sorted(relocated):
        if (pal, us) not in carried:
            problems.append("%s and %s in relocated_pairs.tsv must check MATCH as shared C" % (pal, us))
    anchors = relocated_level_anchors()
    if anchors:
        import level_catalogue as lc
        pal_rows = {r[0]: r for r in lc.read_catalogue(cat_path("pal"))}
        us_rows = {r[0]: r for r in m.us_level_rows()}
        for (pal, us), proof in anchors.items():
            if not relocated_anchors_agree(pal, us, proof, pal_rows, us_rows):
                problems.append("%s and %s in relocated_pairs.tsv have inconsistent or ambiguous anchors" % (pal, us))
    import c_objects
    built = c_objects.read_built()
    if m.supplemental:
        catalogue = {row[0]: row for row in m.us_level_rows()}
        owners = collections.Counter(r["us"] for r in m.rows if r["program"] == "levels")
        for pal, supplements in m.supplemental.items():
            primary = m.by_pal["levels", pal]
            numbers = set()
            for r in (primary, *supplements):
                us = r["us"]
                row = catalogue.get(us)
                here = {n for n, _ in row[5]} if row else set()
                if not row or not here or len(here) != len(row[5]) or numbers & here \
                        or r["size"] != row[2] or r["size"] != primary["size"] \
                        or r["place"] != "%02d:%08X" % row[5][0]:
                    problems.append("%s and %s must identify distinct US level placements of the same size" % (pal, us))
                numbers.update(here)
            for r in supplements:
                us = r["us"]
                if (pal, us) not in relocated or owners[us] != 1:
                    problems.append("%s and %s need a unique supplemental entry in relocated_pairs.tsv" % (pal, us))
            expected = {"level_%02d" % n for n in numbers}
            if built is not None and c_objects.carried_level_targets(built.get(("levels", pal)), expected) is None:
                problems.append("%s has stale NTSC-U placement coverage in config/us/built.tsv" % pal)
    for r in m.rows:
        if r["state"] == "near" or r["pal"] == "-":
            continue
        key = (r["program"], r["pal"])
        seen.add(key)
        st = states.get(key)
        if st is None:
            problems.append("%s %s is in config/us/map.tsv but no longer a PAL function" % key)
            continue
        if st[0] != r["state"]:
            problems.append("%s %s is %s in src/ but %s in config/us/map.tsv: not carried to NTSC-U"
                            % (key + (st[0], r["state"])))
            continue
        if st[0] == "C" and r["hash"] not in (hashes.get(st[1], "-"), legacy_levels.get(st[1])):
            problems.append("%s %s: %s changed since config/us/map.tsv was written: not carried to NTSC-U"
                            % (key + (st[1],)))
        if key in exc:
            if r["status"] == "match":
                problems.append("%s %s matches on NTSC-U now: remove its line from config/us/exceptions.tsv" % key)
            continue
        if st[0] == "C" and r["status"] == "match" and built is not None and key not in built:
            # every match is carried into the NTSC-U build; where it stays assembly,
            # config/us/built.tsv says why (and the NTSC-U report does not count it)
            problems.append("%s %s checks MATCH on NTSC-U but is not in config/us/built.tsv: not carried into "
                            "the NTSC-U build (tools/carry_us.sh)" % key)
        if st[0] in FINAL and r["us"] != "-" and r["status"] not in ("match", "differs"):
            problems.append("%s %s is final on PAL and its NTSC-U twin %s has the same code, but it is %s there"
                            % (key + (r["us"], r["status"])))
    for key, st in states.items():
        if key not in seen and st[0] in FINAL:
            problems.append("%s %s (%s) is not in config/us/map.tsv: not carried to NTSC-U" % (key + (st[0],)))
    native = {(r["program"], r["us"]): r for r in m.rows if r["pal"] == "-"}
    for (program, name), (symbol, rel) in native_sources_by_us_name().items():
        r = native.get((program, name))
        key = program, symbol
        if r is None:
            problems.append("%s %s (src/us/) is not in config/us/map.tsv" % key)
        elif r["hash"] != hashes.get(rel, "-"):
            problems.append("%s %s: %s changed since config/us/map.tsv was written" % (key + (rel,)))
        elif r["status"] != "match":
            problems.append("%s %s (src/us/) does not check MATCH on NTSC-U (%s): near misses go in nonmatching/"
                            % (key + (r["status"],)))
    twins = {(r["program"], r["us"]) for r in m.rows if r["us"] != "-" and r["pal"] != "-"
             and r["status"] not in ("differs", "near")}
    for r in m.rows:
        if r["pal"] == "-" and (r["program"], r["us"]) in twins:
            problems.append("src/us/ has C for %s %s, whose code is a PAL function's: shared code is one "
                            "source, in src/" % (r["program"], r["us"]))
    return problems


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--pairs-only", action="store_true", help="with --write: no checks (unchecked C is nomatch)")
    ap.add_argument("--recheck", action="store_true", help="with --write: check every function again")
    ap.add_argument("-j", "--jobs", type=int, default=8)
    ap.add_argument("--toolchain", default=os.environ.get("UYA_TOOLCHAIN"))
    ap.add_argument("--runner", default=os.environ.get("UYA_RUNNER"))
    ap.add_argument("--ee29", default=os.environ.get("UYA_EE29"), help="Sony ee-gcc 2.9-ee folder (@ee29 files)")
    ap.add_argument("--ee296", default=os.environ.get("UYA_EE296"), help="Sony ee-gcc 2.96-ee folder (@ee296 files)")
    ap.add_argument("--eeas", default=os.environ.get("UYA_EEAS"), help="Sony's ee-as 2.10-ee program (@eeas files)")
    a = ap.parse_args()
    if a.write:
        if not a.pairs_only and not a.toolchain:
            sys.exit("--write needs --toolchain (and --runner) for the checks")
        write(a)
    if a.check or not a.write:
        problems = check()
        for p in problems[:50]:
            print("error:", p)
        if len(problems) > 50:
            print("... and %d more" % (len(problems) - 50))
        print("config/us/map.tsv: %s" % ("in step with src/" if not problems else "%d problems" % len(problems)))
        sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
