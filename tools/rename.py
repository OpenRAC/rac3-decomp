#!/usr/bin/env python3
"""Apply config/names.tsv to mp_core or export an address-spelled source overlay.

    python3 tools/rename.py --check
    python3 tools/rename.py --write [--from-table OLD.tsv]
    python3 tools/rename.py --address-view build/port

The address view is for external source readers. Neither build compiles it.
"""
import argparse
from pathlib import Path
import re
import sys

import names
import name_parts
import srcnames
import symbols

ROOT = Path(names.ROOT)
PROGRAM = "mp_core"
# Skip ordinary comments, literal data, and member names on both sides of a
# round trip. Assembler templates / labels and the owner markers name symbols.
TOKEN = re.compile(r'''/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|'''
                   r'''[A-Za-z_]\w*|->|\S''', re.S)
MARKER = re.compile(r"/\* localdecomp:(start|end) (\w+) \*/")
KEYWORDS = set("""auto break case char const continue default do double else enum extern float for
goto if inline int long register restrict return short signed sizeof static struct switch typedef
union unsigned void volatile while asm""".split())


def rewrite(text, mapping):
    """Return rewritten C and identifiers in the ordinary namespace before substitution."""
    chunks, pos, seen = [], 0, set()
    prev = prev2 = ""
    braces = []
    asm = False
    for m in TOKEN.finditer(text):
        word = m[0]
        new = word
        if word.startswith(("/*", "//")):
            if MARKER.fullmatch(word):
                new = symbols.translate(word, mapping)
            else:
                continue
        else:
            if word == "{":
                braces.append(prev in ("struct", "union") or prev2 in ("struct", "union"))
            elif word == "}" and braces:
                braces.pop()
            if word in ("__asm__", "__asm", "asm"):
                asm = True
            elif word == ";":
                asm = False
            if word.startswith('"') and asm:
                seen.update(symbols.WORD.findall(word))
                new = symbols.translate(word, mapping)
            elif (word[0].isalpha() or word[0] == "_") and not any(braces) and prev not in (".", "->"):
                seen.add(word)
                new = mapping.get(word, word)
            prev2, prev = prev, word
        if word != new:
            chunks.extend((text[pos:m.start()], new))
            pos = m.end()
    chunks.append(text[pos:])
    return "".join(chunks), seen


def files():
    yield from sorted((ROOT / "src/mp_core").rglob("*.c"))
    yield from sorted((ROOT / "include/structs").glob("mp*.h"))
    yield from sorted((ROOT / "tests").glob("mp_*.c"))
    for base in ("symbol_addrs", "symbol_addrs_resolved", "undefined_funcs_auto", "undefined_syms_auto",
                 "divs_nops", "sq_ra_funcs", "localdecomp_flags"):
        yield ROOT / ("config/mp_core/%s.txt" % base)


def mapping_for(rows):
    return {old: new for program, old, new in symbols.bindings(rows) if program == PROGRAM}


def changes(mapping, expected=None):
    """Validate all inputs before writing any file, including headers and host tests."""
    import srcfiles
    changed, seen, source, owners = {}, set(), set(), set()
    for path in files():
        text = path.read_text()
        if path.suffix == ".txt":
            new = symbols.translate(text, mapping)
        else:
            new, used = rewrite(text, mapping)
            seen.update(used)
            if expected and path.is_relative_to(ROOT / "src"):
                source.update(mapping.get(w, w) for w in used)
                for m in srcfiles.BLOCK_RE.finditer(new):
                    owners.add(m[2] or m[4])
        if new != text:
            changed[path] = new
    conflicts = {mapping[k] for k in seen & mapping.keys()} & (seen | KEYWORDS)
    if conflicts:
        raise ValueError("identifier collision: " + ", ".join(sorted(conflicts)))
    if expected:
        for old, new in expected.items():
            if new in KEYWORDS:
                raise ValueError("%s: reserved identifier %s" % (old, new))
            if symbols.FUNCTION.fullmatch(old):
                if new not in owners:
                    raise ValueError("%s: no localdecomp block or assembly marker for %s" % (old, new))
            elif new not in source:
                raise ValueError("%s: no mp_core source reference to %s (use --from-table for a rename)" % (old, new))
    return changed


def local_changes(text, rows, root=ROOT):
    """Apply file-local type names and unambiguous fields without editing literals."""
    edits, members, shared = {}, {}, {}
    words = {m[0] for m in TOKEN.finditer(text) if names.IDENT.fullmatch(m[0])}
    for row in rows:
        key, new, header = row["old"], row["new"], row["header"]
        owner, _, member = key.partition(".")
        old = member or owner
        mapping = members if member else edits
        if not names.IDENT.fullmatch(new) or new in KEYWORDS or not row["evidence"].strip():
            raise ValueError(f"{key}: give a valid identifier and evidence")
        if old not in words and new in words and not header:
            continue
        if header and old not in words and f'#include "{header}"' in text:
            continue
        if new in words or new in edits.values() or new in members.values() or old in mapping:
            raise ValueError(f"{key}: choose a distinct identifier for {new}")
        if re.search(r"(?m)^\s*#.*\b" + re.escape(old) + r"\b", text):
            raise ValueError(f"{key}: review macro references first")
        if header:
            if member or not re.fullmatch(r"structs/[a-z0-9_]+\.h", header):
                raise ValueError(f"{key}: use a shared structs header for a typedef")
            include = f'#include "{header}"'
            if include in text and old not in words:
                continue
            source = (root / "include" / header).read_text()
            decl = source[source.index("typedef "):source.rindex("#endif")].strip()
            original = re.sub(r"\b" + new + r"\b", old, decl)
            if text.count(original) != 1:
                raise ValueError(f"{key}: layout differs from {header}, keep this type local")
            shared[original] = include
        elif not re.search(r"\b(?:struct|enum|union)\s+" + re.escape(owner) + r"\b|"
                           r"\btypedef\b(?:[^;{}]|\{[^{}]*\})*?\b" + re.escape(owner) + r"\s*;", text):
            raise ValueError(f"{owner}: specify a type declared in this file")
        if member:
            bodies = re.findall(r"\b(?:struct|union)\s*(\w*)\s*\{([^{}]*)\}\s*(\w*)", text)
            owners = [(tag, alias) for tag, body, alias in bodies if re.search(r"\b"+re.escape(old)+r"\b", body)]
            if len(owners) != 1 or owner not in owners[0] or text.count(old) == 0:
                raise ValueError(f"{key}: ambiguous field, keep the original spelling")
            # A field may also be used as a local or in a header. Refuse
            # ambiguous uses instead of changing every token with that name.
            if any(re.search(r"\b" + re.escape(old) + r"\b", p.read_text(errors="ignore"))
                   for p in (root / "include").rglob("*.h")):
                raise ValueError(f"{key}: field also appears in a header, keep it local")
        mapping[old] = new
    for original, include in shared.items():
        text = text.replace(original, include)
    def replace(m):
        word = m[0]
        if word in members:
            if not re.search(r"(?:\.|->)\s*$", text[:m.start()]) and not re.match(r"\s*(?:;|\[)", text[m.end():]):
                raise ValueError(f"{word}: ambiguous member use, omit the field rename")
            return members[word]
        return edits.get(word, word)
    return TOKEN.sub(replace, text)


def type_changes(root=ROOT):
    import csv
    table = root / "config/type_names.tsv"
    if not table.exists():
        return {}
    files = {}
    with table.open() as f:
        for row in csv.DictReader(f, delimiter="\t"):
            path = root / row["file"]
            if not path.resolve().is_relative_to(root / "src") or path.suffix != ".c":
                raise ValueError(f"{path}: expected a source file")
            files.setdefault(path, []).append(row)
    changed = {}
    for path, rows in files.items():
        text = path.read_text()
        try:
            new = local_changes(text, rows, root)
        except ValueError as exc:
            raise ValueError(f"{path}: {exc}") from exc
        if new != text:
            changed[path] = new
    return changed


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--write", action="store_true")
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--address-view", type=Path, metavar="DIRECTORY")
    parser.add_argument("--from-table", type=Path, help="previous names.tsv when changing a spelling or tier")
    args = parser.parse_args()
    expected = mapping_for(names.read_table())
    mapping = expected.copy()
    if args.address_view:
        if args.address_view.resolve() == ROOT or args.from_table:
            parser.error("export to a separate directory using the current table")
        mapping = {new: old for old, new in mapping.items()}
    if args.from_table:
        for old, real in mapping_for(names.read_table(args.from_table)).items():
            if mapping.get(old) != real:
                mapping[real] = mapping.get(old, old)
    try:
        changed = changes(mapping, None if args.address_view else expected)
        if args.address_view:
            for _, path in name_parts.sources():
                text = path.read_text()
                if '"names/' in text:
                    changed[path] = srcnames.canon(text)
        else:
            local = type_changes()
            if local.keys() & changed.keys():
                raise ValueError("apply mp_core identifiers before local types in the same file")
            changed.update(local)
    except ValueError as exc:
        sys.exit(str(exc))
    if args.check:
        for path in changed:
            print("%s: stale identifiers" % path.relative_to(ROOT))
        return int(bool(changed))
    for path, text in changed.items():
        if args.address_view:
            path = args.address_view / path.relative_to(ROOT)
            if path.exists() or path.is_symlink() or not path.resolve().is_relative_to(args.address_view.resolve()):
                parser.error("export requires a fresh output directory: %s" % path)
            path.parent.mkdir(parents=True, exist_ok=True)
        with path.open("w", newline="\n") as f:
            f.write(text)
    print("%d files written" % len(changed))
    return 0


if __name__ == "__main__":
    sys.exit(main())
