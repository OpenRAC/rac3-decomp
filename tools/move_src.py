#!/usr/bin/env python3
"""Apply config/file_names.tsv with --layout [--reverse] [--dry-run].
Move an mp_core source or combine consecutive sources in link order.

    python3 tools/move_src.py --dry-run OLD NEW
    python3 tools/move_src.py --plan moves.tsv
    python3 tools/move_src.py --check

A TSV has new_path, first_file, last_file and flags_line columns. The last two
are optional for renames. Merges are a starting point for reviewing declarations
and testing both builds. Run tools/carry_us.sh to verify and regenerate the map
and reports. Source hashes must come from the checked carry.
"""
import argparse
import csv
from pathlib import Path
import re

import split_text
import srcfiles as sf
import targets
import unit_aliases

ROOT = Path(sf.ROOT)
TARGET = targets.MP_CORE
PREFIX = "src/mp_core/"
SOURCE = re.compile(r"src/mp_core/(?:[\w-]+/)?[\w-]+\.c")
PATH = re.compile(r"(?<![\w-])src/mp_core/[\w./-]+\.c\b")
SHORT = re.compile(r"(?<![\w/.-])[0-9A-F]{6}\.c\b")


def tables(root):
    files = sf.read_file_list(root / TARGET.files)
    parts = {}
    for line in (root / TARGET.parts).read_text().splitlines():
        if line and not line.startswith("#"):
            address, flags = line.split(None, 1)
            start = int(address, 16)
            if start in parts:
                raise ValueError(f"duplicate flag line at {address}")
            parts[start] = flags
    if list(parts) != [a for _, a in files] or sorted(parts) != list(parts):
        raise ValueError("expected one flag line per source in link order")
    paths = {rel for rel, _ in files}
    actual = {p.relative_to(root).as_posix() for p in (root / PREFIX).rglob("*.c")}
    if paths != actual or len(paths) != len(files):
        raise ValueError(f"check {TARGET.files} for duplicate or missing paths: {sorted(paths ^ actual)}")
    return files, parts


def check(root):
    files, _ = tables(root)
    aliases = unit_aliases.read(root / "config/unit_aliases.tsv")
    if {rel for rel in aliases if rel.startswith(PREFIX)} - dict(files).keys():
        raise ValueError("unit alias points to a missing source")
    for i, (rel, start) in enumerate(files):
        group = aliases.get(rel)
        if group:
            section = TARGET.unit_for(start)
            stop = min(section.end, files[i + 1][1]) if i + 1 < len(files) else section.end
            if group[0][0] != start or group[-1][0] >= stop:
                raise ValueError(f"{rel}: alias outside its address range")
    return len(files)


def ranges(root, requests, files, parts):
    """Validate the entire batch before writing. A merge can keep a member's path."""
    paths = [p for p, _ in files]
    used, destinations = set(), set()
    for row in requests:
        first = row["first_file"]
        last = row.get("last_file") or first
        dest = row["new_path"]
        i, j = paths.index(first), paths.index(last)
        if j < i or TARGET.unit_for(files[i][1]) is not TARGET.unit_for(files[j][1]):
            raise ValueError(f"{first}..{last}: reversed or crosses sections")
        group = files[i:j + 1]
        members = set(paths[i:j + 1])
        if not SOURCE.fullmatch(dest) or not (root / dest).resolve().is_relative_to((root / PREFIX).resolve()):
            raise ValueError(f"invalid mp_core destination: {dest}")
        if members & used or dest.casefold() in destinations:
            raise ValueError(f"overlapping moves at {dest}")
        if dest not in members and ((root / dest).exists() or (root / dest).is_symlink()):
            raise ValueError(f"{dest} exists already")
        used.update(members)
        destinations.add(dest.casefold())
        choices = {parts[a] for _, a in group}
        flags = row.get("flags_line") or (parts[files[i][1]] if len(choices) == 1 else None)
        if flags not in choices:
            raise ValueError(f"{dest}: select a member's complete flags line")
        if i != j or dest != first:
            yield dest, group, flags


def merged_source(sources):
    """Combine the original blocks (including padding, remnants and assembly).
    The first prelude and any additional includes precede the regenerated section."""
    headers, bodies = [], []
    for text in sources:
        head, sep, rest = text.partition(sf.EXT_BEGIN)
        if not sep or sf.EXT_END not in rest:
            raise ValueError("expected a split_text declarations section")
        for line in head.rstrip().splitlines():
            if line.startswith("#include ") and line in headers:
                continue
            headers.append(line)
        bodies.append(rest.split(sf.EXT_END, 1)[1].strip("\n"))
    return ("\n".join(headers) + "\n\n" + sf.EXT_BEGIN + "\n" + sf.EXT_END +
            "\n\n" + "\n\n".join(bodies) + "\n")


def references(name, text, moves):
    def rewrite(line):
        return PATH.sub(lambda m: moves.get(m[0], m[0]), line)

    if name in ("config/names.tsv", "docs/build/build-fidelity.md"):
        # Evidence includes short filenames. Scope these to multiplayer only,
        # as addresses overlap with the boot executable.
        lines = []
        for line in text.splitlines(keepends=True):
            cols = line.split("\t")
            if name.endswith(".md") or (len(cols) >= 7 and cols[6].strip() == "mp_core"):
                line = SHORT.sub(lambda m: moves.get(PREFIX + m[0], m[0]), line)
            lines.append(line)
        text = "".join(lines)
    text = rewrite(text)
    if name.startswith("tests/mp_") and name.endswith(".c"):
        seen, lines = set(), []
        for line in text.splitlines(keepends=True):
            if line.startswith('#include "src/mp_core/'):
                if line in seen:
                    continue
                seen.add(line)
            lines.append(line)
        text = "".join(lines)
    if name == "config/fakematch.tsv":
        lines = text.splitlines(keepends=True)
        text = "".join([l for l in lines if l.startswith("#")] +
                       sorted(l for l in lines if not l.startswith("#")))
    return text


def source_references(root, moves, edits):
    """Follow references in the moved bodies as well as their PAL and US callers."""
    for dest in list(edits):
        if dest.startswith(PREFIX):
            edits[dest] = references(dest, edits[dest], moves)
    for folder in (PREFIX, "src/us/mp_core"):
        for path in (root / folder).rglob("*.c"):
            rel = path.relative_to(root).as_posix()
            if rel in moves or rel in edits:
                continue
            text = path.read_text()
            updated = references(rel, text, moves)
            if updated != text:
                edits[rel] = updated


def apply(root, requests, dry_run=False):
    files, parts = tables(root)
    batches = list(ranges(root, requests, files, parts))
    moves = {p: dest for dest, group, _ in batches for p, _ in group}
    if not moves:
        return
    aliases = unit_aliases.read(root / "config/unit_aliases.tsv")
    edits, starts, modes = {}, {}, {}
    merged = False
    for dest, group, flags in batches:
        print(f"{group[0][0]}..{group[-1][0]} -> {dest}")
        starts[group[0][1]] = dest
        parts[group[0][1]] = flags
        history = []
        for rel, a in group:
            original = unit_aliases.name({}, TARGET, TARGET.unit_for(a), rel, a)
            history.extend(aliases.pop(rel, [(a, original)]))
        aliases[dest] = history
        sources = [(root / p).read_text() for p, _ in group]
        merged |= len(group) > 1
        edits[dest] = merged_source(sources) if len(group) > 1 else sources[0]
        if len(group) == 1:
            modes[dest] = (root / group[0][0]).stat().st_mode & 0o777
    source_references(root, moves, edits)
    files = [(starts.get(a, p), a) for p, a in files if p not in moves or a in starts]
    edits[TARGET.files] = ("# PAL multiplayer executable in link order.\n" +
                           "".join(f"{p} {a:08X}\n" for p, a in files))
    edits[TARGET.parts] = ("# One compiler and flag set for each source file.\n" +
                           "".join(f"0x{a:08X}    {parts[a]}\n" for _, a in files))
    edits["config/unit_aliases.tsv"] = unit_aliases.render(aliases)
    for pattern in ("*.md", "docs/**/*.md", "tests/*.c", "tests/*.py", "tools/**/*.py",
                    "config/names.tsv", "config/fakematch.tsv", "nonmatching/README.md",
                    "Makefile", "include/**/*.h"):
        for path in root.glob(pattern):
            rel = path.relative_to(root).as_posix()
            text = path.read_text()
            updated = references(rel, text, moves)
            if updated != text:
                edits[rel] = updated
    if dry_run:
        return
    for rel, text in edits.items():
        path = root / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(text.encode())
        if rel in modes:
            path.chmod(modes[rel])
    for rel in moves.keys() - edits.keys():
        (root / rel).unlink()
    if merged:
        split_text.refresh(files, str(root))
    check(root)


# Keep the old path as well as the key. Two executables can own the same
# address and some native units implement a different cut of the PAL code.
LAYOUT = "config/file_names.tsv"
REF = re.compile(r"(?<![\w/-])src/[\w./-]+\.c\b")


def prefix(path):
    parts = path.split("/")
    if parts[0] != "src" or not re.fullmatch(r"src/(?:[\w-]+/)+[\w-]+\.c", path):
        raise ValueError(f"invalid source path {path}")
    native = parts[1] == "us"
    program = parts[1 + native]
    if program not in targets.EXECUTABLES and program != "levels":
        raise ValueError(f"unknown program in {path}")
    depth = 2 + native + (not native and program in ("levels", "boot_elf"))
    return "/".join(parts[:depth]) + "/"


def layout_moves(root, table, reverse=False):
    moves, seen, keys = {}, set(), set()
    for row in csv.DictReader(table, delimiter="\t"):
        key, old, new = (row[k] for k in ("key", "old_path", "new_path"))
        if prefix(old) != prefix(new) or not re.fullmatch(r"(?:[a-z0-9_]+/)*[a-z0-9_]+\.c",
                                                          new[len(prefix(new)):]):
            raise ValueError(f"{old}: keep the program and section, use snake_case for {new}")
        for path in (old, new):
            if (root / path).resolve() != root.resolve() / path:
                raise ValueError(f"unexpected symlink at {path}")
        if new.casefold() in seen or old in keys:
            raise ValueError(f"duplicate path in {old} -> {new}")
        seen.add(new.casefold())
        keys.add(old)
        src, dst = (new, old) if reverse else (old, new)
        if (root / src).is_file() == (root / dst).exists():
            raise ValueError(f"{key}: expected exactly one of {old} and {new}, check upstream moves")
        current = src if (root / src).is_file() else dst
        if not re.fullmatch(r"func_(?:U_)?(?:L\d\d_)?[A-F0-9]{8}", key):
            raise ValueError(f"{old}: use the function address key")
        first = re.search(r'localdecomp:start (func_\w+)|^\w+\("[^"]+",\s*(func_\w+)\);',
                          (root / current).read_text(errors="replace"), re.M)
        if not first or key not in first.groups():
            raise ValueError(f"{current}: check first function {key}")
        if current == src:
            moves[src] = dst
    existing = {p.relative_to(root).as_posix().casefold() for p in (root / "src").rglob("*.c")}
    for dst in moves.values():
        if dst.casefold() in existing:
            raise ValueError(f"{dst} already exists, choose a distinct name")
    return moves


def layout(root, table, reverse=False, dry_run=False, check_only=False):
    moves = layout_moves(root, table, reverse)
    print(f"{len(moves)} pending source moves")
    aliases = unit_aliases.read(root / "config/unit_aliases.tsv")
    for program, target in targets.EXECUTABLES.items():
        if program == "mp_core":
            continue
        for rel, start in sf.read_file_list(root / target.files):
            if rel in moves:
                dest = moves[rel]
                if reverse:
                    aliases.pop(rel, None)
                else:
                    section = target.unit_for(start)
                    aliases[dest] = aliases.pop(rel, [(start, unit_aliases.name({}, target, section, rel, start))])
            elif rel in aliases and aliases[rel][0][0] != start:
                raise ValueError(f"{rel}: wrong unit start")
    if check_only and moves:
        raise ValueError("run tools/move_src.py --layout to apply file_names.tsv")
    if not moves:
        return
    edits = {"config/unit_aliases.tsv": unit_aliases.render(aliases)}
    for pattern in ("*.md", "Makefile", "config/**/*.txt", "config/**/*.tsv", "tools/**/*.py",
                    "tests/*.py", "tests/*.c", "docs/**/*.md", "nonmatching/README.md",
                    "include/**/*.h", ".github/**/*.md"):
        for path in root.glob(pattern):
            rel = path.relative_to(root).as_posix()
            if rel in (LAYOUT, "config/unit_aliases.tsv", "config/type_names.tsv"):
                continue
            text = path.read_text()
            updated = REF.sub(lambda m: moves.get(m[0], m[0]), text)
            if updated != text:
                if rel == "config/fakematch.tsv":
                    lines = updated.splitlines(True)
                    updated = "".join([s for s in lines if s.startswith("#")] +
                                      sorted(s for s in lines if not s.startswith("#")))
                edits[rel] = updated
    for src, dst in moves.items():
        if dry_run:
            print(f"{src} -> {dst}")
        else:
            (root / dst).parent.mkdir(parents=True, exist_ok=True)
            (root / src).rename(root / dst)
    if not dry_run:
        for rel, text in edits.items():
            (root / rel).write_bytes(text.encode())


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("paths", nargs="*")
    parser.add_argument("--plan", type=Path)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--layout", action="store_true")
    parser.add_argument("--reverse", action="store_true")
    args = parser.parse_args()
    try:
        if args.layout or args.reverse or (args.check and (ROOT / LAYOUT).exists()):
            with (ROOT / LAYOUT).open() as table:
                layout(ROOT, table, args.reverse, args.dry_run, args.check)
            if not args.check:
                return
        if args.check:
            print(f"{check(ROOT)} mp_core sources in link order")
        elif args.plan and not args.paths:
            with args.plan.open() as table:
                apply(ROOT, csv.DictReader(table, delimiter="\t"), args.dry_run)
        elif len(args.paths) == 2 and not args.plan:
            apply(ROOT, [{"first_file": args.paths[0], "new_path": args.paths[1]}], args.dry_run)
        else:
            parser.error("give OLD NEW, --plan TSV or --check")
    except (ValueError, KeyError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
