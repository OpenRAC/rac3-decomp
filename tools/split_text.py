#!/usr/bin/env python3
"""Split the old single src/text.c into one C file per source file, or refresh
the cross-file declarations of the files that already exist.

  python tools/split_text.py --from src/text.c --boundaries config/frontbin/src_files.txt
      Cut text.c at the start addresses listed in config/frontbin/src_files.txt and
      write each file. Used once for the migration (and again if text.c-based
      branches have to be carried over).

  python tools/split_text.py --refresh
      Recompute the "declarations from other files" section at the top of
      every file in config/frontbin/src_files.txt. Run it after adding a prototype or
      extern that a later file relies on; the build and pr_check.py report
      when it is stale.

Each file gets only the declarations its own blocks use: every statement from
an earlier file (in link order) that declares a name the file uses before
declaring it itself, plus,
transitively, what those statements mention (a typedef's struct, a macro's
expansion). Preprocessor lines keep their order; identical C statements are
written once. A file never sees declarations from later files, the same rule
the single text.c had.
"""
import argparse
import csv
from functools import lru_cache
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import memo  # noqa: E402
import srcfiles as sf  # noqa: E402
import srcnames

HEADER = '#include "common.h"\n'


def write_keeping_newlines(path, text, default_nl="\n"):
    """Write `text` (LF) with the line endings the file already has (CRLF on
    a Windows checkout), or `default_nl` for a new file."""
    nl = default_nl
    if os.path.exists(path):
        nl = "\r\n" if b"\r\n" in open(path, "rb").read() else "\n"
    with open(path, "w", newline="") as f:
        f.write(text.replace("\r\n", "\n").replace("\n", nl))


def norm(s):
    return re.sub(r"\s+", " ", s).strip()


@lru_cache(None)
def header_names(header):
    """Names that one header of include/structs/ declares."""
    names = set()
    path = os.path.join(sf.ROOT, "include", header)
    if not os.path.exists(path):
        return names
    with open(path) as f:
        text = f.read()
    for inner in re.findall(r'^#include "(structs/\w+\.h)"', text, re.M):
        names |= header_names(inner)
    for stmt in sf.declaration_statements(text):
        if stmt.startswith(("typedef ", "struct ", "enum ", "union ")):
            names |= sf.declared_names(stmt)
    return names


def header_types(prelude):
    """Names a file has already: the types of its layout headers and what it declares above its
    first function, outside the generated section. Don't pull a second copy out of an earlier file."""
    text = prelude or ""
    provided = set()
    for header in re.findall(r'^#include "(structs/\w+\.h)"', text, re.M):
        provided |= header_names(header)
    if sf.EXT_BEGIN in text and sf.EXT_END in text:
        own = text.split(sf.EXT_END, 1)[1]
        for stmt in sf.declaration_statements(srcnames.canon(text.split(sf.EXT_BEGIN, 1)[0] + own)):
            provided |= sf.declared_names(stmt)
    return provided


@lru_cache(None)
def local_types():
    """The same typedef may have been renamed only in the receiving file."""
    types = {}
    with open(os.path.join(sf.ROOT, "config/type_names.tsv")) as f:
        for row in csv.DictReader(f, delimiter="\t"):
            if "." not in row["old"]:
                types.setdefault(row["file"], {})[row["old"]] = row["new"]
    return types


def last_definitions(stmts_before):
    """The statements without the earlier ones of different structures that share a type name.
    One name can stand for several layouts (config/type_names.tsv is per file), and C takes one."""
    last, dropped = {}, set()
    for i in range(len(stmts_before) - 1, -1, -1):
        stmt, decl, _ = stmts_before[i]
        if "{" not in stmt or not stmt.startswith(("typedef ", "struct ", "union ")):
            continue
        text = norm(stmt).rstrip("; ")
        if any(last.setdefault(name, text) != text for name in decl):
            dropped.add(i)
    return [st for i, st in enumerate(stmts_before) if i not in dropped]


def external_declarations(stmts_before, need, provided=(), rel=None):
    """Statements (from earlier files, in order) that a file needs, given the
    names it uses. stmts_before: [(stmt, declared names, used names)]."""
    stmts_before = last_definitions(stmts_before)
    need = set(need).difference(provided)
    chosen = set()
    changed = True
    while changed:
        changed = False
        for i, (stmt, decl, used) in enumerate(stmts_before):
            if i in chosen or not (decl & need):
                continue
            chosen.add(i)
            new = (used - need).difference(provided)
            if new:
                need |= new
                changed = True
    # A second prototype from a different file may use the old typedef
    # from its own header. Prefer the local prototype when both are present.
    types = local_types().get(rel) if rel else None
    prototypes = {norm(stmts_before[i][0]) for i in chosen} if types else set()
    out, seen = [], set()
    for i in sorted(chosen):
        stmt = stmts_before[i][0]
        if stmt.startswith("#"):
            out.append(stmt)
            continue
        k = norm(stmt)
        if types and stmt.startswith("extern "):
            local = srcnames.rewrite(k, types)[0]
            if local != k and local in prototypes:
                continue
        if k in seen:
            continue
        seen.add(k)
        out.append(stmt if stmt.endswith(";") else stmt + ";")
    return out


def statements_of(chunks):
    out = []
    for _, _, body in chunks:
        for st in sf.declaration_statements(body):
            out.append((st, sf.declared_names(st), sf.used_names(st)))
    return out


def address_chunks(chunks, prelude):
    """Match declaration dependencies by key, including arguments of ASM_FUNC."""
    if not prelude or '"names/' not in prelude:
        return chunks
    table = srcnames.aliases(prelude + "".join(body for _, _, body in chunks if "__asm__" in body))
    return [(addr, line, srcnames.rewrite(body, table, reverse=True)[0])
            for addr, line, body in chunks]


def render(ext, chunks, prelude=None):
    body = "".join(b for _, _, b in chunks)
    ext_text = "\n".join(ext)
    names = {key: name for name, key in srcnames.aliases(prelude or "").items()}
    ext_text = srcnames.rewrite(ext_text, names, srcnames.KEY)[0]
    section = sf.EXT_BEGIN + "\n" + (ext_text + "\n" if ext_text else "") + sf.EXT_END
    if prelude and sf.EXT_BEGIN in prelude and sf.EXT_END in prelude:
        head, rest = prelude.split(sf.EXT_BEGIN, 1)
        tail = rest.split(sf.EXT_END, 1)[1]
        return head + section + tail + body
    return HEADER + "\n" + sf.EXT_BEGIN + "\n" + (ext_text + "\n" if ext_text else "") + sf.EXT_END + "\n\n" + body.lstrip("\n")


def file_needs(chunks):
    """Names a file uses before declaring them itself: the only ones it needs
    from earlier files. A name the file declares (prototype, extern, typedef,
    struct, macro) before its first use comes from the file's own
    declaration; copying an earlier file's declaration in front of it would
    only add a second one, which conflicts when the types differ."""
    need, declared = set(), set()
    for _, _, body in chunks:
        mine = set()
        for st in sf.declaration_statements(body):
            mine |= sf.declared_names(st)
        need |= sf.used_names(body) - declared - mine
        declared |= mine
    return need


def write_files(per_file, root, default_nl="\n"):
    """per_file: [(rel, chunks, prelude or None)] in link order."""
    stmts_before = []
    results = []
    for rel, chunks, prelude in per_file:
        keyed = address_chunks(chunks, prelude)
        ext = external_declarations(stmts_before, file_needs(keyed), header_types(prelude), rel)
        results.append((rel, render(ext, chunks, prelude)))
        stmts_before += statements_of(keyed)
    for rel, text in results:
        path = os.path.join(root, rel)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        write_keeping_newlines(path, text, default_nl)
    return results


def split(text_path, files, root):
    raw = open(text_path, "rb").read()
    default_nl = "\r\n" if b"\r\n" in raw else "\n"
    text = raw.decode("utf-8", "replace").replace("\r\n", "\n")
    chunks = sf.split_chunks(text)
    if chunks and chunks[0][0] is None:
        prelude = chunks.pop(0)[2]
        if norm(prelude) != norm(HEADER):
            sys.exit("unexpected text before the first function in %s:\n%s" % (text_path, prelude))
    chunks = sf.attach_free_text(chunks)
    per = {rel: [] for rel, _ in files}
    for addr, line, body in chunks:
        per[sf.file_for_address(files, addr)].append((addr, line, body))
    empty = [rel for rel, _ in files if not per[rel]]
    if empty:
        sys.exit("files with no functions: " + ", ".join(empty))
    return write_files([(rel, per[rel], None) for rel, _ in files], root, default_nl)


def with_section(text):
    """`text` with an empty declarations section after its #include when it has none and
    declares things before its first block: those declarations then belong to the first
    block, as in a file that has the section, instead of being dropped by render()."""
    if sf.EXT_END in text or not text.startswith(HEADER):
        return text
    prelude, _, _ = sf.split_file(text)
    if not prelude[len(HEADER):].strip():
        return text
    return HEADER + "\n" + sf.EXT_BEGIN + "\n" + sf.EXT_END + "\n" + text[len(HEADER):]


def refresh(files, root):
    per_file = []
    for rel, _ in files:
        prelude, _, chunks = sf.split_file(with_section(sf.read_source(rel, root)))
        per_file.append((rel, chunks, prelude))
    before = {rel: sf.read_source(rel, root) for rel, _ in files}
    results = write_files(per_file, root)
    return [rel for rel, text in results if text != before[rel]]


def earlier_statements(rel, files=None, root=sf.ROOT):
    """Declaration statements of every file before `rel` in link order."""
    out = []
    for r, _ in (files or sf.read_file_list()):
        if r == rel:
            break
        out += file_statements(r, root)
    return out


@memo.kept()
def file_statements(rel, root=sf.ROOT):
    """statements_of() the chunks of one source file."""
    _, _, chunks = sf.split_file(srcnames.canon(sf.read_source(rel, root)))
    return statements_of(chunks)


def extra_declarations(rel, src, files=None, root=sf.ROOT):
    """Declarations from earlier files that `src` (new code for file `rel`)
    needs and the file doesn't have yet: what `--refresh` would add once the
    code is saved. localdecomp and try_func.py put these in front of a test
    build so a function that uses another file's prototype compiles."""
    text = sf.read_source(rel, root)
    src = srcnames.rewrite(src, srcnames.aliases(text), reverse=True)[0]
    text = srcnames.canon(text)
    have = set(norm(x) for x in sf.declaration_statements(text))
    # names the new code or the file's own blocks declare come from those declarations
    blocks = "".join(b for _, _, b in sf.split_file(text)[2])
    own = set()
    for st in sf.declaration_statements(src) + sf.declaration_statements(blocks):
        own |= sf.declared_names(st)
    ext = external_declarations(earlier_statements(rel, files, root), sf.used_names(src) - own,
                                header_types(sf.split_file(text)[0]), rel)
    return [x for x in ext if x.startswith("#") or norm(x.rstrip(";")) not in have and norm(x) not in have]


def refresh_one(rel, files=None, root=sf.ROOT):
    """Recompute one file's declarations from other files. True if it changed."""
    files = files or sf.read_file_list()
    text = sf.read_source(rel, root)
    prelude, _, chunks = sf.split_file(with_section(text))
    ext = external_declarations(earlier_statements(rel, files, root), file_needs(address_chunks(chunks, prelude)),
                                header_types(prelude), rel)
    new = render(ext, chunks, prelude)
    if new != text:
        write_keeping_newlines(os.path.join(root, rel), new)
        return True
    return False


def main():
    import targets
    targets.from_argv(allow_all=True)   # --target boot_elf: that target's file list
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--from", dest="src", help="the old single text.c to split")
    ap.add_argument("--boundaries", default=sf.FILES_LIST, help="file list (path and start address per line)")
    ap.add_argument("--refresh", action="store_true", help="recompute cross-file declarations")
    ap.add_argument("--check", action="store_true", help="with --refresh: only report stale files")
    a = ap.parse_args()
    files = sf.read_file_list(a.boundaries)
    if a.src:
        res = split(a.src, files, sf.ROOT)
        print("wrote %d files" % len(res))
    elif a.refresh:
        if a.check:
            import shutil, tempfile
            tmp = tempfile.mkdtemp()
            for rel, _ in files:
                os.makedirs(os.path.dirname(os.path.join(tmp, rel)), exist_ok=True)
                shutil.copy(os.path.join(sf.ROOT, rel), os.path.join(tmp, rel))
            stale = refresh(files, tmp)
            shutil.rmtree(tmp)
            for rel in stale:
                print("stale declarations:", rel)
            sys.exit(1 if stale else 0)
        changed = refresh(files, sf.ROOT)
        print("updated %d files" % len(changed))
    else:
        ap.print_help()


if __name__ == "__main__":
    main()
