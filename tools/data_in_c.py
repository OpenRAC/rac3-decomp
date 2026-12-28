#!/usr/bin/env python3
"""data_in_c.py: the programs' initialised data in C, on every disc, without a byte of it in the repository.

    python3 tools/data_in_c.py --version us places [TARGET ...]   # where each named block is (build/<v>/data/places/)
    python3 tools/data_in_c.py split                              # config/data_in_c.tsv and src/data/ from the places
    python3 tools/data_in_c.py rewrite                            # src/data/ again after a rename
    python3 tools/data_in_c.py --version us verify [TARGET ...]   # compile the blocks, compare them with the disc
    python3 tools/data_in_c.py check                              # the table and src/data/ agree (CI, no disc)

A block starts at an address that the C code names (its extern declarations) and runs to the next
one, so the blocks of a section cover every byte of it once. The place of a name on a disc is what
the linker needs there: tools/level_symbols.py reads it from the code's own bytes, on PAL and
every other disc alike. One file in src/data/ therefore serves all discs and all levels that
have the block:

    f32 hero_run_speed[] = {
    #include "data_inc/D_001D9A40.inc"
    };

The include file with the values is made from your own disc into build/<version>/data/ and is
never committed (LEGAL.md). A block that a program does not have is left out of that program.
`verify` compiles a program's blocks with the game's compiler, puts each at its place and compares
the whole section with the disc. It writes the sizes (no values) to progress/data.tsv, from which
tools/progress.py counts the data of each disc.

The sections are the ones of rac1-decomp's count: .lit, .data, core.data, core.rdata, core.lit,
.rodata and the three lvl.* tables. Not counted: .vutext (vector unit programs), legal.data (a
picture), mc1.data (two driver files for the other processor), .reginfo and patch.data.
"""
import argparse
import collections
import glob
import json
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import version  # noqa: E402

SECTIONS = ("core.data", "core.rdata", "core.lit", ".lit", ".data", ".rodata", "lvl.vtbl", "lvl.camvtbl", "lvl.sndvtbl")
VERSIONS = tuple(version.VERSIONS)


def programs():
    import levels
    return list(levels.CORE_PROGRAMS) + [levels.target_name(r["number"]) for r in levels.read_table()]


def dump_path(target):
    """The program's ELF as tools/levels.py dump writes it."""
    base = "baserom" if version.V == "pal" else os.path.join("baserom", version.V)
    if target.startswith("level_"):
        found = glob.glob(os.path.join(ROOT, base, "levels", target[6:] + "_*.elf"))
        return found[0] if found else None
    path = os.path.join(ROOT, base, target + ".elf")
    return path if os.path.exists(path) else None


def data_sections(target):
    """[(section, address, bytes)] of the program's initialised data."""
    import asm_build
    _, secs = asm_build.sections_of(target, dump_path(target))
    return secs, [(name, a, b[:n]) for name, a, n, kind, b in secs if name in SECTIONS and kind != 8 and n]


ASSIGN = re.compile(r"^(\w+) = 0x([0-9A-Fa-f]+);", re.M)


def names_of(target, secs):
    """{name: address} of what the program's C refers to."""
    if version.V == "pal":
        import targets
        if target.startswith("level_"):
            path = os.path.join(targets.LEVELS[target].build_dir, "symbol_addrs_derived.txt")
        else:
            path = os.path.join("config", target, "symbol_addrs_resolved.txt")
        with open(os.path.join(ROOT, path)) as f:
            return {n: int(a, 16) for n, a in ASSIGN.findall(f.read())}
    import asm_build
    return {n: a for n, a in asm_build.c_pieces(target, secs)[1].items() if isinstance(a, int)}


def places_path(target):
    return os.path.join(ROOT, "build", version.V, "data", "places", target + ".json")


def places(target):
    """Writes {section: [address, size, {address: [names]}]} of one program."""
    secs, data = data_sections(target)
    names = names_of(target, secs)
    out = {}
    for section, base, b in data:
        at = collections.defaultdict(list)
        for name, a in names.items():
            if base <= a < base + len(b) and not re.match(r"(f|func)_", name):
                at[a].append(name)
        out[section] = [base, len(b), {str(a): sorted(n) for a, n in sorted(at.items())}]
    path = places_path(target)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        json.dump(out, f)
    return target, sum(len(v[2]) for v in out.values())


def one_place(job):
    version.V, target = job
    return places(target)


TABLE = os.path.join(ROOT, "config", "data_in_c.tsv")
SOURCES = os.path.join(ROOT, "src", "data")
TABLE_HEAD = """# The blocks of initialised data that have a C file (tools/data_in_c.py). No values here.
# label\ttype\tsource file\tother names of the same block
"""
SIZE = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "f32": 4}
KNOWN = {"char": "s8", "float": "f32", "int": "s32", "short": "s16", "unsigned int": "u32", "unsigned char": "u8",
         "unsigned short": "u16"}
EXTERN = re.compile(r"^extern\s+(?:const\s+)?((?:struct\s+|unsigned\s+)?\w+)\s*([*]*)\s*(\w+)\s*((?:\[[^\]]*\]\s*)*)"
                    r"(?:__attribute__\(\(.*\)\))?\s*;", re.M)
HEAD_LABEL = "%s_%s_start"           # the bytes of a section before the first name


def rows():
    """[(label, type, source file, [other names])]"""
    out = []
    with open(TABLE) as f:
        for line in f:
            if not line.startswith("#"):
                label, kind, path, others = line.rstrip("\n").split("\t")
                out.append((label, kind, path, others.split(",") if others else []))
    return out


def every_place():
    """{(version, target): {section: [address, size, {address: names}]}} of the places commands."""
    out = {}
    for v in VERSIONS:
        for path in sorted(glob.glob(os.path.join(ROOT, "build", v, "data", "places", "*.json"))):
            with open(path) as f:
                out[(v, os.path.basename(path)[:-5])] = json.load(f)
    return out


def head_label(target, section):
    return HEAD_LABEL % ("level" if target.startswith("level_") else target, section.strip(".").replace(".", "_"))


def blocks(target, table):
    """[(section, address, size, names)] of one program, every byte of its sections once."""
    import symbols
    out = []
    for section, (base, size, at) in table.items():
        starts = sorted((int(a), sorted({symbols.key(n) for n in names})) for a, names in at.items())
        if not starts or starts[0][0] != base:
            starts.insert(0, (base, [head_label(target, section)]))
        for i, (a, names) in enumerate(starts):
            end = starts[i + 1][0] if i + 1 < len(starts) else base + size
            out.append((section, a, end - a, names))
    return out


def label_sets(everything):
    """{name: label}: names that share an address in a program are one block. A name that would put
    a label at two addresses of one program keeps its own."""
    parent, uses = {}, collections.Counter()

    def find(x):
        while parent.setdefault(x, x) != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    at = {}
    members = collections.defaultdict(set)
    for key, table in everything.items():
        for section, a, n, names in blocks(key[1], table):
            for name in names:
                uses[name] += 1
                find(name)
                at.setdefault(name, {})[key] = a
    for name in parent:
        members[name].add(name)
    spots = {name: dict(where) for name, where in at.items()}
    for key, table in sorted(everything.items()):
        for section, a, n, names in blocks(key[1], table):
            for other in names[1:]:
                x, y = find(names[0]), find(other)
                if x == y:
                    continue
                small, big = sorted((x, y), key=lambda r: len(spots[r]))
                if any(spots[big].get(k, v) != v for k, v in spots[small].items()):
                    continue
                parent[small] = big
                spots[big].update(spots.pop(small))
                members[big] |= members.pop(small)
    return {name: root for root, names in members.items() for name in names}, members, uses


def readable_names():
    """{label: the name that include/names/ and the multiplayer program's own names give it}"""
    import symbols
    out = {}
    for path in sorted(glob.glob(os.path.join(ROOT, "include", "names", "**", "*.h"), recursive=True)):
        with open(path) as f:
            for m in re.finditer(r"^#define (\w+) (D_\w+)\s*$", f.read(), re.M):
                out.setdefault(m.group(2), m.group(1))
    for name, old in symbols.tables()[1].items():
        if old.startswith("D_"):
            out.setdefault(old, name)
    return out


def block_names(labels):
    """{label: the name its block has in src/data/}: the readable name, or the label when another
    block has that name too (the same variable at another place of another program or disc)."""
    readable = readable_names()
    count = collections.Counter(readable.get(x, x) for x in labels)
    return {x: readable[x] for x in labels if x in readable and count[readable[x]] == 1}


def declarations():
    """{raw name: Counter of element types}, {raw name: Counter of source files} from the extern lines of src/."""
    names = readable_names()
    raw = {b: a for a, b in names.items()}
    kinds, files = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter)
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True):
        rel = os.path.relpath(path, ROOT)
        if rel.startswith("src/data/"):
            continue
        with open(path) as f:
            text = f.read()
        for kind, stars, name, dims in EXTERN.findall(text):
            name = raw.get(name, name)
            kinds[name]["u32" if stars else KNOWN.get(kind, kind)] += 1
            files[name][rel] += 1
    return kinds, files, names


def fits_type(kind, address, data):
    n = SIZE[kind]
    if address % n or len(data) % n:
        return False
    if kind != "f32":
        return True
    for w in struct.unpack("<%dI" % (len(data) // 4), data):
        e = w >> 23 & 0xFF
        if (e == 0 and w & 0x7FFFFFFF) or e == 255 or not 80 <= e <= 180 and e:
            return False
    return True


def source_file(label, owners, programs_):
    """src/data/...: next to the code that names the block (the folder of its source file), by program."""
    levels_ = sorted({t for t in programs_ if t.startswith("level_")})
    owner = min(owners, key=lambda f: ("/us/" in f, "/shared/" not in f, f)) if owners else None
    if levels_:
        import levels
        if len(levels_) > 1:
            group = "levels/shared"
        else:
            group = "levels/" + levels.dirname(int(levels_[0][6:]))
    elif "frontbin" in programs_:
        group = "frontbin"
    else:
        group = sorted(programs_)[0]
    topic = "unnamed"
    if owner:
        parts = re.sub(r"^src/(us/)?", "", owner).split("/")[:-1]
        parts = [p for p in parts if p not in ("levels", "shared", "frontbin", "boot_elf", "mp_core", "i5bootn", "text", "core")
                 and not re.match(r"\d\d_", p)]
        topic = parts[0] if parts else "general"
    return "src/data/%s/%s.c" % (group, topic)


def split():
    everything = every_place()
    label_of, members, uses = label_sets(everything)
    kinds, owners, readable = declarations()
    where, wanted = collections.defaultdict(set), collections.defaultdict(collections.Counter)
    bad = collections.defaultdict(set)
    for name, root in label_of.items():
        for kind, n in kinds.get(name, {}).items():
            wanted[root][kind] += n
    choice = {}
    for root in members:
        ks = [k for k, _ in wanted[root].most_common() if k in SIZE]
        choice[root] = ks + [k for k in ("u32", "u16", "u8") if k not in ks]
    keep = version.V
    order = {}
    for (v, target), table in sorted(everything.items()):
        version.V = v
        data = {s: (a, b) for s, a, b in data_sections(target)[1]}
        for section, a, n, names in blocks(target, table):
            roots = {label_of[x] for x in names}
            base, b = data[section]
            for root in roots:
                where[root].add(target)
                order.setdefault(root, (SECTIONS.index(section), a))
                for kind in choice[root]:
                    if kind not in bad[root] and not fits_type(kind, a, b[a - base:a - base + n]):
                        bad[root].add(kind)
    version.V = keep
    out = []
    for root, names in members.items():
        rank = lambda x: (x not in readable, len(x.split("_")) > (3 if x.startswith("D_L") else 2), -uses[x], x)
        label = min(names, key=rank)
        kind = next(k for k in choice[root] if k not in bad[root])
        files = set().union(*(owners.get(x, {}) for x in names))
        out.append((source_file(label, files, where[root]), order[root], label, kind, sorted(names - {label})))
    out.sort()
    with open(TABLE, "w", newline="\n") as f:
        f.write(TABLE_HEAD)
        for path, _, label, kind, others in sorted(out, key=lambda r: r[2]):
            f.write("%s\t%s\t%s\t%s\n" % (label, kind, path, ",".join(others)))
    write_sources([(p, l, k) for p, _, l, k, _ in out])
    print("%d blocks in %d files" % (len(out), len({r[0] for r in out})))


def write_sources(items):
    """src/data/ again from [(file, label, type)], the blocks in the order given."""
    import shutil
    names = block_names([label for _, label, _ in items])
    shutil.rmtree(SOURCES, ignore_errors=True)
    by_file = collections.OrderedDict()
    for path, label, kind in items:
        by_file.setdefault(path, []).append((label, kind))
    for path, group in by_file.items():
        os.makedirs(os.path.dirname(os.path.join(ROOT, path)), exist_ok=True)
        with open(os.path.join(ROOT, path), "w", newline="\n") as f:
            f.write('#include "common.h"\n\n/* Initialised data (tools/data_in_c.py). The values come from your own disc. */\n')
            for label, kind in group:
                f.write('\n%s %s[] = {\n#include "data_inc/%s.inc"\n};\n' % (kind, names.get(label, label), label))


BLOCK = re.compile(r'^(\w+) (\w+)\[\] = \{\n#include "data_inc/(\w+)\.inc"\n\};\n', re.M)


def source_blocks():
    """{label: (file, type, name, the C text)} of src/data/."""
    out = {}
    for path in sorted(glob.glob(os.path.join(SOURCES, "**", "*.c"), recursive=True)):
        with open(path) as f:
            for m in BLOCK.finditer(f.read()):
                if m.group(3) in out:
                    sys.exit("%s is in two files" % m.group(3))
                out[m.group(3)] = (os.path.relpath(path, ROOT), m.group(1), m.group(2), m.group(0))
    return out


def values(kind, data):
    """The initialiser of a block: numbers that the compiler turns into the same bytes."""
    if kind == "f32":
        words = ["%.9gf" % x if "." in "%.9g" % x or "e" in "%.9g" % x else "%.1ff" % x
                 for x in struct.unpack("<%df" % (len(data) // 4), data)]
        words = [w if x != 0x80000000 else "-0.0f" for w, x in zip(words, struct.unpack("<%dI" % (len(data) // 4), data))]
    else:
        n = SIZE[kind]
        words = ["%d" % x if kind[0] == "s" else "0x%X" % x for x in
                 struct.unpack("<%d%s" % (len(data) // n, {1: "b", 2: "h", 4: "i"}[n] if kind[0] == "s"
                                          else {1: "B", 2: "H", 4: "I"}[n]), data)]
        words = [w if w != "-2147483648" else "0x80000000" for w in words]
    return "".join(", ".join(words[i:i + 12]) + ",\n" for i in range(0, len(words), 12))


def compile_data(text, folder, name):
    """The compiled object of a C text (the game's compiler, then the toolchain's assembler)."""
    env = os.environ.get
    source = os.path.join(folder, name + ".c")
    with open(source, "w") as f:
        f.write(text)
    gcc = os.path.join(env("UYA_TOOLCHAIN"), "bin", "ee-gcc2953.exe")
    run = [env("UYA_RUNNER")] if env("UYA_RUNNER") else []
    stem = source[:-2]
    for cmd in (run + [gcc, "-S", "-I", "include", "-I", os.path.relpath(folder, ROOT), "-O2", "-G0", "-w", "-o",
                       os.path.relpath(stem + ".s", ROOT), os.path.relpath(source, ROOT)],
                [os.path.join(env("UYA_BINUTILS"), "ee-as"), "-EL", "-mips3", "-mcpu=r5900", "-G0", "-o", stem + ".o",
                 stem + ".s"]):
        r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        if r.returncode or not os.path.exists(cmd[cmd.index("-o") + 1] if os.path.isabs(cmd[cmd.index("-o") + 1])
                                              else os.path.join(ROOT, cmd[cmd.index("-o") + 1])):
            raise RuntimeError((r.stdout + r.stderr)[-600:])
    return stem + ".o"


def compiled_blocks(path):
    """{name: bytes} of an object's data."""
    from elftools.elf.elffile import ELFFile
    with open(path, "rb") as f:
        elf = ELFFile(f)
        data = [s.data() if s["sh_type"] != "SHT_NOBITS" else bytes(s["sh_size"]) for s in elf.iter_sections()]
        return {s.name: data[s["st_shndx"]][s["st_value"]:s["st_value"] + s["st_size"]]
                for s in elf.get_section_by_name(".symtab").iter_symbols()
                if s["st_info"]["type"] == "STT_OBJECT" and isinstance(s["st_shndx"], int)}


def verify(target):
    """[(section, size, bytes matched)] of one program, its blocks compiled from src/data/."""
    sources = source_blocks()
    label_of = {}
    for label, _, _, others in rows():
        for name in [label] + others:
            label_of[name] = label
    with open(places_path(target)) as f:
        table = json.load(f)
    secs = {s: (a, b) for s, a, b in data_sections(target)[1]}
    folder = os.path.join(ROOT, "build", version.V, "data", target)
    os.makedirs(os.path.join(folder, "data_inc"), exist_ok=True)
    text, todo, used = ['#include "common.h"\n'], [], set()
    for section, a, n, names in blocks(target, table):
        base, b = secs[section]
        label = next((label_of[x] for x in names if label_of.get(x) in sources and label_of[x] not in used), None)
        if label is None:
            print("%s: %s 0x%08X: no block for %s" % (target, section, a, ",".join(names)))
            continue
        used.add(label)
        _, kind, name, chunk = sources[label]
        with open(os.path.join(folder, "data_inc", label + ".inc"), "w") as f:
            f.write(values(kind, b[a - base:a - base + n]))
        text.append(chunk)
        todo.append((section, a, n, name))
    built = compiled_blocks(compile_data("".join(text), folder, "data"))
    matched = collections.Counter()
    for section, a, n, name in todo:
        base, b = secs[section]
        got = built.get(name)
        if got == b[a - base:a - base + n]:
            matched[section] += n
        else:
            print("%s: %s 0x%08X: %s differs" % (target, section, a, name))
    return target, [(s, len(b), matched[s]) for s, (a, b) in secs.items()]


def one_verify(job):
    version.V, target = job
    return verify(target)


def write_results(results):
    import progress
    old = {(v, target, section): (size, matched) for v, target, section, size, matched in progress.read_data()}
    for target, sections in results:
        for section, size, matched in sections:
            old[(version.V, target, section)] = (size, matched)
    with open(progress.DATA, "w", newline="\n") as f:
        f.write("# Sizes only: tools/data_in_c.py verify compiled the blocks and compared them with the disc.\n"
                "# version\tprogram\tsection\tbytes\tbytes that match\n")
        for (v, target, section), (size, matched) in sorted(
                old.items(), key=lambda r: (VERSIONS.index(r[0][0]), r[0][1], SECTIONS.index(r[0][2]))):
            f.write("%s\t%s\t%s\t%s\t%s\n" % (v, target, section, size, matched))


def rewrite():
    """src/data/ again with the names that include/names/ gives now, in the same files and order."""
    items = [(path, label, kind) for label, (path, kind, _, _) in source_blocks().items()]
    write_sources(items)


def check():
    """The table and src/data/ have the same blocks, types and files, and each block its present name."""
    sources, wrong = source_blocks(), 0
    readable = block_names(sources)
    for label, (path, _, name, _) in sources.items():
        if name != readable.get(label, label):
            wrong += 1
            print("%s: %s is called %s now (python3 tools/data_in_c.py rewrite)" % (path, name, readable.get(label, label)))
    listed = {label: (path, kind) for label, kind, path, _ in rows()}
    for label in sorted(set(listed) | set(sources)):
        if listed.get(label) != (sources.get(label) or (None,))[:2]:
            wrong += 1
            print("%s: the table says %s, src/data/ %s" % (label, listed.get(label), (sources.get(label) or (None,))[:2]))
    print("%d blocks, %d wrong" % (len(listed), wrong))
    return wrong


def main():
    from concurrent.futures import ProcessPoolExecutor
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("command", choices=("places", "split", "rewrite", "verify", "check"))
    ap.add_argument("targets", nargs="*")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count())
    a = ap.parse_args()
    if a.command == "places":
        todo = [t for t in a.targets or programs() if dump_path(t)]
        with ProcessPoolExecutor(a.jobs) as pool:
            for target, n in pool.map(one_place, [(version.V, t) for t in todo]):
                print("%s: %d named blocks" % (target, n), flush=True)
    elif a.command == "split":
        split()
    elif a.command == "rewrite":
        rewrite()
    elif a.command == "check":
        sys.exit(1 if check() else 0)
    elif a.command == "verify":
        todo = [t for t in a.targets or programs() if os.path.exists(places_path(t))]
        with ProcessPoolExecutor(a.jobs) as pool:
            results = []
            for target, sections in pool.map(one_verify, [(version.V, t) for t in todo]):
                results.append((target, sections))
                print("%s: %d of %d bytes match" % (target, sum(x[2] for x in sections), sum(x[1] for x in sections)),
                      flush=True)
        write_results(results)
        total, same = (sum(x[i] for _, sections in results for x in sections) for i in (1, 2))
        print("%s: %d of %d bytes match" % (version.V, same, total))
        sys.exit(0 if total == same else 1)


if __name__ == "__main__":
    main()
