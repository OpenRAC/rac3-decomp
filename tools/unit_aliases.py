"""Stable ByteMatch units for both discs, selected by their PAL address."""
import os
from pathlib import Path

TABLE = Path(__file__).resolve().parents[1] / "config/unit_aliases.tsv"
HEADER = ("# Current source, first PAL address, original progress unit. A merged source\n"
          "# keeps a row per former file, in link order. See tools/move_src.py.\n")


def read(path=TABLE):
    rows = {}
    seen = set()
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        rel, address, unit = line.split("\t")
        start = int(address, 16)
        group = rows.setdefault(rel, [])
        if unit in seen or group and group[-1][0] >= start:
            raise ValueError(f"duplicate unit or out-of-order alias: {line}")
        group.append((start, unit))
        seen.add(unit)
    return rows


def render(rows):
    return HEADER + "".join(f"{rel}\t{start:08X}\t{unit}\n"
                            for rel, group in sorted(rows.items(), key=lambda p: p[1][0])
                            for start, unit in group)


def name(rows, target, section, rel, address):
    for start, unit in reversed(rows.get(rel, ())):
        if address >= start:
            return unit
    stem = os.path.splitext(os.path.relpath(rel, section.src_dir))[0].replace(os.sep, "/")
    prefix = target.name + ("/" + section.name if len(target.units) > 1 else "")
    return f"{prefix}/{stem}"
