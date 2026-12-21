"""Translate between PAL source/linker identifiers and stable address keys.

Only rows explicitly assigned to a program participate. In particular an address
in boot_elf says nothing about the symbol at the same address in mp_core. The
level catalogue and NTSC-U's own names have separate namespaces.
"""
import re
from functools import lru_cache

import names

WORD = re.compile(r"\b[A-Za-z_]\w*\b")
ADDRESS = re.compile(r"(?:D|func|jtbl)_([0-9A-Fa-f]{1,8})(?:_\w+)?$")
FUNCTION = re.compile(r"func_([0-9A-Fa-f]{8})$")


def bindings(rows):
    """Yield (program, original spelling, identifier) for every real symbol.

    Separate caller declarations can have different types or even different
    NTSC-U values. Keep their linkage distinct, including short data labels.
    """
    for row in rows:
        if not row["program"] or row["tier"] not in names.RELIABLE:
            continue
        original = row["symbol"]
        for i, old in enumerate(row["spellings"].split(",") if row["spellings"] else [original]):
            suffix = old[len(original):] or "_short"
            yield row["program"], old, row["name"] + (suffix if i else "")


@lru_cache(maxsize=1)
def tables():
    forward, reverse = {}, {}
    for program, old, new in bindings(names.read_table()):
        forward.setdefault(program, {})[old] = new
        reverse[new] = old
    return forward, reverse


def source(program, name):
    """Address key -> real source spelling. Unmigrated names pass through."""
    return tables()[0].get(program, {}).get(name, name)


def key(name):
    """Real symbol -> exact old spelling, including any caller suffix."""
    return tables()[1].get(name, name)


def address(name):
    """PAL address for an identifier or an address key, None for an unknown name."""
    m = ADDRESS.fullmatch(key(name))
    return int(m[1], 16) if m else None


def is_function(name):
    return bool(FUNCTION.fullmatch(key(name)))


def function_address(name):
    m = FUNCTION.fullmatch(key(name))
    if not m:
        raise ValueError("unknown core function %r (config/names.tsv)" % name)
    return int(m[1], 16)


def translate(text, mapping):
    """Token substitution for symbol lists and generated assembly, never to compile C."""
    if not mapping:
        return text
    return WORD.sub(lambda m: mapping.get(m[0], m[0]), text)
