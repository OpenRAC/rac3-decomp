"""Path, flag and report identity checks without a disc or toolchain."""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import move_src
import split_text
import srcfiles
import unit_aliases


class MoveSource(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "config/mp_core").mkdir(parents=True)
        (self.root / "src/mp_core").mkdir(parents=True)
        (self.root / "config/unit_aliases.tsv").write_text(unit_aliases.HEADER)
        self.a, self.b = "src/mp_core/110100.c", "src/mp_core/110110.c"
        self.dest = "src/mp_core/example/unit.c"
        (self.root / move_src.TARGET.files).write_text(f"{self.a} 00120100\n{self.b} 00120110\n")
        (self.root / move_src.TARGET.parts).write_text("0x00120100    -G0\n0x00120110    -G8\n")
        for path, symbol in [(self.a, "func_00120100"), (self.b, "func_00120110")]:
            (self.root / path).write_text(
                f'#include "common.h"\n{srcfiles.EXT_BEGIN}\n{srcfiles.EXT_END}\n\n'
                f'/* localdecomp:start {symbol} */\nvoid {symbol}(void) {{}}\n'
                f'/* localdecomp:end {symbol} */\nTEXT_PADDING(2);\n')

    def test_merge_then_rename(self):
        plan = [dict(first_file=self.a, last_file=self.b, new_path=self.dest, flags_line="-G8")]
        move_src.apply(self.root, plan, dry_run=True)
        self.assertEqual(move_src.check(self.root), 2)
        move_src.apply(self.root, plan)
        dest = "src/mp_core/other/unit.c"
        move_src.apply(self.root, [dict(first_file=self.dest, new_path=dest)])
        self.assertEqual(move_src.tables(self.root), ([(dest, 0x120100)], {0x120100: "-G8"}))
        text = (self.root / dest).read_text()
        self.assertLess(text.index("func_00120100"), text.index("func_00120110"))
        self.assertEqual(text.count("TEXT_PADDING(2);"), 2)
        rows = unit_aliases.read(self.root / "config/unit_aliases.tsv")
        t = move_src.TARGET
        for addr, unit in [(0x12010C, "110100"), (0x120110, "110110")]:
            self.assertEqual(unit_aliases.name(rows, t, t.unit_for(addr), dest, addr),
                             "mp_core/core/" + unit)

    def test_invalid_batch_changes_nothing(self):
        for bad in ("src/mp_core/../escaped.c", "src/other/file.c", self.a, self.dest):
            with self.assertRaises(ValueError):
                move_src.apply(self.root, [dict(first_file=self.a, new_path=self.dest),
                                           dict(first_file=self.b, new_path=bad)])
        with self.assertRaises(ValueError):
            move_src.apply(self.root, [dict(first_file=self.a, last_file=self.b, new_path=self.dest)])
        self.assertEqual(move_src.check(self.root), 2)

    def test_scoped_references(self):
        rows = "D_1\tn\tt\ts\t110100.c\t\tmp_core\nD_2\tn\tt\ts\t110100.c\t\tboot_elf\n"
        moves = {self.a: self.dest, self.b: self.dest}
        self.assertEqual(move_src.references("config/names.tsv", rows, moves),
                         rows.replace("110100.c", self.dest, 1))
        inc = '#include "%s"\n'
        self.assertEqual(move_src.references("tests/mp_example.c", inc % self.a + inc % self.b, moves),
                         inc % self.dest)

    def test_object_paths(self):
        self.assertEqual(srcfiles.object_stem(self.dest), "example/unit")
        self.assertEqual(srcfiles.object_stem("src/mp_core/other/unit.c"), "other/unit")
        self.assertEqual(srcfiles.object_stem("src/boot_elf/core/libgcc/_main.c"), "_main")

    def test_cross_references_in_both_programs(self):
        us = self.root / "src/us/mp_core/example.c"
        us.parent.mkdir(parents=True)
        destinations = {self.a: self.dest, self.b: "src/mp_core/other/second.c"}
        for rel, ref in ((self.a, self.b), (self.b, self.a), (us, self.b)):
            with (self.root / rel).open("a") as f:
                f.write(f"/* See {ref}. */\n")
        move_src.apply(self.root, [dict(first_file=a, new_path=b) for a, b in destinations.items()])
        for old, new in destinations.items():
            self.assertFalse((self.root / old).exists())
            self.assertTrue((self.root / new).is_file())
        self.assertIn(destinations[self.b], (self.root / self.dest).read_text())
        self.assertIn(self.dest, (self.root / destinations[self.b]).read_text())
        self.assertIn(destinations[self.b], us.read_text())

    def test_header_satisfies_transitive_type_use(self):
        before = [("typedef int Index;", {"Index"}, set()),
                  ("extern Index count;", {"count"}, {"Index"})]
        self.assertEqual(split_text.external_declarations(before, {"count"}, {"Index"}),
                         ["extern Index count;"])
