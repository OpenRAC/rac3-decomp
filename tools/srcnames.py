"""Read a C file as the linker sees it, using only the name parts it includes.

Resolve each file before extracting blocks or joining sources. The same word
can have different meanings on another disc or in another executable.
"""
from functools import lru_cache
from pathlib import Path
import re

PARTS = Path(__file__).resolve().parents[1] / "include/names"
INCLUDE = re.compile(r'^#include "names/([a-z0-9_/]+)\.h"\r?\n', re.M)
DEFINE = re.compile(r"^#define (\w+)[ \t]+(\w+)$", re.M)
OWNER = re.compile(
    r"^[ \t]*(?:/\*[ \t]*localdecomp:start[ \t]+|"
    r'(?:INCLUDE_ASM|ASM_FUNC|LINKER_REMNANT|DNAS_KEY_TABLE)\([ \t]*"[^"\n]*",[ \t]*)'
    r"([A-Za-z_]\w*)\b",
    re.MULTILINE,
)
FUNCTION = re.compile(
    # Start at a return type. Calls in conditions and names of callback parameters
    # cannot own a block. Some definitions have K&R parameter declarations.
    r'^[ \t]*(?!(?:extern|typedef|static inline)\b)[A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)'
    r'\s*\([^;{}]*\)\s*(?:[\w \t*]+;\s*)*\{', re.M)
WORD = re.compile(r"\b[A-Za-z_]\w*\b", re.ASCII)
REFERENCE = re.compile(r"`([A-Za-z_]\w*)`", re.ASCII)
# The EE compiler also accepts a literal spanning several lines of assembly.
LITERAL = r'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\\n])*'|/\*.*?\*/|//(?:\\\n|[^\n])*'''
NON_CODE = re.compile(LITERAL, re.S)
# The assembly macros stringify one or more arguments. Keep even a
# multi-line invocation intact. Inline assembly text and labels are literals.
PROTECTED = re.compile(
    LITERAL + r'|^[ \t]*#(?:\\\n|[^\n])*'
    r'|\b(?:INCLUDE_ASM|INCLUDE_RODATA|ASM_FUNC|LINKER_REMNANT|DNAS_\w+)\s*\('
    r'(?:"(?:\\.|[^"\\])*"|[^";)])*\)',
    re.M | re.S)
ADDRESS = re.compile(r"\b((?:func|D)_(?:L\d\d_)?[0-9A-Fa-f]{5,8})(_\w+)?\b", re.ASCII)
KEY = re.compile(r"\b(?:(?:fe_)?func|D|ref)_\w+\b", re.ASCII)
LABELED = re.compile(
    LITERAL + r'|\b([A-Za-z_]\w*)\s*(?:\[[^;{}]*?\]|\([^;{}()]*\))?\s*'
    r'__asm__\s*\(\s*"((?:func|D)_(?:U_)?(?:L\d\d_)?[0-9A-F]{5,8})(?:_\w+)?"\s*\)', re.S)


def padded(base):
    """Normalize an address for table lookup only. Never change a linker spelling."""
    prefix, digits = base.rsplit("_", 1)
    return prefix + "_" + digits.upper().zfill(8)


def labeled(text):
    """Identifiers declared with an assembler label and the label's address key."""
    if '__asm__' in text and ('"D_' in text or '"func_' in text):
        for match in LABELED.finditer(text):
            if match[1]:
                yield match[1], match[2]


@lru_cache(None)
def part(name):
    return dict(DEFINE.findall((PARTS / (name + ".h")).read_text()))


@lru_cache(None)
def alternate_names():
    """Previous bases of typed aliases survive a change of the main macro."""
    import names
    return {(row["program"], row["symbol"]): row["alternatives"].split(",")
            for row in names.read_table() if row["alternatives"]}


def aliases(text):
    """{readable identifier: address key} for this translation unit."""
    result = {}
    parts = INCLUDE.findall(text)
    for name in parts:
        result.update(part(name))
    if result and '__asm__' in text:
        # Unlike ordinary names these are real C identifiers. Only a
        # declaration in this file can establish a suffixed spelling.
        by_key = None
        for word, label in labeled(text):
            if KEY.fullmatch(word) or word in result:
                continue
            if by_key is None:
                # Every part counts, also a macro that a later part redefines:
                # a labelled alias can still carry the earlier name.
                by_key = {}
                for header in parts:
                    by_key.update({k: n for n, k in part(header).items()})
            candidates = {}
            if label in by_key:
                candidates[label] = by_key[label]
            if any(p.startswith('us/levels/') for p in parts):
                import name_parts
                candidates.update(name_parts.paired_labels().get(label, {}))
            program = parts[0] if parts[0] in ("frontbin", "boot_elf") else ""
            for base, name in candidates.items():
                # The longest name wins: an old `x_boot` must not be read
                # as the new name `x` followed by the suffix `_boot`.
                spelled = [n for n in (name, *alternate_names().get((program, base), ()))
                           if word.startswith(n + "_")]
                if spelled:
                    result[word] = base + word[len(max(spelled, key=len)):]
    return result


def rewrite(text, mapping, token=WORD, used=None, *, reverse=False):
    """Replace whole identifiers in code and prose, keeping the owner keys."""
    if not mapping:
        return text, 0
    out, start, count = [], 0, 0

    def replace(m, comment=False):
        nonlocal count
        word = m[1] if comment and reverse else m[0]
        new = mapping.get(word)
        if new is None or new == word:
            return m[0]
        count += 1
        if used is not None:
            used.add(word)
        # Mark symbol references so that a later rename or address view
        # will leave ordinary prose ("the hero", "a square") alone.
        return f"`{new}`" if comment and not reverse else new

    for match in PROTECTED.finditer(text):
        out.append(token.sub(replace, text[start:match.start()]))
        chunk = match[0]
        if chunk.startswith("/") and "localdecomp:" not in chunk:
            refs = REFERENCE if reverse else token
            chunk = refs.sub(lambda m: replace(m, comment=True), chunk)
        out.append(chunk)
        start = match.end()
    out.append(token.sub(replace, text[start:]))
    return "".join(out), count


def canon(text, *, keep_lines=False):
    """Undo the generated includes and macros, e.g. before prefixing fe_ or pal_."""
    if '"names/' not in text:
        return text
    mapping = aliases(text)
    text = INCLUDE.sub("\n" if keep_lines else "", text)
    return rewrite(text, mapping, reverse=True)[0]
