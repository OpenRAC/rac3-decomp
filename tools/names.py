#!/usr/bin/env python3
"""names.py: readable names for the address-named symbols (docs/contributing/names.md).

    python3 tools/names.py header                 # generate include/names/ from both tables
    python3 tools/names.py apply-defs             # definitions only
    python3 tools/names.py apply                  # definitions, uses and comments
    python3 tools/names.py apply-suffixes         # short keys, suffixed labels and typed aliases
    python3 tools/names.py rename                 # changed or retired names (uses the old headers)
    python3 tools/names.py left                   # remaining PAL address spellings as TSV
    python3 tools/names.py check                  # validate tables, headers and NTSC-U names
    python3 tools/names.py func_L01_004EE4E0      # look a symbol or a name up
    python3 tools/names.py hero_update
    python3 tools/names.py --source-map          # TSV for source readers on both discs

Only PAL mp_core has real linker names (tools/rename.py). Elsewhere the C
preprocessor maps reliable names back to address keys in each source file.
"""
from collections import Counter, defaultdict
import os
import re
import sys

import name_parts
import srcnames

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, "config", "names.tsv")
COLUMNS = ["symbol", "name", "tier", "source", "evidence", "alternatives", "program", "spellings"]
TIERS = ("recovered", "descriptive", "candidate")
RELIABLE = ("recovered", "descriptive")
SYMBOL = re.compile(r"^(func|D)_(L\d\d_)?[0-9A-F]{8}$")
IDENT = re.compile(r"^[A-Za-z_]\w*$")


def read_table(path=TABLE):
    rows = []
    with open(path) as f:
        for line in f:
            if line.startswith("#") or not line.strip():
                continue
            cols = line.rstrip("\n").split("\t")
            cols += [""] * (len(COLUMNS) - len(cols))
            rows.append(dict(zip(COLUMNS, cols)))
    return rows


def known_symbols():
    """Function symbols the tables know: the level catalogue's names and the core programs'."""
    known = set()
    with open(os.path.join(ROOT, "config", "levels", "functions.tsv")) as f:
        for line in f:
            if not line.startswith("#"):
                known.add(line.split("\t", 1)[0])
    with open(os.path.join(ROOT, "config", "inventory.tsv")) as f:
        for line in f:
            if not line.startswith("#"):
                cols = line.split("\t")
                known.add("func_" + cols[2])
    return known


def check(rows):
    errors = []
    known = known_symbols()
    seen_sym, seen_name = {}, {}
    programs = {(p, "func_" + addr) for p, _, addr, *_ in name_parts.fields("inventory.tsv")}
    for r in rows:
        s, n = r["symbol"], r["name"]
        if not SYMBOL.match(s):
            errors.append("%s: not an address name" % s)
        if s.startswith("func_") and s not in known:
            errors.append("%s: no such function in config/levels/functions.tsv or config/inventory.tsv" % s)
        if not IDENT.match(n) or SYMBOL.match(n):
            errors.append("%s: name %r is not a readable C identifier" % (s, n))
        if r["tier"] not in TIERS:
            errors.append("%s: tier %r is not one of %s" % (s, r["tier"], ", ".join(TIERS)))
        if not r["source"]:
            errors.append("%s: no source (docs/contributing/names.md, Sources)" % s)
        if not r["evidence"]:
            errors.append("%s: no evidence" % s)
        if r["program"]:
            if r["program"] not in ("mp_core", "frontbin", "boot_elf"):
                errors.append("%s: unknown source program %s" % (s, r["program"]))
            elif r["program"] != "mp_core" and (r["program"], s) not in programs:
                errors.append(f"{s}: no such function in {r['program']}")
            if "_L" in s:
                errors.append("%s: level name in core program" % s)
        if r["spellings"]:
            if r["program"] != "mp_core":
                errors.append("%s: spellings require mp_core" % s)
            for old in r["spellings"].split(","):
                m = re.fullmatch(r"(D|func)_([0-9A-F]{5,8})(?:_\w+)?", old)
                if not m or "%s_%08X" % (m[1], int(m[2], 16)) != s:
                    errors.append("%s: invalid spelling %s" % (s, old))
        if (r["program"], s) in seen_sym:
            errors.append("%s: two rows" % s)
        seen_sym[r["program"], s] = r
        if r["tier"] in RELIABLE:
            scope = s[:5] if s.startswith("D_L") else r["program"]
            if (scope, n) in seen_name:
                errors.append("%s: name %s is also %s's" % (s, n, seen_name[scope, n]))
            seen_name[scope, n] = s
    import symbols
    spellings = set()
    identifiers = set()
    for program, old, new in symbols.bindings(rows):
        if (program, old) in spellings or new in identifiers:
            errors.append("%s: duplicate spelling %s or identifier %s" % (program, old, new))
        spellings.add((program, old))
        identifiers.add(new)
    if spellings:
        import rename
        try:
            mapping = rename.mapping_for(rows)
            stale = rename.changes(mapping, mapping)
            for path in stale:
                errors.append("%s: stale identifiers (tools/rename.py --write)" % path.relative_to(rename.ROOT))
        except ValueError as exc:
            errors.append(str(exc))
    try:
        parts, _ = name_parts.plan(rows, source_labels())
        errors.extend(name_parts.header_errors(parts))
    except (OSError, ValueError) as exc:
        errors.append(str(exc))
    return errors


def source_labels():
    """Extra reference names for native blocks and program-specific data."""
    import csv
    table = os.path.join(ROOT, "config", "source_names.tsv")
    found, used = {}, set()
    with open(table) as f:
        for row in csv.DictReader(f, delimiter="\t"):
            program, key, name = row["program"], row["symbol"], row["name"]
            if not re.fullmatch(r"(?:us/)?(?:boot_elf|frontbin|levels|i5bootn|mp_core)|levels/mp_core", program):
                raise ValueError(f"{key}: use a source program such as us/levels")
            if not re.fullmatch(r"(?:D|func)_(?:U_)?(?:L\d\d_)?[0-9A-F]{5,8}(?:_\w+)?|ref_\w+", key):
                raise ValueError(f"{key}: use an address key or a ref_ data identifier")
            if not IDENT.fullmatch(name) or not row["evidence"].strip():
                raise ValueError(f"{key}: give a C identifier and evidence")
            level = key[:5] if key.startswith("D_L") else ""
            if (program, key) in found or (program, level, name) in used:
                raise ValueError(f"{program}: duplicate reference {key} or {name}")
            found[program, key] = row
            used.add((program, level, name))
    return found


def source_map(rows):
    """Yield original and current paths, markers and lookup names for external readers."""
    import csv
    from pathlib import Path
    import symbols
    import version_map
    root = Path(ROOT)
    with (root / "config/file_names.tsv").open() as f:
        paths = {r["new_path"]: r["old_path"] for r in csv.DictReader(f, delimiter="\t")}
    labels = source_labels()
    pal = {(r["program"], r["symbol"]): r for r in rows}
    scoped = name_parts.scoped_names(rows, labels)
    pairs = {}
    for r in version_map.Map().rows:
        if r["status"] == "differs" and r["pal"] != "-":
            pairs.setdefault((r["program"], r["us"]), set()).add(r["pal"])
    for path in sorted((root / "src").rglob("*.c")):
        rel = path.relative_to(root).as_posix()
        native = rel.startswith("src/us/")
        program = rel.split("/")[1 + native]
        scope = ("us/" if native else "") + program
        # Some original files repeat an opening marker on consecutive lines.
        for identifier in dict.fromkeys(srcnames.OWNER.findall(path.read_text(errors="replace"))):
            key = symbols.key(identifier) if scope == "mp_core" else identifier
            refs = pairs.get((program, version_map.us_name(key)), set()) if native else {key}
            ref = next(iter(refs)) if len(refs) == 1 else ""
            name = scoped[program].get(ref, "")
            if program == "mp_core":
                name = pal.get((program, ref), {}).get("name", "")
            elif not name:
                record = pal.get((program, ref)) or pal.get(("", ref))
                if record and program in name_parts.pal_scopes(record):
                    name = record["name"]
            if (scope, key) in labels:
                name = labels[scope, key]["name"]
            yield (scope, key, identifier, name, ref, paths.get(rel, rel), rel)


def left():
    """Count exact PAL C spellings, excluding mp_core and what `apply` never
    rewrites: comments, literals and the arguments the assembler macros stringify."""
    import symbols
    root = name_parts.ROOT
    places = {}
    front = set()
    for row in name_parts.fields("levels/functions.tsv"):
        if row[1] == "frontbin":
            front.add(row[0])
        if len(row) >= 7:
            for place in row[6].split(","):
                level, address = place.split(":")
                places[f"func_L{level}_{address}"] = row[0]
    mp = name_parts.multiplayer_functions(name_parts.placements())
    definitions, programs = {}, {}
    uses = defaultdict(Counter)
    for scope, path in name_parts.sources():
        if scope.startswith("us/"):
            continue
        rel = path.relative_to(root).as_posix()
        text = path.read_text()
        for owner in srcnames.OWNER.findall(text):
            definitions[scope, owner] = rel
        programs[rel] = name_parts.resident(text, mp) if scope == "levels" else scope
        for m in srcnames.ADDRESS.finditer(srcnames.PROTECTED.sub(" ", text)):
            uses[m[0]][rel] += 1
    # mp_core definitions can be useful to a level caller. Its code does
    # not contribute to the counts.
    for path in sorted((root / "src/mp_core").rglob("*.c")):
        for owner in srcnames.OWNER.findall(path.read_text()):
            definitions["mp_core", symbols.key(owner)] = path.relative_to(root).as_posix()

    for word, files in sorted(uses.items(), key=lambda pair: (-sum(pair[1].values()), pair[0])):
        callers = sorted(files, key=lambda path: (-files[path], path))
        where = callers[0]
        if word.startswith("func_"):
            key = srcnames.padded(srcnames.ADDRESS.fullmatch(word)[1])
            for caller in callers:
                scope = programs[caller]
                if key.startswith("func_L"):
                    key = places.get(key, key)
                    scope = "frontbin" if key in front else "levels"
                elif scope in (name_parts.STORY, name_parts.MULTIPLAYER):
                    scope = "frontbin" if key in front else scope.split("/")[1]
                if (scope, key) in definitions:
                    where = definitions[scope, key]
                    break
        yield word, sum(files.values()), len(files), where


def main(argv):
    if not argv:
        sys.exit(__doc__)
    if argv[0] == "left":
        print("symbol\tuses\tfiles\tfile")
        for row in left():
            print(*row, sep="\t")
        return 0
    rows = read_table()
    if argv[0] == "--source-map":
        print("program\tkey\tidentifier\tname\tpal\told_path\tnew_path")
        for entry in source_map(rows):
            print("\t".join(entry))
    elif argv[0] in ("header", "apply", "apply-defs", "apply-suffixes", "rename"):
        try:
            name_parts.run(argv[0], rows, source_labels())
        except (OSError, ValueError) as exc:
            sys.exit(str(exc))
    elif argv[0] == "check":
        errors = check(rows) + name_parts.foreign_names()
        for e in errors:
            print("error: " + e)
        print("%d rows, %s" % (len(rows), "%d error(s)" % len(errors) if errors else "OK"))
        return 1 if errors else 0
    else:
        rows.extend(dict.fromkeys(COLUMNS, "") | row for row in source_labels().values())
        for key in argv:
            hits = [r for r in rows if key in (r["symbol"], r["name"]) or key in r["spellings"].split(",") or key in r["alternatives"].split(",")]
            for r in hits:
                print("\t".join(r[c] for c in COLUMNS))
            if not hits:
                print("%s: not in config/names.tsv" % key)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
