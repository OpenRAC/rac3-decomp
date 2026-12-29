#!/usr/bin/env python3
"""asian.py: the Japanese and Korean discs' functions, and the C that builds them.

    python3 tools/asian.py --version jp tables          # config/jp/: the function tables and the map (dumps)
    python3 tools/asian.py --version jp objects [NAME]  # build/jp/cobj/: the C object of each function
    python3 tools/asian.py --version jp check           # the tables agree with each other and with src/ (no disc)
    python3 tools/asian.py --version jp list [STATE]    # the functions in a state (changed, new, same)

Both discs come from NTSC-U's source (docs/build/asian-versions.md), so their functions are found by
laying NTSC-U's code over theirs, not by rules and hand-kept exceptions:

1. Every code section is aligned word by word with NTSC-U's section of the same program
   (align()): opcodes and registers are compared, immediates and jump targets are not, and after
   a difference the two continue at the nearest place where GRAM words agree again.
2. An NTSC-U function whose words all have their place, with the same inventory.identity() and
   size (every address masked), is the same function (`same`): it takes NTSC-U's extent. One
   whose start has a place but whose code differs is `changed`. Code no NTSC-U function covers
   is cut by tools/inventory.py's rules; a piece in the place of one missing NTSC-U function
   is that function, `changed`, any other piece is `new`.
3. The level functions are grouped into a catalogue as NTSC-U's are: the places of one NTSC-U row
   with the same code are one row.

config/<version>/map.tsv holds names, addresses, sizes and states: no retail bytes.
"""
import argparse
import bisect
import collections
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import version  # noqa: E402

GRAM = 6
# whether a version's flags alone can change what the compiler gives
CHANGES_CODE = {"jp": False, "kr": True}
# what each version's C is compiled with, after the file's own flags
FLAGS = {"jp": "-DVERSION_JP=1", "kr": "-DVERSION_KR=1 -ffast-math"}
# libraries that came compiled to every version's build: without the options of FLAGS
LIBRARIES = ("src/mp_core/libm/", "src/mp_core/libc/", "src/mp_core/libgcc/", "src/boot_elf/core/libc/",
             "src/boot_elf/core/libgcc/", "src/mp_core/dme/object.c", "src/levels/39_multiplayer_menu/dnas/",
             "src/us/levels/39_multiplayer_menu/dnas/", "src/levels/39_multiplayer_menu/gameplay/wrterror.c")
# the version whose functions a version is compared with first, where that is not NTSC-U: Korea has
# Japan's changes
BASE = {"kr": "jp"}
MAP_HEAD = """# The functions of the %s disc and their NTSC-U functions (tools/asian.py tables;
# docs/build/asian-versions.md): name, program (frontbin, boot_elf, i5bootn, mp_core or levels), size,
# NTSC-U name (- when it has none), state (same: the same code; changed: other code in its place; new).
"""


def map_path(v=None):
    return version.cfg("map.tsv", v=v)


def read_map(v=None):
    """[(name, program, size, NTSC-U name or None, state)]"""
    out = []
    for line in open(map_path(v), encoding="utf-8"):
        if line.startswith("#") or not line.strip():
            continue
        name, program, size, us, state = line.rstrip("\n").split("\t")
        out.append((name, program, int(size), None if us == "-" else us, state))
    return out


# --- the alignment --------------------------------------------------------------------------

def shape(words):
    """The words with every immediate and jump target masked (opcode and registers left)."""
    import numpy as np
    w = np.array(words, dtype=np.uint32)
    op = w >> 26
    out = w.copy()
    jump = (op == 2) | (op == 3)
    out[jump] = w[jump] & 0xFC000000
    register = (op == 0) | (op == 0x10) | (op == 0x11) | (op == 0x12) | (op == 0x1C)
    imm = ~(jump | register)
    out[imm] = w[imm] & 0xFFFF0000
    branch = ((op == 0x11) | (op == 0x12)) & (((w >> 21) & 31) == 8)
    out[branch] = w[branch] & 0xFFFF0000
    return out


def align(a, b):
    """For each word of A the index of its word in B, or -1. A and B are shape()s."""
    import numpy as np
    place = np.full(len(a), -1, dtype=np.int64)
    i = j = 0
    while i < len(a) and j < len(b):
        n = min(len(a) - i, len(b) - j)
        step, run = 4096, 0
        while run < n:
            m = min(step, n - run)
            d = np.nonzero(a[i + run:i + run + m] != b[j + run:j + run + m])[0]
            if len(d):
                run += int(d[0])
                break
            run += m
        place[i:i + run] = np.arange(j, j + run)
        i, j = i + run, j + run
        if i >= len(a) or j >= len(b):
            break
        found, window = None, 64
        while found is None:
            wa, wb = a[i:i + window].tolist(), b[j:j + window].tolist()
            first = {}
            for y in range(len(wb) - GRAM + 1):
                g = tuple(wb[y:y + GRAM])
                if any(g):
                    first.setdefault(g, []).append(y)
            for x in range(len(wa) - GRAM + 1):
                if found is not None and x >= found[0]:
                    break
                for y in first.get(tuple(wa[x:x + GRAM]), ()):
                    if found is None or x + y < found[0]:
                        found = (x + y, x, y)
                    break
            if window >= max(len(a) - i, len(b) - j):
                break
            window *= 4
        if found is None:
            break
        i, j = i + found[1], j + found[2]
    return place


# --- the tables --------------------------------------------------------------------------------

class Code:
    """One program's code sections and, for NTSC-U, its functions."""

    def __init__(self, program, v):
        import inventory as inv
        import levels
        self.program, self.v = program, v
        was, version.V = version.V, v
        try:
            if program in levels.CORE_PROGRAMS:
                path = os.path.join(ROOT, "baserom", v, program + ".elf")
                names = inv.CORE_SECTIONS[program]
            else:
                row = next(r for r in levels.read_table(version.cfg("levels", "levels.tsv", v=v))
                           if levels.target_name(r["number"]) == program)
                path = os.path.join(ROOT, "baserom", v, "levels", row["dir"] + ".elf")
                names = [".text"]
            self.sections = inv.program_sections(program, path, names)
        finally:
            version.V = was


def known_functions(v="us"):
    """{program: [(address, size, remnant, name, kind)]} of one version's tables."""
    import inventory as inv
    import level_catalogue as lc
    import levels
    out = collections.defaultdict(list)
    for program, rows in inv.read_inventory(version.cfg("inventory.tsv", v=v)).items():
        for sec, a, n, kind in rows:
            out[program].append((a, n, kind == "remnant", "func_%08X" % a, "core"))
    for name, kind, size, fp, rem, places in lc.read_catalogue(version.cfg("levels", "functions.tsv", v=v)):
        for number, a in places:
            out[levels.target_name(number)].append((a, size, rem, name, kind))
    for rows in out.values():
        rows.sort()
    return out


def gaps(starts, same, words, functions):
    """[(first word, end, first NTSC-U function, end)]: the code between two functions with NTSC-U's code."""
    out, lo, first = [], 0, 0
    for j in sorted(same) + [words]:
        k = same.get(j, functions)
        if k > first and any(lo <= x < j for x in starts):
            out.append((lo, j, first, k))
        elif k >= first and any(lo <= x < j and starts[x] is not None for x in starts):
            out.append((lo, j, first, k))
        lo, first = min([x for x in starts if x > j] + [words]), k + 1
    return out


def read_pairs(v):
    """{identity of a function here: identity of its NTSC-U function} of config/<v>/pairs.tsv, the pairs
    that the order of the code does not show."""
    import inventory as inv
    import struct
    path, out, code = version.cfg("pairs.tsv", v=v), {}, {}
    if not os.path.exists(path):
        return out

    def body(program, vv, address):
        if (program, vv) not in code:
            code[(program, vv)] = Code(program, vv).sections
        s = next(s for s in code[(program, vv)] if s.base <= address < s.base + 4 * len(s.w))
        return s.w[(address - s.base) // 4:]
    sizes = {}
    for line in open(path):
        if line.startswith("#") or not line.strip():
            continue
        program, here, size, there = line.split()[:4]
        if program not in sizes:
            sizes[program] = {r[3]: (r[0], r[1]) for r in known_functions()[program]}
        us_at, us_size = sizes[program][there]
        if us_size <= 8:
            continue                    # move_small_pairs()
        pack = lambda ws: struct.pack("<%dI" % len(ws), *ws)
        out[inv.identity(pack(body(program, v, int(here.split("_")[-1], 16))[:int(size) // 4]), 0, 0)] = \
            inv.identity(pack(body(program, "us", us_at)[:us_size // 4]), 0, 0)
    return out


def leftover_words(words):
    """How many words at the start of a function are a removed function's end (stack freed that was never
    taken), when code follows them."""
    n = 0
    while n < len(words) and (words[n] == 0 or int(words[n]) >> 15 == 0x27BD0000 >> 15):
        n += 1
    return n if 0 < n < len(words) and words[0] and words[n - 1] == 0 and any(words[n:]) else 0


def find_functions(job):
    """(program, [(section, address, size, remnant, name in the base version or None, state)]) of one program."""
    import inventory as inv
    import numpy as np
    import struct
    program, v, base, rows, pairs = job
    us, mine = Code(program, base), Code(program, v)
    out = []
    raw = lambda ws: struct.pack("<%dI" % len(ws), *ws)
    for su, sj in zip(us.sections, mine.sections):
        if su.name != sj.name:
            raise ValueError("%s: section %s against %s" % (program, su.name, sj.name))
        place = align(shape(su.w), shape(sj.w))
        back = {int(j): i for i, j in enumerate(place) if j >= 0}
        funcs = [r for r in rows if su.base <= r[0] < su.base + 4 * len(su.w)]
        same, start_of, spans = {}, {}, {}
        for k, (a, size, rem, name, kind) in enumerate(funcs):
            i, n = (a - su.base) // 4, size // 4
            j = int(place[i])
            if j < 0:
                continue
            start_of[j] = k
            if int(place[i + n - 1]) != j + n - 1:
                continue
            wa, wb = su.w[i:i + n], sj.w[j:j + n]
            if inv.identity(raw(wa), 0, 0) == inv.identity(raw(wb), 0, 0) and all(place[i:i + n] >= 0):
                same[j] = k
                spans[sj.base + 4 * j] = sj.base + 4 * (j + n)
        # the rules' starts, for the code no NTSC-U function covers
        rules = {(a - sj.base) // 4: kind for a, _, kind in sj.entries(proven=spans)}
        starts = {}
        for j, k in start_of.items():
            starts[j] = k
        for j in rules:
            if j in starts:
                continue
            i = back.get(j)
            if i is not None:
                a = su.base + 4 * i
                at = bisect.bisect_right([f[0] for f in funcs], a) - 1
                if at >= 0 and funcs[at][0] < a < funcs[at][0] + funcs[at][1]:
                    continue                # inside a function NTSC-U has whole
            starts[j] = None
        ident_us = lambda k: inv.identity(raw(us_words(k)), 0, 0)
        shape_us, shape_here = shape(su.w), shape(sj.w)
        us_words = lambda k: su.w[(funcs[k][0] - su.base) // 4:][:funcs[k][1] // 4]
        for lo, hi, first, last in gaps(starts, same, len(sj.w), len(funcs)):
            left = [k for k in range(first, last) if funcs[k][1] > 4]
            # a function with the same code, wherever the alignment put its start
            for k in left:
                n, want = funcs[k][1] // 4, ident_us(k)
                if hi - lo < n:
                    continue
                i = (funcs[k][0] - su.base) // 4
                near = np.nonzero((shape_here[lo:hi - n + 1] == shape_us[i]) & (shape_here[lo + n - 1:hi] == shape_us[i + n - 1]))[0]
                at = next((j for j in (int(x) + lo for x in near)
                           if sj.w[j] and inv.identity(raw(sj.w[j:j + n]), 0, 0) == want), None)
                if at is None or n < 6 and at not in starts:
                    continue
                for j in [j for j, x in starts.items() if x == k]:
                    starts[j] = None
                starts[at] = same[at] = k
                if at + n < hi and at + n not in starts and any(sj.w[at + n:hi]):
                    after = next(j for j in range(at + n, hi) if sj.w[j])
                    starts.setdefault(after, None)
            # the pairs of config/<version>/pairs.tsv
            inside = [j for j in sorted(starts) if lo <= j < hi and j not in same]
            for j in inside:
                end = min([x for x in starts if x > j] + [hi])
                want = pairs.get(inv.identity(raw(sj.w[j:j + inv.code_words(sj.w[j:end])]), 0, 0))
                k = next((k for k in left if want and k not in same.values() and ident_us(k) == want), None)
                if k is not None:
                    for x in [x for x, y in starts.items() if y == k]:
                        starts[x] = None
                    starts[j] = k
        # the same pairs where the order of the functions changed
        if pairs:
            at_end = dict(zip(sorted(starts), sorted(starts)[1:] + [len(sj.w)]))
            taken = set(same.values())
            wanted = set(pairs.values())
            by_want = {}
            for k, f in enumerate(funcs):
                if k not in taken and f[1] > 4 and ident_us(k) in wanted:
                    by_want[ident_us(k)] = k
            for j in [j for j in sorted(starts) if j not in same] if by_want else []:
                want = pairs.get(inv.identity(raw(sj.w[j:j + inv.code_words(sj.w[j:at_end[j]])]), 0, 0))
                if want in by_want and starts[j] != by_want[want]:
                    for x in [x for x, y in starts.items() if y == by_want[want]]:
                        starts[x] = None
                    starts[j] = by_want[want]
        order = sorted(starts)
        # a piece in the place of one missing NTSC-U function is that function
        have = {k for k in starts.values() if k is not None}
        at = 0
        while at < len(order):
            if starts[order[at]] is not None:
                at += 1
                continue
            end = at
            while end < len(order) and starts[order[end]] is None:
                end += 1
            lo = starts[order[at - 1]] if at else -1
            hi = starts[order[end]] if end < len(order) else len(funcs)
            missing = [k for k in range(lo + 1, hi) if k not in have] if lo < hi else []
            if len(missing) == end - at:
                for j, k in zip(order[at:end], missing):
                    starts[j] = k
            at = end
        for x, j in enumerate(order):
            end = order[x + 1] if x + 1 < len(order) else len(sj.w)
            k, ws = starts[j], sj.w[j:end]
            f = funcs[k] if k is not None else None
            if j in same:
                out.append((sj.name, sj.base + 4 * j, f[1], f[2], f[3], "same"))
                continue
            if all(w in (0, inv.FILL) for w in ws):
                continue
            rem = rules.get(j) == "remnant"
            size = 4 * (inv.code_words_plain(ws) if rem else inv.code_words(ws))
            row = (f[3] if f else None, "changed" if f else "new")
            lead = 0 if rem else leftover_words(ws)
            if lead:
                # the end of a removed function in front of a function that no call names
                out.append((sj.name, sj.base + 4 * j, 4 * max(i + 1 for i in range(lead) if ws[i]), True) + row)
                out.append((sj.name, sj.base + 4 * (j + lead), size - 4 * lead, False, None, "new"))
                continue
            out.append((sj.name, sj.base + 4 * j, size, rem) + row)
    return program, out


def through(program, functions, other, rows_us):
    """FUNCTIONS (find_functions) paired with the version OTHER, paired with NTSC-U through that version's map."""
    import inventory as inv
    import struct
    import levels
    where = program if program in levels.CORE_PROGRAMS else "levels"
    known = {r[0]: (r[3], r[4]) for r in read_map(other) if r[1] == where}
    code = Code(program, "us").sections
    places = collections.defaultdict(list)
    for a, size, _, name, _ in rows_us:
        places[name].append((a, size))
    here = {s.name: s for s in Code(program, version.V).sections}

    def body(sections, a, size):
        s = next(s for s in sections if s.base <= a < s.base + 4 * len(s.w))
        words = s.w[(a - s.base) // 4:][:size // 4]
        return inv.identity(struct.pack("<%dI" % len(words), *words), 0, 0)
    out = []
    for sec, a, size, rem, name, state in functions:
        us, theirs = known.get(name, (None, "new"))
        if us is None:
            us, state = None, "new"
        elif state == "same":
            state = theirs
        elif any(n == size and body([here[sec]], a, size) == body(code, x, n) for x, n in places[us]):
            state = "same"
        out.append((sec, a, size, rem, us, state))
    return out


def straight(program, functions, rows_us):
    """FUNCTIONS (through) with the pairs that the version between lacks: a function that Japan left out and
    Korea has again is the NTSC-U function with the same code that no other function here has, in their order."""
    import inventory as inv
    import struct

    def bodies(sections, places):
        out = collections.defaultdict(list)
        for key, a, size in places:
            s = next(s for s in sections if s.base <= a < s.base + 4 * len(s.w))
            words = s.w[(a - s.base) // 4:][:size // 4]
            out[inv.identity(struct.pack("<%dI" % len(words), *words), 0, 0)].append(key)
        return out
    have = {f[4] for f in functions}
    there = bodies(Code(program, "us").sections, [(r[3], r[0], r[1]) for r in rows_us if r[3] not in have and r[1] >= 24])
    out = list(functions)
    here = bodies(Code(program, version.V).sections,
                  [(x, f[1], f[2]) for x, f in enumerate(out) if f[4] is None and not f[3] and f[2] >= 24])
    for key, places in here.items():
        for x, name in zip(places, there.get(key, ())):
            out[x] = out[x][:4] + (name, "same")
    return out


def skip_leftovers(functions, sizes):
    """FUNCTIONS (find_functions) without the pairs of linker leftovers: one or two words of a removed
    function in front of a function took its pair. The function after them gets it when it has none.
    SIZES: {name: size} of the version they are paired with."""
    out = list(functions)
    for x, (sec, a, size, rem, name, state) in enumerate(out):
        if state != "changed" or size > 8 or sizes.get(name, 0) < 24:
            continue
        out[x] = (sec, a, size, rem, None, "new")
        after = out[x + 1] if x + 1 < len(out) else None
        if after and after[4] is None and sizes[name] < 2 * after[2] and after[2] < 2 * sizes[name]:
            out[x + 1] = after[:4] + (name, "changed")
    return out


def move_small_pairs(found, v):
    """The rows of config/<v>/pairs.tsv for functions of two words on either side: too small for read_pairs()
    to tell them from others, so the NTSC-U function, which its place gave to a neighbour, moves to the
    function of the row, and in every other program by the same distance (a row of two words) or to the
    function with the same code (FOUND is changed)."""
    path = version.cfg("pairs.tsv", v=v)
    if not os.path.exists(path):
        return
    code = {}

    def body(program, functions, y):
        if program not in code:
            code[program] = Code(program, v).sections
        a, size = functions[y][1:3]
        s = next(s for s in code[program] if s.base <= a < s.base + 4 * len(s.w))
        return tuple(int(w) for w in s.w[(a - s.base) // 4:(a - s.base + size) // 4])
    for line in open(path):
        if line.startswith("#") or not line.strip():
            continue
        program, here, size, there = line.split()[:4]
        at = {f[1]: x for x, f in enumerate(found[program])}
        target = at[int(here.split("_")[-1], 16)]
        if found[program][target][4] is not None:
            continue
        old = next((f[1] for f in found[program] if f[4] == there), None)
        small = int(size) <= 8
        if small and old is None:
            continue
        step, same = int(here.split("_")[-1], 16) - old if small else 0, None if small else body(program, found[program], target)
        for name, functions in found.items():
            x = next((x for x, f in enumerate(functions) if f[4] == there), None)
            if small and x is None:
                continue
            if small:
                y = {f[1]: i for i, f in enumerate(functions)}.get(functions[x][1] + step)
            else:
                y = next((i for i, f in enumerate(functions)
                          if f[2] == int(size) and f[4] is None and body(name, functions, i) == same), None)
            if y is not None and functions[y][4] is None:
                functions[y] = functions[y][:4] + ((functions[x][4:]) if small else (there, "changed"))
                if x is not None:
                    functions[x] = functions[x][:4] + (None, "new")


def settle_twins(job):
    """(program, functions, moves): among the functions of one program with the same code but for their call
    targets, each one here is the NTSC-U function that the same calls reach: another order of a program's
    files (level 27 of the Korean disc) does not show in the code itself. The calls of the functions that
    are the same vote; a function no call names keeps its order among the ones left."""
    import inventory as inv
    import struct
    program, v, functions, rows = job
    us, mine = Code(program, "us").sections, Code(program, v).sections

    def words(sections, a, size):
        s = next(s for s in sections if s.base <= a < s.base + 4 * len(s.w))
        return s.w[(a - s.base) // 4:(a - s.base + size) // 4]
    there = {r[3]: (r[0], r[1]) for r in rows}
    name_at = {r[0]: r[3] for r in rows}
    ident = lambda ws: inv.identity(struct.pack("<%dI" % len(ws), *ws), 0, 0)
    code_us = {n: words(us, a, size) for n, (a, size) in there.items()}
    code_here = {f[1]: words(mine, f[1], f[2]) for f in functions}
    twins = collections.defaultdict(lambda: ([], []))
    for n, ws in code_us.items():
        twins[ident(ws)][0].append(n)
    for f in functions:
        twins[ident(code_here[f[1]])][1].append(f[1])
    group = {n: k for k, (names, _) in twins.items() if len(names) > 1 for n in names}
    where = {f[1]: x for x, f in enumerate(functions)}
    moves = 0
    for _ in range(8):
        votes = collections.defaultdict(collections.Counter)
        for f in functions:
            if f[4] not in code_us or f[5] != "same" or len(code_us[f[4]]) != len(code_here[f[1]]):
                continue
            for a, b in zip(code_us[f[4]], code_here[f[1]]):
                a, b = int(a), int(b)
                if a >> 26 == 3 and b >> 26 == 3:
                    name, at = name_at.get((a & 0x3FFFFFF) << 2), (b & 0x3FFFFFF) << 2
                    if name in group and at in where:
                        votes[name][at] += 1
        changed = 0
        name_here = {f[1]: f[4] for f in functions}
        for names, places in twins.values():        # and so do the functions they call themselves
            for n in names if 1 < len(names) < 100 else ():
                for a in places:
                    calls = [(name_at.get((int(x) & 0x3FFFFFF) << 2), name_here.get((int(y) & 0x3FFFFFF) << 2))
                             for x, y in zip(code_us[n], code_here[a]) if int(x) >> 26 == 3]
                    if calls and all(x and x == y for x, y in calls):
                        votes[n][a] += 1
        for key in {group[n] for n in votes}:
            names, places = twins[key]
            now = {functions[where[a]][4]: a for a in places if functions[where[a]][4] in names}
            want = {}
            for n, a, _ in sorted(((n, a, c) for n in names for a, c in votes[n].items() if a in places),
                                  key=lambda r: (-r[2], now.get(r[0]) != r[1], r[1])):
                if n not in want and a not in want.values():
                    want[n] = a
            if all(now.get(n) == a for n, a in want.items()):
                continue
            for n in names:         # the others stay, or take the places that are left in their order
                if n not in want and now.get(n) not in (None, *want.values()):
                    want[n] = now[n]
            free = [a for a in places if a not in want.values()]
            want.update(zip([n for n in names if n not in want], free))
            for a in places:
                if functions[where[a]][4] in names:
                    functions[where[a]] = functions[where[a]][:4] + (None, "new")
            for n, a in want.items():
                for x, f in enumerate(functions):
                    if f[4] == n:
                        functions[x] = f[:4] + (None, "new")
                functions[where[a]] = functions[where[a]][:4] + (n, "same")
                changed += now.get(n) != a
        moves += changed
        if not changed:
            break
    return program, functions, moves


def name_copies(found, v):
    """Give a level's function without a pair the pair that the same code has in another level (FOUND is changed)."""
    import inventory as inv
    import levels
    import struct
    names, body, count = {}, {}, collections.Counter()
    for program, functions in found.items():
        if program in levels.CORE_PROGRAMS:
            continue
        text = Code(program, v).sections[0]
        for f in functions:
            _, a, size, rem, us, state = f
            if size < 24 or rem:
                continue
            i = (a - text.base) // 4
            body[(program, a)] = key = inv.identity(struct.pack("<%dI" % (size // 4), *text.w[i:i + size // 4]), 0, 0)
            count[key] += 1
            if us:
                names.setdefault(key, (us, state))
    for program, functions in found.items():
        have = {f[4]: x for x, f in enumerate(functions)}
        for x, f in enumerate(functions):
            key = body.get((program, f[1]))
            other = names.get(key)
            if other is None or f[4] is not None:
                continue
            if other[0] in have:        # by its place only, when the other levels have this code for it
                y = have[other[0]]
                if functions[y][5] == "same" or count[body.get((program, functions[y][1]))] >= count[key]:
                    continue
                functions[y] = functions[y][:4] + (None, "new")
            functions[x] = f[:4] + other


def join_copies(found, v):
    """Give levels with the same code the same pair (FOUND is changed): the Korean disc has the hero code of the
    other levels in level 27, where NTSC-U has its own. The pair that is the same code, or that most levels
    have, wins, unless another function of the level has it. The multiplayer levels are apart, because their copies
    call another core. Returns how many functions changed their pair."""
    import inventory as inv
    import levels
    import struct
    copies = collections.defaultdict(list)
    for program, functions in found.items():
        if program in levels.CORE_PROGRAMS:
            continue
        text = Code(program, v).sections[0]
        for x, (_, a, size, rem, us, state) in enumerate(functions):
            if us and size >= 24 and not rem:
                i = (a - text.base) // 4
                body = struct.pack("<%dI" % (size // 4), *text.w[i:i + size // 4])
                multiplayer = int(program[-2:]) in levels.MULTIPLAYER     # its copies call another core
                copies[multiplayer, inv.identity(body, 0, 0)].append((program, x))
    changed = 0
    for places in copies.values():
        pairs = collections.Counter(found[p][x][4:] for p, x in places)
        best = max(pairs, key=lambda k: (k[1] == "same", pairs[k]))
        for p, x in places:
            f = found[p][x]
            if f[5] == "changed" and f[4] != best[0] and all(other[4] != best[0] for other in found[p]):
                found[p][x] = f[:4] + best
                changed += 1
    return changed


def tables():
    import inventory as inv
    import level_catalogue as lc
    import levels
    from concurrent.futures import ProcessPoolExecutor
    v = version.V
    rows = known_functions()
    base = BASE.get(v, "us")
    rows_base = rows if base == "us" else known_functions(base)
    programs = list(levels.CORE_PROGRAMS) + [levels.target_name(r["number"]) for r in levels.read_table()]
    with ProcessPoolExecutor(os.cpu_count()) as pool:
        pairs = read_pairs(v)
        found = dict(pool.map(find_functions, [(p, v, base, rows_base[p], pairs) for p in programs]))
    found = {p: skip_leftovers(f, {r[3]: r[1] for r in rows_base[p]}) for p, f in found.items()}
    if base != "us":
        found = {p: straight(p, through(p, f, base, rows[p]), rows[p]) for p, f in found.items()}
    with ProcessPoolExecutor(os.cpu_count()) as pool:
        for p, functions, moves in pool.map(settle_twins, [(p, v, found[p], rows[p]) for p in programs]):
            found[p] = functions
            if moves:
                print("%s: %d functions with the same code changed places" % (p, moves))
    move_small_pairs(found, v)
    name_copies(found, v)
    print("%d functions took the pair that the same code has in other levels" % join_copies(found, v))
    out, twin = [], {}
    with open(version.cfg("inventory.tsv"), "w", newline="\n") as f:
        f.write(inv.HEAD % (" on the %s disc" % version.LABELS[version.V]))
        for program in inv.inventory_programs():
            for sec, a, size, rem, us, state in found[program]:
                f.write("%s\t%s\t%08X\t%d\t%s\n" % (program, sec, a, size, "remnant" if rem else "function"))
                out.append(("func_%08X" % a, program, size, us, state))
                if us and state == "same":
                    twin[(program, us)] = "func_%08X" % a
    kinds = {r[0]: r[1] for r in lc.read_catalogue(version.cfg("levels", "functions.tsv", v="us"))}
    groups, copies = {}, collections.Counter()
    for row in levels.read_table():
        t = levels.target_name(row["number"])
        text = Code(t, v).sections[0]
        copies.clear()
        for sec, a, size, rem, us, state in found[t]:
            i = (a - text.base) // 4
            import struct
            body = struct.pack("<%dI" % (size // 4), *text.w[i:i + size // 4])
            k = (us, state, inv.fingerprint(body, 0, 0), size, rem)
            copies[k] += 1
            groups.setdefault(k + (copies[k],), []).append((row["number"], a))
    cat, used = [], set()
    for (us, state, fp, size, rem, _), places in groups.items():
        kind = kinds.get(us) if state == "same" else None
        name = twin.get((kind, us)) if kind in ("frontbin", "boot_elf") else None
        if name is None or name in used:
            name = "func_L%02d_%08X" % places[0]
            kind = "level" if len(places) == 1 else "shared"
        used.add(name)
        cat.append((name, kind, size, fp, rem, places))
        out.append((name, "levels", size, us, state))
    cat.sort(key=lambda r: r[5][0])
    os.makedirs(os.path.dirname(levels.CATALOGUE), exist_ok=True)
    with open(levels.CATALOGUE, "w", newline="\n") as f:
        f.write("# name\tkind\tsize\tfingerprint\tremnant\tlevels\tplaces (level:address) -- tools/asian.py\n")
        for name, kind, size, fp, rem, places in cat:
            f.write("%s\t%s\t%d\t%s\t%d\t%d\t%s\n" % (name, kind, size, fp, rem, len(places),
                                                    ",".join("%02d:%08X" % p for p in places)))
    with open(map_path(), "w", newline="\n") as f:
        f.write(MAP_HEAD % version.LABELS[version.V])
        for name, program, size, us, state in out:
            f.write("%s\t%s\t%d\t%s\t%s\n" % (name, program, size, us or "-", state))
    count = collections.Counter((r[1], r[4]) for r in out)
    for (program, state), n in sorted(count.items()):
        print("%s %s: %d functions, %d bytes" % (program, state, n, sum(r[2] for r in out if (r[1], r[4]) == (program, state))))


# --- the C (tools/asm_build.py --c) ----------------------------------------------------------

def index_path():
    return version.build("cobj", "index.tsv")


def read_index():
    """{(program, function): (source name, native, object)}: the C object that gives each function here."""
    out = {}
    if os.path.exists(index_path()):
        for line in open(index_path()):
            program, here, name, native, obj = line.rstrip("\n").split("\t")
            out[(program, here)] = (name, native == "1", obj)
    return out


def fits(obj, name, at, code, gp):
    """None when the object gives the bytes at AT (code: [(base, bytes)]), else where it does not."""
    import level_symbols as ls
    o = ls.read_object(obj)
    skip = o["defined"].get(name, 0)
    base, data = next(((b, d) for b, d in code if b <= at < b + len(d)), (None, None))
    if base is None:
        return 0
    at -= skip
    try:
        ls.derive(o["text"], data[at - base:at - base + len(o["text"])], o["relocs"], at, gp)
    except ls.Differ as e:
        # an alignment word after the function may be the next function's here
        if skip == 0 and len(o["text"]) - e.offset == 4 and o["text"][-4:] == bytes(4):
            return None
        return e.offset
    return None


VERSION_HEADER = os.path.join("include", "version.h")
DNAS_HEADER = os.path.join("include", "dnas.h")


def version_words():
    """The names include/version.h gives a value for these versions."""
    text = open(os.path.join(ROOT, VERSION_HEADER), encoding="utf-8").read()
    return re.compile(r"\b(?:VERSION_JP|VERSION_KR|%s)\b" % "|".join(
        set(re.findall(r"^#define (\w+)", text, re.M)) - {"VERSION_H"}))


def names_version(path, seen, words):
    """True when the C at PATH, or a header it includes, has a part for these versions."""
    if path in seen:
        return seen[path]
    seen[path] = False
    try:
        text = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read()
    except OSError:
        return False
    seen[path] = path != VERSION_HEADER and bool(words.search(text)) or any(
        names_version(os.path.normpath(os.path.join(folder, name)), seen, words)
        for name in re.findall(r'#\s*include\s*"([^"]+)"', text) for folder in (os.path.dirname(path), "include", "."))
    return seen[path]


def native_text(rel, name):
    """The part of an src/us/ file from the marker of NAME to the next function's."""
    with open(os.path.join(ROOT, rel), encoding="utf-8") as f:
        text = f.read()
    at = text.find("localdecomp:start %s " % name)
    return text[at:text.find("localdecomp:start ", at + 1) % (len(text) + 1)] if at >= 0 else text


def closure(path, seen):
    """The files the C at PATH includes from the repository, with itself (SEEN: a memo)."""
    if path in seen:
        return seen[path]
    seen[path] = out = {path}
    try:
        text = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read()
    except OSError:
        seen[path] = set()
        return seen[path]
    for name in re.findall(r'#\s*include\s*"([^"]+)"', text):
        for folder in (os.path.dirname(path), "include", "."):
            out |= closure(os.path.normpath(os.path.join(folder, name)), seen)
    return out


def flags(rel):
    """The options that the C at REL is compiled with here, after its own."""
    return FLAGS[version.V].split()[0] if rel.startswith(LIBRARIES) else FLAGS[version.V]


def source_key(rel, seen):
    """A hash of the C at REL, of what it includes and of the flags: a stored result holds while it does."""
    import hashlib
    h = hashlib.sha1(flags(rel).encode())
    paths = sorted(closure(rel, seen))
    if DNAS_HEADER in paths:            # its blocks hold words of this disc
        paths.append(os.path.relpath(dnas_table(), ROOT))
    for path in paths:
        with open(os.path.join(ROOT, path), "rb") as f:
            h.update(path.encode() + b"\0" + f.read())
    return h.hexdigest()


def dnas_table():
    """The path of this version's table of the DNAS blocks' random words, written from the disc when it is missing."""
    import dnas
    path = dnas.table_path(version.V)
    if not os.path.exists(path):
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "dnas_blocks.py"), "--version", version.V, "--write"],
                       check=True)
    return path


def dnas_rows():
    """{function: [dnas.Row]} of this version's words of the protected DNAS blocks (tools/dnas.py)."""
    import dnas
    out = collections.defaultdict(list)
    for key, row in sorted(dnas.read_table(path=dnas_table()).items()):
        out[key[0]].append(row)
    return out


def own_functions(v):
    """[(file, C name, program, function here)] of config/asia/functions.tsv: the functions that NTSC-U does
    not have, whose C is in src/asia/."""
    column, out = {"jp": 3, "kr": 4}[v], []
    for line in open(os.path.join(ROOT, "config", "asia", "functions.tsv")):
        if line.strip() and not line.startswith("#"):
            row = line.rstrip("\n").split("\t")
            if row[column] != "-":
                out.append((row[0], row[1], row[2], row[column]))
    return out


def own_objects(only=()):
    """({(program, function): (C name, True, object)}, [(row, where it differs)]) of src/asia/."""
    import argparse as ap
    import c_function_slice
    import check
    import gp
    import inventory as inv
    import level_catalogue as lc
    import levels
    import shutil
    from concurrent.futures import ThreadPoolExecutor
    from elftools.elf.elffile import ELFFile
    env = os.environ.get
    args = ap.Namespace(no_context=True, toolchain=env("UYA_TOOLCHAIN"), runner=env("UYA_RUNNER"), ee29=env("UYA_EE29"),
                        ee296=env("UYA_EE296"), eeas=env("UYA_EEAS"), early_extern_sizes={})
    flags = {}
    for line in open(os.path.join(ROOT, "config", "asia", "text_parts.txt")):
        if line.strip() and not line.startswith("#"):
            rel, words = line.rstrip("\n").split("\t")
            flags[rel] = words.split() + FLAGS[version.V].split()
    rows = [r for r in own_functions(version.V) if not only or r[1] in only or r[3] in only or r[0] in only]
    files = [r[0] for r in own_functions(version.V)]
    first = {r[0]: r[5][0] for r in lc.read_catalogue()}
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        sources = sorted({r[0] for r in rows})
        built = dict(zip(sources, pool.map(lambda rel: check.compile_c(os.path.join(ROOT, rel), flags[rel], args), sources)))
    index, left, code = {}, [], {}
    for rel, name, program, here in rows:
        if built[rel] is None:
            left.append(((rel, name, program, here), "does not compile"))
            continue
        if program == "levels" and here not in first:
            left.append(((rel, name, program, here), "not in the map"))
            continue
        number, at = first[here] if program == "levels" else (None, int(here[5:], 16))
        target = program if number is None else levels.target_name(number)
        if target not in code:
            code[target] = [(x.base, inv.struct.pack("<%dI" % len(x.w), *x.w)) for x in Code(target, version.V).sections]
        obj = os.path.join(ROOT, version.build("cobj", "asia", program, name + ".o"))
        os.makedirs(os.path.dirname(obj), exist_ok=True)
        with open(built[rel], "rb") as f:
            symbol = ELFFile(f).get_section_by_name(".symtab").get_symbol_by_name(name)[0]
        if files.count(rel) > 1:
            c_function_slice.slice_text_function(built[rel], obj, name, symbol["st_size"], calls_out=True, function_addends=True)
        else:
            shutil.copy(built[rel], obj)        # it may have constants
        where = fits(obj, name, at, code[target], gp.gp_of(target, version.V))
        if where is None:
            index[(program, here)] = (name, True, os.path.relpath(obj, ROOT))
        else:
            left.append(((rel, name, program, here), "+0x%X" % where))
    return index, left


DIV_S = {3, 4}                  # the function codes of div.s and sqrt.s
MTC1 = 0x11 << 5 | 4            # opcode and rs of mtc1


def division_nops(words, after_move=False):
    """How many nops stand in front of each div.s and sqrt.s of a function (tools/asm_filter.py).
    With `after_move`, without the one that the @ps2as assembler puts after an mtc1 by itself."""
    out = []
    for i, w in enumerate(words):
        if w >> 26 == 0x11 and w >> 21 & 31 == 16 and w & 0x3F in DIV_S:
            j = i - 1
            while j >= 0 and words[j] == 0:
                j -= 1
            n = i - 1 - j
            if n and j >= 0 and is_branch(words[j]):
                n -= 1              # the first one is in the branch's delay slot
            if n and after_move and words[j] >> 21 == MTC1:
                n -= 1
            out.append(n)
    return out


def is_branch(w):
    op, function, rt = w >> 26, w & 0x3F, w >> 16 & 31
    return (op in (2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or op == 0 and function in (8, 9)
            or op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19) or op == 0x11 and w >> 21 & 31 == 8)


def result_line(function, result):
    """One line of results.tsv."""
    return "\t".join(function + result[:2] + (result[2].replace("\t", " ").replace("\n", " "),)) + "\n"


def objects(jobs, only=(), reuse=True):
    """build/<version>/cobj/: for each function here, NTSC-U's object when it gives this disc's bytes,
    else the same source compiled for this version (FLAGS), when that gives them. A result is
    kept in results.tsv and taken again while the function's source and headers are the same
    (REUSE; a core function's context, the files before it, is not looked at)."""
    import c_function_slice
    import c_objects
    import check_batch
    import dnas
    import gp
    import inventory as inv
    import level_catalogue as lc
    import level_symbols as ls
    import level_tree
    import levels
    import memo
    import shutil
    import struct
    import symbols
    import tempfile
    import threading
    import version_map as vm
    from concurrent.futures import ThreadPoolExecutor
    memo.enable()               # the source tree does not change while this runs
    built, source = c_objects.read_index(), {}
    us_name = {(lv, a): r[0] for r in lc.read_catalogue(vm.cat_path("us")) for lv, a in r[5]}
    for program, name, places, rel, native in c_objects.placements():
        for t, a in places[:1]:
            us = us_name[(int(t[6:]), a)] if program == "levels" else "func_%08X" % a
            source[(program, us)] = (name, rel, native, t)
    first = {r[0]: r[5][0] for r in lc.read_catalogue()}
    code, todo, index, have, seen, left = {}, [], {}, read_index(), {}, []
    words, asked, files, protected = version_words(), set(), {}, dnas_rows()
    for here, program, size, us, state in read_map():
        item = source.get((program, us))
        if item is None or (only and here not in only and us not in only and item[0] not in only):
            continue
        asked.add((program, here))
        name, rel, native, t = item
        target, at = program, None
        if program == "levels":
            number, at = first[here]
            target = levels.target_name(number)
        else:
            at = int(here[5:], 16)
        if target not in code:
            code[target] = [(s.base, inv.struct.pack("<%dI" % len(s.w), *s.w)) for s in Code(target, version.V).sections]
        emitted = name if native else symbols.source(program, name)
        row = (program, here, name, native, rel, emitted, at, code[target], gp.gp_of(target, version.V), size, t)
        obj = built.get((program, name))
        where = fits(os.path.join(ROOT, obj), emitted, at, row[7], row[8]) if obj else 0
        if where is None and not (names_version(rel, seen, words) and words.search(
                native_text(rel, name) if native else vm.chunk_text(program, rel, name, block_only=True))):
            index[(program, here)] = (name, native, obj)
        elif not CHANGES_CODE[version.V] and not names_version(rel, seen, words) and DNAS_HEADER not in closure(rel, files):
            left.append((row, "+0x%X" % where))         # it would compile to NTSC-U's object
        else:
            todo.append(row)
    results, keys = version.build("cobj", "results.tsv"), {}
    stored = {}
    if reuse and os.path.exists(results):
        for line in open(results):
            program, here, key, obj, why = line.rstrip("\n").split("\t")
            stored[(program, here)] = (key, obj, why)
    again = []
    for row in todo:
        k = (row[0], row[1])
        keys[k] = source_key(row[4], files)
        old = stored.get(k)
        if old and old[0] == keys[k] and (old[1] == "-" or os.path.exists(os.path.join(ROOT, old[1]))):
            if old[1] == "-":
                left.append((row, old[2]))
            else:
                index[k] = (row[2], row[3], old[1])
        else:
            again.append(row)
    print("%d functions take NTSC-U's object; %d to compile, %d of them compiled before" % (
        len(index) - sum(1 for r in todo if (r[0], r[1]) in index), len(todo), len(todo) - len(again)), flush=True)
    todo = again
    tmp = tempfile.mkdtemp(prefix="asian_")
    local, workers, lock = threading.local(), [], threading.Lock()
    env = lambda k: os.environ.get(k)
    tools = ["--toolchain", env("UYA_TOOLCHAIN")]
    for option, key in (("--runner", "UYA_RUNNER"), ("--ee29", "UYA_EE29"), ("--ee296", "UYA_EE296"), ("--eeas", "UYA_EEAS")):
        tools += [option, env(key)] if env(key) else []

    # the padding of the divisions on this disc, for the functions that do not match without it
    divisions, padding, own_padding = {}, os.path.join(tmp, "divs_nops.txt"), os.path.join(tmp, "divs_nops_own.txt")
    ps2as_padding = os.path.join(tmp, "divs_nops_ps2as.txt")
    with open(padding, "w") as f, open(own_padding, "w") as g, open(ps2as_padding, "w") as h:
        for row in todo:
            base, data = next((b, d) for b, d in row[7] if b <= row[6] < b + len(d))
            i = row[6] - base
            words = struct.unpack("<%dI" % (row[9] // 4), data[i:i + row[9] // 4 * 4])
            nops = division_nops(words)
            if nops:
                divisions[(row[0], row[1])] = nops
                f.write("%s %s\n" % (row[5], " ".join("%dw" % n for n in nops)))
                g.write("%s %s\n" % (row[5], " ".join("%d" % n for n in nops)))    # the div.s stay instructions
                h.write("%s %s\n" % (row[5], " ".join("%d" % n for n in division_nops(words, after_move=True))))

    def one(row):
        done = compiled(row, "worker", {})
        if done[1] is None and (row[0], row[1]) in divisions:
            padded = compiled(row, "padding_worker", {"UYA_DIVS_NOPS": padding})
            if padded[1] is None:
                padded = compiled(row, "own_padding_worker", {"UYA_DIVS_NOPS": own_padding})
            done = padded if padded[1] else done
        if done[1] is None and version.V == "kr":
            # Korea's build used the @ps2as assembler for files that the others gave to gcc's
            for kind, table in (("worker", None), ("padding_worker", padding), ("ps2as_padding_worker", ps2as_padding))[
                    :3 if (row[0], row[1]) in divisions else 1]:
                other = compiled(row, kind, {"UYA_DIVS_NOPS": table} if table else {}, ["--as", "ps2as"])
                if other[1]:
                    return other
        return done

    def compiled(row, kind, settings, more=()):
        program, here, name, native, rel, emitted, at, sections, gpv, size, t = row
        if not hasattr(local, kind):
            with lock:
                setattr(local, kind, check_batch.Worker(env=dict(os.environ, UYA_VERSION="us", **settings)))
                workers.append(getattr(local, kind))
        worker = getattr(local, kind)
        obj = os.path.join(ROOT, version.build("cobj", program, name + ("" if program != "levels" else "_at_" + here) + ".o"))
        os.makedirs(os.path.dirname(obj), exist_ok=True)
        best = None
        variants = [(os.path.join(ROOT, rel), ["--native"], False)] if native else []
        if not native:
            for only_block in (False, True):
                path = os.path.join(tmp, "%s_%s_%d.c" % (here, name, only_block))
                with open(path, "w") as f:
                    f.write(vm.chunk_text(program, rel, name, block_only=only_block))
                variants.append((path, [], False))
            if program != "levels":
                variants.append((os.path.join(ROOT, rel), [], True))
            elif level_tree.whole_c_owner(name, rel) or level_tree.sony_context_owner(rel):
                variants.append((os.path.join(ROOT, rel), ["--whole-level"], False))
        seen = set()
        for path, extra, whole in variants:
            if os.path.exists(obj):
                os.remove(obj)
            args = ["--version", "us", path, name, "--quiet", "--keep-object", obj] + tools + extra
            args += ["--target", program] if program != "levels" else ["--target", t] if native else []
            if "--whole-level" not in extra:
                args.append("--flags=" + flags(rel))
                args += more
            elif more:
                continue
            try:
                _, out, _ = worker.run(args, timeout=600)
            except Exception as e:
                best = best or str(e)[-100:]
                continue
            if not os.path.exists(obj):
                best = best or (out.strip().splitlines() or ["no object"])[-1][-120:]
                continue
            if whole:
                from elftools.elf.elffile import ELFFile
                with open(obj, "rb") as f:
                    symbol = (ELFFile(f).get_section_by_name(".symtab").get_symbol_by_name(emitted) or [None])[0]
                try:
                    c_function_slice.slice_text_function(obj, obj, emitted, symbol["st_size"], calls_out=True, function_addends=True)
                except (ValueError, TypeError) as e:
                    continue
            try:
                ls.read_object(obj)
            except StopIteration:       # no .text: the assembler stopped in the middle
                best = best or "no .text"
                continue
            if best is None:
                shutil.copy(obj, obj[:-2] + ".left.o")
            if here in protected:
                dnas.change_object(obj, emitted, protected[here])
            where = fits(obj, emitted, at, sections, gpv)
            if where is None:
                return row, obj, None
            best = "+0x%X" % where if best is None or not str(best).startswith("+") else best
        return row, None, best
    try:
        os.makedirs(os.path.dirname(results), exist_ok=True)
        with ThreadPoolExecutor(jobs) as pool, open(results, "a") as kept_now:
            for row, obj, why in pool.map(one, todo):
                if obj:
                    index[(row[0], row[1])] = (row[2], row[3], os.path.relpath(obj, ROOT))
                else:
                    left.append((row, why))
                stored[(row[0], row[1])] = (keys[(row[0], row[1])], os.path.relpath(obj, ROOT) if obj else "-", str(why))
                kept_now.write(result_line((row[0], row[1]), stored[(row[0], row[1])]))     # for a run that is stopped
                kept_now.flush()
    finally:
        for w in workers:
            w.close()
    os.makedirs(os.path.dirname(results), exist_ok=True)
    with open(results, "w") as f:
        for (program, here), (key, obj, why) in sorted(stored.items()):
            f.write(result_line((program, here), (key, obj, why)))
    own, own_left = own_objects(only)
    index.update(own)
    for (rel, name, program, here), why in own_left:
        print("%s %s (%s): %s" % (program, here, name, why))
    if only:
        have.update(index)
        index = have
    os.makedirs(os.path.dirname(index_path()), exist_ok=True)
    with open(index_path(), "w") as f:
        for (program, here), (name, native, obj) in sorted(index.items()):
            f.write("%s\t%s\t%s\t%d\t%s\n" % (program, here, name, native, obj))
    path = version.build("cobj", "left.tsv")
    kept = []
    if only and os.path.exists(path):
        kept = [line for line in open(path) if tuple(line.split("\t")[:2]) not in asked]
    with open(path, "w") as f:
        f.writelines(kept)
        for row, why in left:
            f.write("%s\t%s\t%s\t%s\t%d\t%s\n" % (row[0], row[1], row[2], row[4], row[9], why))
    print("%d compiled for this version, %d left (build/%s/cobj/left.tsv)" % (
        sum("/%s/cobj/" % version.V in x[2] for x in index.values()), len(left), version.V))


def whole_files(jobs):
    """Compiles for this version each shared source file that NTSC-U's build links whole
    (c_objects.file_pieces(): build/us/cobj/files.tsv), as tools/build.py does for PAL and with this
    version's options (FLAGS): build/<version>/whole/<program>/. Objects.files() takes these."""
    import wrappers
    import c_objects
    import symbols
    import targets
    pal_name = {}
    with open(version.cfg("map.tsv", v="us")) as f:
        for line in f:
            row = line.rstrip("\n").split("\t")
            if not line.startswith("#") and row[0] != "-":
                pal_name[(row[1], row[2])] = row[0]
    wanted = {}
    for program, rel, start, _, _, _ in c_objects.read_files():
        if not rel.startswith(("src/us/",) + LIBRARIES):    # a library's file is NTSC-U's object
            wanted.setdefault(program, []).append((rel, start))
    env = os.environ.get
    runner, tc = env("UYA_RUNNER", "wibo"), os.path.abspath(env("UYA_TOOLCHAIN"))
    tools = wrappers.make_wrappers(tc, runner)
    for program, files in sorted(wanted.items()):
        t = targets.EXECUTABLES[program]
        folder = os.path.join(ROOT, version.build("whole", program))
        os.makedirs(folder, exist_ok=True)
        # the nops before each division are this version's
        sections = Code(program, version.V).sections
        with open(os.path.join(folder, "divs_nops.txt"), "w") as f:
            for name, prog, size, us, _ in read_map():
                pal = pal_name.get((program, us))
                if prog != program or not pal:
                    continue
                at = int(name[5:], 16)
                section = next((s for s in sections if s.base <= at < s.base + 4 * len(s.w)), None)
                i = (at - section.base) // 4 if section else 0
                nops = division_nops([int(w) for w in section.w[i:i + size // 4]]) if section else []
                if nops:
                    f.write("%s %s\n" % (symbols.source(program, pal), " ".join("%dw" % n for n in nops)))
        for unit in t.units:
            mine = [(rel, start) for rel, start in files if unit.contains(start)]
            if not mine:
                continue
            listed = os.path.join(folder, unit.name + ".txt")
            with open(listed, "w") as f:
                f.writelines("%s 0x%08X\n" % row for row in mine)
            cmd = [sys.executable, os.path.join(ROOT, "tools", "build_text.py"), "--target", program, "--unit", unit.name,
                   "--files", listed, "--workdir", os.path.relpath(os.path.join(folder, unit.name), ROOT),
                   "--cc", tools["cc"], "--ld", tools["ld"], "--runner", runner, "--toolchain", tc,
                   "--cflags", wrappers.text_flags(tc) + " " + FLAGS[version.V],
                   "-j", str(jobs), "-o", os.path.relpath(os.path.join(folder, unit.name + ".o"), ROOT)]
            for option, key in (("--ee29", "UYA_EE29"), ("--ee296", "UYA_EE296"), ("--eeas", "UYA_EEAS")):
                if env(key):
                    cmd += [option, env(key)]
            log = os.path.join(folder, unit.name + ".log")
            with open(log, "w") as f:
                subprocess.run(cmd, cwd=ROOT, stdout=f, stderr=f, env=dict(
                    os.environ, UYA_VERSION="pal", UYA_DIVS_NOPS=os.path.join(folder, "divs_nops.txt")))
            done = sum(os.path.exists(whole_object(program, unit, rel)) for rel, _ in mine)
            print("%s %s: %d of %d whole files compiled" % (program, unit.name, done, len(mine)), flush=True)


def whole_object(program, unit, rel):
    import srcfiles as sf
    return os.path.join(ROOT, version.build("whole", program, unit.name, sf.object_stem(rel) + ".o"))


class Objects:
    """The C of one Japanese or Korean program: the objects of NTSC-U's build (tools/c_objects.py;
    asm_build.UsObjects) whose functions are the same here, at their places here. The linker's
    values are read from this disc's bytes; a function's name must have the address the map
    gives the NTSC-U function it stands for."""

    def __init__(self, target, us):
        import levels
        self.target = target
        self.us = us
        self.level, self.program = self.us.level, self.us.program
        self.place = self.places(target)
        self.core = self.place if self.level is None else self.places(
            "mp_core" if self.level in levels.MULTIPLAYER else "boot_elf")

    @staticmethod
    def places(target):
        """{NTSC-U address: (address, state)} of the functions of one program."""
        import level_catalogue as lc
        out = {}
        if not target.startswith("level_"):
            for name, program, size, us, state in read_map():
                if program == target and us:
                    out[int(us[5:], 16)] = (int(name[5:], 16), state)
            return out
        n = int(target.split("_")[1])
        at = {r[0]: a for r in lc.read_catalogue(version.cfg("levels", "functions.tsv", v="us"))
              for lv, a in r[5] if lv == n}
        here = {r[0]: a for r in lc.read_catalogue() for lv, a in r[5] if lv == n}
        for name, program, size, us, state in read_map():
            if program == "levels" and us in at and name in here:
                out[at[us]] = (here[name], state)
        return out

    def functions(self):
        import level_catalogue as lc
        if self.level is None:
            at = None
        else:
            at = {r[0]: a for r in lc.read_catalogue() for lv, a in r[5] if lv == self.level}
        out = []
        for (program, here), (name, native, obj) in read_index().items():
            if program == self.program and (at is None or here in at):
                out.append((at[here] if at else int(here[5:], 16), name, os.path.join(ROOT, obj), native))
        return out

    def files(self):
        import c_objects
        import shutil
        import level_symbols
        import targets
        out = []
        index = read_index()
        us_start = {(rel, us): pal for program, rel, pal, us, _, _ in c_objects.read_files() if program == self.program}
        for rel, start, obj, names, standalone in self.us.files():
            here = self.place.get(start)
            if not here:
                continue
            if rel.startswith("src/us/"):
                mine = index.get((self.program, "func_%08X" % here[0]))
                if mine and mine[0] == names[0]:
                    out.append((rel, here[0], os.path.join(ROOT, mine[2]), names, standalone))
                    continue
            else:
                pal = us_start[(rel, start)]
                mine = whole_object(self.program, targets.EXECUTABLES[self.program].unit_for(pal), rel)
                if not rel.startswith(LIBRARIES) and os.path.exists(mine):
                    obj, start = mine, pal
            # its absolute code pointers are NTSC-U's (c_objects.file_pieces())
            dest = os.path.join(ROOT, version.build(self.target, "files", rel[4:-2].replace("/", "__") + ".o"))
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            shutil.copy(obj, dest)
            c_objects.rebase_code_words(dest, start, start + len(level_symbols.read_object(obj)["text"]), here[0] - start)
            out.append((rel, here[0], dest, names, standalone))
        return out

    def size(self, name):
        return self.us.size(name)

    def expected(self, name, native):
        there = self.us.expected(name, native)
        here = self.place.get(there) or self.core.get(there)
        return here[0] if here else None


def assembly_path(v=None):
    return version.cfg("assembly.tsv", v=v or version.V)


def read_assembly(v=None):
    """{(program, name): why the function is not C}: asm, hand (assembly on every disc) or remnant."""
    with open(assembly_path(v)) as f:
        return {(program, name): why for name, program, _, why in
                (line.rstrip("\n").split("\t") for line in f if not line.startswith("#"))}


def write_assembly():
    """config/<version>/assembly.tsv from the last build (asm_build.py --c): a function counts as C when every
    program that has it links it from C."""
    import level_catalogue as lc
    import levels
    in_c, missing = {}, []
    for target in list(levels.CORE_PROGRAMS) + [levels.target_name(r["number"]) for r in levels.read_table()]:
        path = version.build(target, "c_functions.txt")
        if not os.path.exists(path):
            missing.append(target)
            continue
        with open(path) as f:
            in_c[target] = {int(line.split("\t")[0], 16) for line in f if not line.startswith("#")}
    if missing:
        sys.exit("not built with asm_build.py --c: " + " ".join(missing))
    places, remnant, front = {}, set(), set()
    for name, kind, _, _, rem, where in lc.read_catalogue(version.cfg("levels", "functions.tsv")):
        places[name] = [(levels.target_name(n), a) for n, a in where]
        if rem:
            remnant.add(("levels", name))
        if kind not in ("shared", "level"):
            front.add(name)         # the front end's or boot_elf's function: its row there counts
    import inventory
    for program, rows in inventory.read_inventory(version.cfg("inventory.tsv")).items():
        remnant |= {(program, "func_%08X" % a) for _, a, _, kind in rows if kind == "remnant"}
    hand = set()
    with open(version.cfg("map.tsv", v="us")) as f:
        for line in f:
            row = line.rstrip("\n").split("\t")
            if not line.startswith("#") and row[5] in ("ASM_FUNC", "DNAS_KEY_TABLE", "LINKER_REMNANT"):
                hand.add((row[1], row[2]))
    out = []
    for name, program, size, us, state in read_map():
        if program == "levels" and name in front:
            continue
        at = places[name] if program == "levels" else [(program, int(name[5:], 16))]
        if all(a in in_c[target] for target, a in at):
            continue
        why = "remnant" if (program, name) in remnant else "hand" if state == "same" and (program, us) in hand else "asm"
        out.append("%s\t%s\t%d\t%s\n" % (name, program, size, why))
    with open(assembly_path(), "w", newline="\n") as f:
        f.write("# The functions of the %s disc that are not C (tools/asian.py assembly): name, program, size,\n"
                "# why (asm: not matched yet; hand: assembly on every disc; remnant: a leftover of the linker).\n"
                % version.LABELS[version.V])
        f.writelines(out)
    print("%d functions are not C, %d of them not matched" % (len(out), sum(line.endswith("\tasm\n") for line in out)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("command", choices=("tables", "objects", "files", "own", "assembly", "list"))
    ap.add_argument("argument", nargs="*")
    ap.add_argument("--no-reuse", action="store_true", help="objects: compile every function again")
    ap.add_argument("-j", "--jobs", type=int, default=4)
    a = ap.parse_args()
    if version.V not in version.ASIAN:
        sys.exit("asian.py: needs --version jp or --version kr")
    if a.command == "tables":
        tables()
    elif a.command == "objects":
        objects(a.jobs, set(a.argument), not a.no_reuse)
    elif a.command == "own":
        index, left = own_objects(set(a.argument))
        for (rel, name, program, here), why in left:
            print("%s %s (%s): %s" % (program, here, name, why))
        print("%d of the functions that only the Asian versions have match, %d do not" % (len(index), len(left)))
    elif a.command == "files":
        whole_files(a.jobs)
    elif a.command == "assembly":
        write_assembly()
    elif a.command == "list":
        for row in read_map():
            if not a.argument or row[4] in a.argument:
                print("%s\t%s\t%d\t%s\t%s" % (row[0], row[1], row[2], row[3] or "-", row[4]))


if __name__ == "__main__":
    main()
