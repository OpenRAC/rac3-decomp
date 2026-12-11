#!/usr/bin/env python3
"""level_tree.py: the level code's sources, and each level's build tree made from them.

    python3 tools/levels.py tree --bootstrap   # src/levels/ and config/levels/text_parts.txt (one-time)
    python3 tools/levels.py tree 01 [16 ...]   # build/levels/<NN_name>/ for those levels
    python3 tools/levels.py tree all
    python3 tools/levels.py tree --fill NN     # after tools/setup_asm.py --target level_NN

## src/levels/ (committed)

As in rac1-decomp and rac2-decomp, every distinct level function of config/levels/functions.tsv
is in src/levels/ once, under its catalogue name:

  - src/levels/shared/LNN_XXXXXXXX.c: the functions in two or more levels (kind `shared`), in the
    order of their canonical level;
  - src/levels/<NN_name>/LNN_XXXXXXXX.c: those of one level only (kind `level`);
  - a level's copy of a front-end function (kind `frontbin` or `boot_elf`) has no source here:
    it is that function, counted once with its program.

A file runs while its functions follow each other in their canonical level, with nothing of
another kind between them, up to about 32 KB; it starts at a function that is 8-aligned in every
level that has it (an object's .text is 8-aligned). The boundaries are estimates, as frontbin's
are, until C shows them. config/levels/text_parts.txt holds each file's flags, one line per file.

## build/levels/<NN_name>/ (generated)

A level's build is a target like frontbin's (tools/targets.py, level_NN), whose sources are made
here: the level's functions in address order, each from the src/levels/ file that holds it,
with its catalogue name replaced by its address in this level (func_XXXXXXXX), as
tools/build_text.py and splat name functions. A run of functions from one source file becomes
one file; a run that starts on a 4-mod-8 address joins the run before it (only assembly is
joined so: a run with C must start 8-aligned). A run of a file config/levels/joins.txt lists goes
into the file of the run before it, in every level (see below). The tree, its file list
(src_files.txt), flags (text_parts.txt) and tables are generated, never committed.

## C in level code

A function written as C stays in its src/levels/ file between `/* localdecomp:start
func_LNN_XXXXXXXX */` and `/* localdecomp:end func_LNN_XXXXXXXX */`, with its catalogue name, and
is compiled into every level that has it. A run of functions from a file with C becomes a file
of its own in each level: the source file's prelude, the declarations of its functions this
run does not have, then the run's functions in this level's order (C as written, the markers
renamed to this level's address). A C function followed by more zero words than gcc's
alignment gets TEXT_PADDING(N) here, per level. Names of front-end functions (catalogue kind
`frontbin` or `boot_elf`) are written `fe_func_XXXXXXXX` in the tree: in a level they are the
level's copy, somewhere else. What the names the C uses stand for in each level is read from
the level's own bytes after compiling (tools/level_symbols.py).

## Joined files (config/levels/joins.txt)

Retail compiled some shared functions in the same object as functions of another file before
them, and their code depends on it: GCC keeps state from one function to the next in a unit. A
file the table lists is compiled after the run before it in each level that has it, in that run's
file and with its flags, which must be the same flags as its own line. tools/check.py compiles its
functions after the same run of their canonical level (function_context).
"""
import collections
import os
import re
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import level_catalogue as lc  # noqa: E402
import levels  # noqa: E402
import memo  # noqa: E402

SRC = os.path.join(ROOT, "src", "levels")
PARTS = os.path.join(ROOT, "config", "levels", "text_parts.txt")
ASM = "asm/levels"            # the INCLUDE_ASM folder in src/levels/; a level's build puts its own there
BASE_FLAGS = "-O2 -G8 -fopt-stack -mno-check-zero-division"
FILE_BYTES = 0x8000
NL = "\r\n"                   # the repo's sources are CRLF
MARKER = re.compile(r'^(INCLUDE_ASM|ASM_FUNC|LINKER_REMNANT|DNAS_KEY_TABLE)\("[^"]*",\s*(func_\w+)\);', re.M)


def stem(name):
    return name[5:]          # func_L01_002F9520 -> L01_002F9520


def bootstrap():
    rows = lc.read_catalogue()
    for d in os.listdir(SRC) if os.path.isdir(SRC) else []:
        p = os.path.join(SRC, d)
        for f in os.listdir(p):
            if f.endswith(".c"):
                with open(os.path.join(p, f), errors="replace") as fh:
                    if "localdecomp:start" in fh.read():
                        sys.exit("%s has C in it; refusing to rebuild src/levels/" % os.path.join(p, f))
    if os.path.isdir(SRC):
        shutil.rmtree(SRC)
    # every level's places in address order, to see what follows what
    by_level = collections.defaultdict(list)
    for r in rows:
        for n, a in r[5]:
            by_level[n].append((a, r))
    nxt = {}
    for n, ps in by_level.items():
        ps.sort(key=lambda p: p[0])
        for (a, r), (b, s) in zip(ps, ps[1:]):
            nxt[(n, r[0])] = s[0]
    files = []                                  # (folder, [rows])
    cur, cur_bytes, folder = None, 0, None
    own = [r for r in rows if r[1] in ("shared", "level")]
    own.sort(key=lambda r: (r[5][0][0], r[5][0][1]))
    for r in own:
        n0, a0 = r[5][0]
        f = "shared" if r[1] == "shared" else levels.dirname(n0)
        aligned = all(a % 8 == 0 for _, a in r[5])
        same = cur is not None and folder == f and cur[-1][5][0][0] == n0
        follows = same and nxt.get((n0, cur[-1][0])) == r[0]
        if follows and (cur_bytes + r[2] <= FILE_BYTES or not aligned) or same and not aligned:
            cur.append(r)
            cur_bytes += r[2]
            continue
        cur, cur_bytes, folder = [r], r[2], f
        files.append((f, cur))
    lines = ["# Compiler flags of the level code's source files (src/levels/), one line per file: the",
             "# file and its flags. Estimates (tools/level_tree.py) until a file has C. No per-function",
             "# flags (docs/build/build-fidelity.md)."]
    for f, rs in files:
        d = os.path.join(SRC, f)
        os.makedirs(d, exist_ok=True)
        rel = "src/levels/%s/%s.c" % (f, stem(rs[0][0]))
        body = ['#include "common.h"', ""]
        for r in rs:
            kind = "LINKER_REMNANT" if r[4] else "INCLUDE_ASM"
            body += ['%s("%s", %s);' % (kind, ASM, r[0]), ""]
        with open(os.path.join(ROOT, rel), "w", newline="") as fh:
            fh.write(NL.join(body))
        lines.append("%s\t%s" % (rel, BASE_FLAGS))
    with open(PARTS, "w", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    print("src/levels/: %d files, %d functions (%d shared, %d level-specific)" % (
        len(files), len(own), sum(1 for r in own if r[1] == "shared"), sum(1 for r in own if r[1] == "level")))


def read_parts():
    out = {}
    with open(PARTS) as fh:
        for line in fh:
            if line.startswith("#") or not line.strip():
                continue
            rel, flags = line.rstrip("\n").split("\t", 1)
            out[rel] = flags
    return out


BLOCK = re.compile(
    r"(/\* localdecomp:start (func_\w+) \*/.*?/\* localdecomp:end \2 \*/[^\n]*\n?)"
    r"|(^(INCLUDE_ASM|ASM_FUNC|LINKER_REMNANT|DNAS_KEY_TABLE)\(\"[^\"]*\",\s*(func_\w+)\);[^\n]*\n?)", re.S | re.M)
FRONT_END = re.compile(r"\b(func_[0-9A-F]{8})(?:_[A-Za-z0-9]+)*\b")


def parse_source(rel):
    """(prelude, [(name, kind, text)]) of a src/levels/ file: the text before its first function,
    then each function's block (kind C, INCLUDE_ASM, ASM_FUNC or LINKER_REMNANT) with the free
    text before it; the text after the last block goes with it."""
    with open(os.path.join(ROOT, rel), newline="") as fh:
        text = fh.read()
    prelude, out, pos = None, [], 0
    for m in BLOCK.finditer(text):
        free = text[pos:m.start()]
        if prelude is None:
            prelude, free = free, ""
        if m.group(2):
            out.append([m.group(2), "C", free + m.group(1)])
        else:
            out.append([m.group(5), m.group(4), free + m.group(3)])
        pos = m.end()
    if out:
        out[-1][2] += text[pos:]
    return (prelude if prelude is not None else text), [tuple(c) for c in out]


def front_end_names(rows):
    """The catalogue's front-end functions (kind frontbin or boot_elf): in a level their names
    stand for the level's copy, which is somewhere else."""
    return {r[0] for r in rows if r[1] in ("frontbin", "boot_elf")}


def level_names(text, fe):
    """C text as a level's tree has it: front-end function names become fe_func_XXXXXXXX."""
    return FRONT_END.sub(lambda m: "fe_" + m.group(0) if m.group(1) in fe else m.group(0), text)


def function_context(name, own_src="", rows=None):
    """(flags, context): the flags of the src/levels/ file that holds `name` and what that file
    puts in front of the function in a level's tree (its prelude and the declarations of the
    functions before it), for tools/check.py."""
    import srcfiles as sf
    entry = source_entries().get(name)
    if entry is None:
        return None, ""
    rel = entry[0]
    prelude, chunks = parse_source(rel)
    out = [prelude]
    for n, _, body in chunks:
        if n == name:
            break
        decl = sf.declarations_only(body)
        if decl:
            out.append(decl + "\n")
    rows = rows or lc.read_catalogue()
    fe = front_end_names(rows)
    if rel in read_joins():
        out.insert(0, joined_context(name, rel, rows, fe))
    return read_parts().get(rel, BASE_FLAGS).split(), level_names("".join(out), fe)


def joined_runs(name, rel, rows):
    """(level, runs): the runs the unit of `name`'s run holds before it in its canonical level,
    `name` being in `rel`, a file config/levels/joins.txt lists, as [(owner, functions)] in link
    order (the functions as level_runs() gives them)."""
    import targets
    number = int(name[6:8])
    sources = source_entries()
    with_c = {f for f, kind in sources.values() if kind == "C"}
    text_end = targets.LEVELS[levels.target_name(number)].units[0].end
    runs, _ = level_runs(number, rows, sources, text_end)
    for _, _, unit in units_of(number, runs, read_parts(), read_joins(), with_c):
        for i, (owner, _, fns) in enumerate(unit):
            if owner == rel and any(r[0] == name for _, _, r, _ in fns):
                return number, [(o, f) for o, _, f in unit[:i]]
    raise ValueError("%s is not in level %02d" % (name, number))


def joined_context(name, rel, rows, fe):
    """What the unit of `name`'s run holds before it in its canonical level, `name` being in `rel`,
    a file config/levels/joins.txt lists: the runs before it, as the level's tree has them."""
    number, runs = joined_runs(name, rel, rows)
    with_c = {f for f, kind in source_entries().values() if kind == "C"}
    d = levels.dirname(number)
    asm_text, remnants = "asm/levels/%s/nonmatching/text" % d, "asm/levels/%s/remnants" % d
    return "".join(run_text(o, f, with_c, fe, number, asm_text, remnants) for o, f in runs).replace(NL, "\n")


def c_functions_text(owner, names, fe):
    """`owner`'s C for its functions `names`, in that order, as one unit holds them with nothing of
    one level's (no padding, markers as written): the file's prelude, the declarations of its other
    functions up to the last of them, then their blocks, with the tree's front-end names."""
    import srcfiles as sf
    prelude, chunks = parse_source(owner)
    index = {n: i for i, (n, _, _) in enumerate(chunks)}
    missing = [n for n in names if n not in index or chunks[index[n]][1] != "C"]
    if missing:
        raise ValueError("%s has no C for %s" % (owner, ", ".join(missing)))
    last = max(index[n] for n in names)
    decl = [sf.declarations_only(body) for n, _, body in chunks[:last + 1] if n not in names]
    out = [prelude.rstrip("\r\n") + "\n\n"]
    out += [x.rstrip("\r\n") + "\n" for x in decl if x]
    out += [chunks[index[n]][2].rstrip("\r\n") + "\n\n" for n in names]
    return level_names("".join(out), fe).replace(NL, "\n")


def whole_c_owner(name, rel):
    """Can this whole PAL C owner reproduce the function's canonical compilation unit?"""
    if source_entries().get(name) != (rel, "C"):
        return False
    _, chunks = parse_source(rel)
    if len(chunks) < 2 or any(kind != "C" for _, kind, _ in chunks):
        return False
    names = [n for n, _, _ in chunks]
    number = int(name[6:8])
    catalogue = os.path.join(ROOT, "config", "levels", "functions.tsv")
    places = sorted((address, row[0]) for row in lc.read_catalogue(catalogue)
                    for level, address in row[5] if level == number)
    for i, (address, first) in enumerate(places):
        if first == names[0]:
            after = i + len(names)
            return ([n for _, n in places[i:after]] == names and address % 8 == 0
                    and (after == len(places) or places[after][0] % 8 == 0))
    return False


@memo.kept()
def source_entries():
    """{catalogue name: (file, kind, chunk)} from src/levels/: kind INCLUDE_ASM, ASM_FUNC,
    LINKER_REMNANT or C."""
    out = {}
    for d, _, fs in os.walk(SRC):
        for f in sorted(fs):
            if not f.endswith(".c"):
                continue
            rel = os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, "/")
            text = open(os.path.join(d, f), errors="replace").read()
            for m in MARKER.finditer(text):
                out.setdefault(m.group(2), (rel, m.group(1)))
            for name in re.findall(r"localdecomp:start (func_\w+)", text):
                out[name] = (rel, "C")
    return out


DIVS_NOPS = os.path.join(ROOT, "config", "levels", "divs_nops.txt")
JOINS = os.path.join(ROOT, "config", "levels", "joins.txt")


def read_joins(path=JOINS):
    """The src/levels/ files config/levels/joins.txt lists, one per line (# starts a comment)."""
    out = set()
    if os.path.exists(path):
        with open(path) as fh:
            for line in fh:
                line = line.split("#", 1)[0].strip()
                if line:
                    out.add(line)
    return out


def read_divs_nops(path=DIVS_NOPS):
    """{catalogue name: line} from config/levels/divs_nops.txt: the `nop`s retail has in front of
    each div.s/sqrt.s of a level function, one count per div.s/sqrt.s in order (the format of
    config/frontbin/divs_nops.txt, read by tools/asm_filter.py)."""
    out = {}
    if os.path.exists(path):
        with open(path) as fh:
            for line in fh:
                f = line.split("#")[0].split()
                if len(f) > 1:
                    out[f[0]] = " ".join(f)
    return out


SQ_RA_FUNCS = os.path.join(ROOT, "config", "levels", "sq_ra_funcs.txt")


def read_sq_ra_funcs(path=SQ_RA_FUNCS):
    """The catalogue names in config/levels/sq_ra_funcs.txt: level functions whose callee-saved
    registers and $ra retail saves with sq in ascending 16-byte slots (tools/asm_filter.py,
    sq_rewrite; the format of config/frontbin/sq_ra_funcs.txt)."""
    out = set()
    if os.path.exists(path):
        with open(path) as fh:
            for line in fh:
                f = line.split("#")[0].split()
                if f:
                    out.add(f[0])
    return out


def level_runs(number, rows, sources, text_end):
    """Collect consecutive PAL catalogue placements using their owning file."""
    places = sorted((a, r) for r in rows for n, a in r[5] if n == number)
    runs = []
    for i, (a, r) in enumerate(places):
        nxt = places[i + 1][0] if i + 1 < len(places) else text_end
        if r[1] in ("frontbin", "boot_elf"):
            owner, kind = "front end", "LINKER_REMNANT" if r[4] else "INCLUDE_ASM"
        else:
            if r[0] not in sources:
                sys.exit("%s (level %02d, 0x%08X) is in the catalogue but not in src/levels/" % (r[0], number, a))
            owner, kind = sources[r[0]]
        if runs and (runs[-1][0] == owner or a % 8):
            if kind == "C" and runs[-1][0] != owner:
                sys.exit("%s has C but starts on a 4-mod-8 address in level %02d (0x%08X), after a function "
                         "of another file: C starts 8-aligned" % (r[0], number, a))
            runs[-1][2].append((a, kind, r, nxt))
        else:
            runs.append([owner, a, [(a, kind, r, nxt)]])
    return runs, places


def units_of(number, runs, parts, joins, with_c):
    """Level `number`'s compile units in link order, [start, owner, runs]: one per run, but a run
    of a file in `joins` goes into the unit before it, which must be a C file's with the same
    flags (as a set: the unit is compiled with its first file's line)."""
    units = []
    for run in runs:
        owner, start, _ = run
        if owner not in joins:
            units.append([start, owner, [run]])
            continue
        before = units[-1][1] if units else None
        if before not in with_c or owner not in with_c:
            raise ValueError("%s (config/levels/joins.txt) has no C run before it in level %02d (0x%08X)"
                             % (owner, number, start))
        if sorted(parts.get(owner, BASE_FLAGS).split()) != sorted(parts.get(before, BASE_FLAGS).split()):
            raise ValueError("%s joins %s's unit in level %02d: their lines in config/levels/text_parts.txt "
                             "must hold the same flags" % (owner, before, number))
        units[-1][2].append(run)
    return units


def run_text(owner, fns, with_c, fe, number, asm_text, remnants, parsed=None):
    """The tree's text for one run of `owner`'s functions."""
    if owner in with_c:
        source = parsed[owner] if parsed is not None else parse_source(owner)
        return c_run(owner, source, fns, fe, number, asm_text, remnants)
    lines = ['#include "common.h"', ""]
    for a, kind, _, _ in fns:
        folder = remnants if kind == "LINKER_REMNANT" else asm_text
        lines += ['%s("%s", func_%08X);' % (kind, folder, a), ""]
    return NL.join(lines)


def build_tree(number, rows=None, sources=None, parts=None):
    import targets
    rows = rows or lc.read_catalogue()
    sources = sources if sources is not None else source_entries()
    parts = parts if parts is not None else read_parts()
    d = levels.dirname(number)
    b = os.path.join(ROOT, "build", "levels", d)
    src = os.path.join(b, "src")
    if os.path.isdir(src):
        shutil.rmtree(src)
    os.makedirs(src)
    with_c = {rel for rel, kind in sources.values() if kind == "C"}
    text_end = targets.LEVELS[levels.target_name(number)].units[0].end
    asm_text = "asm/levels/%s/nonmatchings/text" % d
    remnants = "asm/levels/%s/remnants" % d
    runs, places = level_runs(number, rows, sources, text_end)
    fe = front_end_names(rows) if with_c else set()
    parsed = {rel: parse_source(rel) for rel in with_c}
    try:
        units = units_of(number, runs, parts, read_joins(), with_c)
    except ValueError as e:
        sys.exit(str(e))
    files, flags = [], []
    for start, owner, unit in units:
        rel = "build/levels/%s/src/%06X.c" % (d, start)
        text = ""
        for i, (o, _, fns) in enumerate(unit):
            if i:
                text += "/* %s, compiled in this unit (config/levels/joins.txt) */%s" % (o, NL)
            text += run_text(o, fns, with_c, fe, number, asm_text, remnants, parsed)
        with open(os.path.join(ROOT, rel), "w", newline="") as fh:
            fh.write(text)
        files.append("%s %08X" % (rel, start))
        flags.append("0x%08X     %s" % (start, parts.get(owner, BASE_FLAGS)))
    head = "# %s's source files in link order (tools/level_tree.py; generated, never committed)." % d
    with open(os.path.join(b, "src_files.txt"), "w", newline="") as fh:
        fh.write(NL.join([head] + files) + NL)
    with open(os.path.join(b, "text_parts.txt"), "w", newline="") as fh:
        fh.write(NL.join(["# %s's flags per source file (tools/level_tree.py, from config/levels/text_parts.txt)." % d] + flags) + NL)
    write_divs_nops(b, number, places)
    write_sq_ra_funcs(b, number, places)
    if not os.path.exists(os.path.join(b, "localdecomp_flags.txt")):
        with open(os.path.join(b, "localdecomp_flags.txt"), "w") as fh:
            fh.write("")
    if not os.path.exists(os.path.join(b, "symbol_addrs.txt")):
        with open(os.path.join(b, "symbol_addrs.txt"), "w", newline="") as fh:
            fh.write("// %s: named symbols for splat%s" % (d, NL))
    return len(files), len(places)


def sony_context_owner(rel, flags=None):
    """The mixed Sony source file format supported by the whole-run check."""
    if not rel.startswith("src/levels/39_multiplayer_menu/"):
        return False
    flags = read_parts().get(rel, "").split() if flags is None else flags
    return {"@ee296", "@eeas"} <= set(flags) and any(kind != "C" for _, kind, _ in parse_source(rel)[1])


def sony_context_asm(rel):
    """PAL assembly dependencies of a supported mixed owner, by canonical name."""
    for name, kind, _ in parse_source(rel)[1]:
        if kind != "C":
            folder = "remnants" if kind == "LINKER_REMNANT" else "nonmatchings/text"
            yield f"asm/levels/39_multiplayer_menu/{folder}/func_{name[-8:]}.s"


def sony_context_source(name, rel, target):
    """The same canonical generated source that the complete PAL build compiles."""
    rows = lc.read_catalogue(os.path.join(ROOT, "config/levels/functions.tsv"))
    sources = source_entries()
    if sources.get(name) != (rel, "C") or target.level != 39:
        raise ValueError("Sony context requires its original Level 39 C owner")
    runs, _ = level_runs(39, rows, sources, target.units[0].end)
    containing = [run for run in runs if any(r[0] == name for _, _, r, _ in run[2])]
    if len(containing) != 1:
        raise ValueError("Sony context requires one canonical PAL run")
    (owner, start, fns), = containing
    if owner != rel or not any(kind != "C" for _, kind, _, _ in fns):
        raise ValueError("Sony context requires the real mixed PAL run")
    if any(sources.get(row[0], (None, None))[0] != rel for _, _, row, _ in fns):
        raise ValueError("Sony context cannot include another source owner's marker")
    text = c_run(rel, parse_source(rel), fns, front_end_names(rows), 39,
                 target.units[0].asm_dir, target.remnants)
    siblings = {row[0]: a for a, kind, row, _ in fns if kind == "C"}
    return start, text, siblings


def write_divs_nops(b, number, places, table=None):
    """The level's div.s/sqrt.s nop table (tools/asm_filter.py): config/levels/divs_nops.txt's
    rows for the catalogue functions this level has, under this level's names (func_XXXXXXXX)."""
    table = read_divs_nops() if table is None else table
    lines = ["# level %02d's nops before div.s/sqrt.s (tools/level_tree.py, from config/levels/divs_nops.txt)."
             % number]
    lines += ["func_%08X %s" % (a, " ".join(table[r[0]].split()[1:])) for a, r in places if r[0] in table]
    with open(os.path.join(b, "divs_nops.txt"), "w", newline="") as fh:
        fh.write(NL.join(lines) + NL)


def write_sq_ra_funcs(b, number, places, table=None):
    """The level's sq-$ra table (tools/asm_filter.py): the functions of config/levels/sq_ra_funcs.txt
    this level has, under this level's names (func_XXXXXXXX)."""
    table = read_sq_ra_funcs() if table is None else table
    lines = ["# level %02d's functions that save $ra with sq (tools/level_tree.py, from config/levels/sq_ra_funcs.txt)."
             % number]
    lines += ["func_%08X" % a for a, r in places if r[0] in table]
    with open(os.path.join(b, "sq_ra_funcs.txt"), "w", newline="") as fh:
        fh.write(NL.join(lines) + NL)


def code_size(number, address, size):
    """`size` (the catalogue's, without the zero words after the function) plus the last jump's
    delay slot when that is a zero word (a nop): gcc emits it as part of the function."""
    global _RETAIL
    if number not in _RETAIL:
        import level_symbols
        import targets
        _RETAIL[number] = level_symbols.retail_text(targets.get(levels.target_name(number)))
    base, text = _RETAIL[number]
    at = address - base + size - 4
    if 0 <= at and at + 8 <= len(text):
        w = int.from_bytes(text[at:at + 4], "little")
        op = w >> 26
        jump = (op == 0 and w & 0x3F in (8, 9)) or op in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17)
        if jump and text[at + 4:at + 8] == b"\0\0\0\0":
            return size + 4
    return size


_RETAIL = {}


def fill_words(number, address, size, nxt):
    """How many words of the linker's 0xCDCDCDCD fill follow the code of a function at `address`
    (`size` bytes, code_size()) before the next function at `nxt`: a file whose code ends on a
    4-mod-8 address has one there, where the next file's .align 3 starts. The C build must
    emit them itself, TEXT_FILL(N), as it pads with zeros otherwise."""
    code_size(number, address, size)        # loads _RETAIL[number]
    base, text = _RETAIL[number]
    n, at = 0, address + size
    while at + 4 <= nxt and text[at - base:at - base + 4] == b"\xcd\xcd\xcd\xcd":
        n += 1
        at += 4
    return n


def alignment_nop(number, address, size):
    """1 when the code of a function at `address` (`size` bytes, code_size()) ends on a 4-mod-8
    address with a zero word after it that is not part of the function: the alignment nop of an
    object whose next object is aligned wider than 8, so the linker's fill starts a word later
    (func_L13_003D2690). The C build emits that nop itself, TEXT_PADDING(1), then TEXT_FILL."""
    code_size(number, address, size)        # loads _RETAIL[number]
    base, text = _RETAIL[number]
    end = address + size
    return int(end % 8 == 4 and text[end - base:end - base + 4] == bytes(4))


def zero_words(number, address, size, nxt):
    """How many zero words follow the code of a function at `address` (`size` bytes, code_size())
    before the next function at `nxt`: a run of them before the linker's fill is the padding of an
    object whose next object is aligned wider (func_L39_004E1268: six, then one fill word)."""
    code_size(number, address, size)        # loads _RETAIL[number]
    base, text = _RETAIL[number]
    n, at = 0, address + size
    while at + 4 <= nxt and text[at - base:at - base + 4] == bytes(4):
        n += 1
        at += 4
    return n


def text_padding(address, size, nxt):
    """N of TEXT_PADDING(N) after a C function at `address` of `size` bytes when the next
    function is at `nxt`: the zero words between them that gcc's .align 3 does not give."""
    end = address + size
    aligned = (end + 7) & ~7 if nxt % 8 == 0 else end
    return max(0, (nxt - aligned) // 4)


def other_declarations(chunks, mine):
    """Keep a later extern from preceding its own typedef in a retained block.

    For example, level 19 keeps the block that defines V4_3C41F0 and declares
    its vector, but omits a later block that redeclares it with a section hint.
    Only the first declaration belongs in this run.
    """
    import srcfiles as sf
    last = max((i for i, (name, _, _) in enumerate(chunks) if name not in mine), default=-1)
    types, local = set(), set()
    for name, _, body in chunks[:last + 1]:
        for stmt in sf.declaration_statements(body):
            # Limit this to simple objects. A prototype or a multi-declarator
            # statement can introduce other names the run still needs.
            obj = re.fullmatch(r"extern\s+(\w+)\s+(\w+)(?:\s+__attribute__\s*\(\([^,]*\)\))?\s*;", stmt)
            if name in mine:
                if stmt.startswith("typedef "):
                    types.update(sf.declared_names(stmt))
                elif obj and obj[1] in types:
                    local.add(obj.groups())
            elif not obj or obj.groups() not in local:
                yield stmt


def c_run(owner, source, fns, fe, number, asm_text, remnants):
    """A level's file for a run of functions from `owner`, a src/levels/ file with C: its prelude,
    the declarations of its functions this run does not have, then the run's functions in the
    level's order, with this level's names."""
    prelude, chunks = source
    index = {name: i for i, (name, _, _) in enumerate(chunks)}
    mine = {r[0] for _, _, r, _ in fns}
    last = max(index.get(r[0], -1) for _, _, r, _ in fns)
    out = [level_names(prelude.rstrip("\r\n"), fe) + NL + NL]
    decl = list(other_declarations(chunks[:last + 1], mine))
    if decl:
        out.append("/* declarations of %s's other functions */%s%s%s%s" % (
            owner, NL, level_names(NL.join(x.replace("\n", NL) for x in decl), fe), NL, NL))
    for a, kind, r, nxt in fns:
        if r[0] in index and kind == "C":
            body = level_names(chunks[index[r[0]]][2], fe)
            body = body.replace("localdecomp:start %s " % r[0], "localdecomp:start func_%08X " % a)
            body = body.replace("localdecomp:end %s " % r[0], "localdecomp:end func_%08X " % a)
            out.append(body.rstrip("\r\n") + NL)
            csize = code_size(number, a, r[2])
            fill = fill_words(number, a, csize, nxt)
            nop = 0
            if not fill and alignment_nop(number, a, csize):
                fill = fill_words(number, a, csize + 4, nxt)
                nop = 1 if fill else 0
            if not fill:
                zeros = zero_words(number, a, csize, nxt)
                if zeros > 1:
                    fill = fill_words(number, a, csize + 4 * zeros, nxt)
                    nop = zeros if fill else 0
            if nop:
                out.append("TEXT_PADDING(%d);  /* level %02d: the alignment padding before the fill (tools/level_tree.py) */%s"
                           % (nop, number, NL))
            if fill:
                out.append("TEXT_FILL(%d);  /* level %02d (tools/level_tree.py) */%s" % (fill, number, NL))
            pad = text_padding(a, csize + 4 * nop + 4 * fill, nxt)
            if pad:
                out.append("TEXT_PADDING(%d);  /* level %02d (tools/level_tree.py) */%s" % (pad, number, NL))
            out.append(NL)
        else:
            if r[0] in index:
                free = BLOCK.split(chunks[index[r[0]]][2])[0]
                if free.strip():
                    out.append(level_names(free, fe))
            folder = remnants if kind == "LINKER_REMNANT" else asm_text
            out.append('%s("%s", func_%08X);%s%s' % (kind, folder, a, NL, NL))
    return "".join(out)


ADDR_LINE = re.compile(r"^\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/")
WORD_LINE = re.compile(r"^\s*\.word\s")
SIZE_LINE = re.compile(r"(nonmatching (func_[0-9A-F]{8}), )0x([0-9A-Fa-f]+)")


def covered_end(text):
    """One past the last byte a function's .s emits: its instruction lines carry their address;
    a `.word` line without one (tools/fix_quadword_ops.py) is the next word."""
    end = None
    for line in text.splitlines():
        m = ADDR_LINE.match(line)
        if m:
            end = int(m.group(1), 16) + 4
        elif WORD_LINE.match(line) and end is not None:
            end += 4
    return end


# opcodes the R5900 does not have, which data decodes to; the assembler refuses or asserts on them
# (rac3-uya-decomp's tools/objdiff/gen_level_targets.py writes them as words the same way)
NOT_EE = {"sdc1", "ldc1", "sdc2", "ldc2", "lwc2", "swc2", "sc", "ll", "lld", "scd"}
INSN_LINE = re.compile(r"^(\s*/\*\s*[0-9A-F]+\s+[0-9A-F]{8}\s+([0-9A-F]{8})\s*\*/)( +)([a-z][\w.]*)(.*)$")
LOCAL_LABEL = re.compile(r"^\s*(\.L[0-9A-F]+):", re.M)


def raw_branches(text):
    """Data among a level's code (the multiplayer menu has much) disassembles to branches that
    leave their function, jumps in delay slots and opcodes the R5900 lacks, which the assembler
    refuses or asserts on.
    Such an instruction is written as the word retail has (rac1-decomp writes branches out of a
    function the same way). Returns the new text and how many lines changed."""
    defined = set(LOCAL_LABEL.findall(text))
    out, n = [], 0
    for line in text.split("\n"):
        m = INSN_LINE.match(line.rstrip("\r"))
        if m:
            op, args, slot = m.group(4), m.group(5), len(m.group(3)) > 2
            branch = op[0] in "bj" and op not in ("break",)
            away = any(l not in defined for l in re.findall(r"\.L[0-9A-F]+", args))
            if branch and (slot or away) or op in NOT_EE:
                word = int.from_bytes(bytes.fromhex(m.group(2)), "little")
                cr = "\r" if line.endswith("\r") else ""
                line = "%s  .word 0x%08X /* %s%s */%s" % (m.group(1), word, op, args.replace("*/", ""), cr)
                n += 1
        out.append(line)
    return "\n".join(out), n


def fill_gaps(number):
    """After tools/setup_asm.py: where splat cut a function's .s short of the next function (it
    splits hand-written code and the linker's 0xCDCDCDCD fill on its own), the missing words go at
    the end of that .s as `.word`s, so the function ends where the catalogue says. Words that
    are all zero are left to TEXT_PADDING (tools/trailing_padding.py)."""
    import struct
    import targets
    t = targets.LEVELS[levels.target_name(number)]
    data = open(t.path("elf"), "rb").read()
    _, secs = levels.read_elf(data)
    base, size, _, text = secs[-1]
    # every function of the tree, C too (a C function's place ends the .s before it)
    rx = re.compile(r'(?:INCLUDE_ASM|ASM_FUNC|LINKER_REMNANT|DNAS_KEY_TABLE)\("([^"]+)",\s*(func_[0-9A-F]{8})\);'
                    r'|/\* localdecomp:start ()(func_[0-9A-F]{8}) \*/')
    order = []
    for line in open(t.path("files")):
        if line.startswith("#") or not line.strip():
            continue
        rel = line.split()[0]
        order += [(m[0] or m[2], m[1] or m[3]) for m in rx.findall(open(os.path.join(ROOT, rel)).read())]
    fixed, raw = 0, 0
    for i, (folder, name) in enumerate(order):
        if not folder:
            continue
        nxt = int(order[i + 1][1][5:], 16) if i + 1 < len(order) else base + size
        path = os.path.join(ROOT, folder, name + ".s")
        src = open(path, newline="").read()
        src2, k = raw_branches(src)
        if k:
            open(path, "w", newline="").write(src2)
            src, raw = src2, raw + k
        end = covered_end(src)
        if end is None or end >= nxt:
            continue
        gap = text[end - base:nxt - base]
        ws = struct.unpack("<%dI" % (len(gap) // 4), gap)
        if not any(ws):
            continue
        nl = "\r\n" if "\r\n" in src else "\n"
        src = src.rstrip("\r\n") + nl + "    /* the rest up to the next function (tools/level_tree.py fill_gaps) */" + nl
        src += "".join("    /* %06X %08X %08X */ .word 0x%08X%s" % (0, end + 4 * k, w, w, nl) for k, w in enumerate(ws))
        start = int(name[5:], 16)
        src = SIZE_LINE.sub(lambda m: m.group(1) + "0x%X" % (nxt - start), src, count=1)
        open(path, "w", newline="").write(src)
        fixed += 1
    print("%s: %d functions' assembly completed up to the next function, %d branches written as words"
          % (levels.dirname(number), fixed, raw))


def main(argv):
    if argv[:1] == ["--bootstrap"]:
        bootstrap()
        return
    if argv[:1] == ["--fill"]:
        for n in (sorted(levels.NAMES) if argv[1:] == ["all"] else [int(x) for x in argv[1:]]):
            fill_gaps(n)
        return
    if not argv:
        sys.exit(__doc__)
    numbers = sorted(levels.NAMES) if argv == ["all"] else [int(x) for x in argv]
    rows, sources, parts = lc.read_catalogue(), source_entries(), read_parts()
    for n in numbers:
        nf, np = build_tree(n, rows, sources, parts)
        print("%s: %d functions in %d files" % (levels.dirname(n), np, nf))


if __name__ == "__main__":
    main(sys.argv[1:])
