"""Unit tests for tools/data_in_c.py (the initialised data in C), on made-up values (no game data, no toolchain).

  python3 -m unittest discover -s tests
"""
import os
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import data_in_c  # noqa: E402
import progress  # noqa: E402


class ValuesTest(unittest.TestCase):
    def test_floats_give_the_same_bits(self):
        numbers = [0.0, -0.0, 1.0, 1.0 / 60.0, 3.1415927, 1e9]
        data = struct.pack("<6f", *numbers)
        text = data_in_c.values("f32", data)
        read = [float(w.strip().rstrip("f")) for w in text.replace("\n", "").split(",") if w.strip()]
        self.assertEqual(struct.pack("<6f", *read), data)

    def test_the_lowest_signed_word_is_written_in_hex(self):
        self.assertIn("0x80000000", data_in_c.values("s32", struct.pack("<i", -2 ** 31)))

    def test_a_type_must_fit(self):
        one = struct.pack("<f", 1.0)
        self.assertTrue(data_in_c.fits_type("f32", 0x100, one))
        self.assertFalse(data_in_c.fits_type("f32", 0x102, one))
        self.assertFalse(data_in_c.fits_type("s32", 0x100, one[:3]))
        self.assertFalse(data_in_c.fits_type("f32", 0x100, struct.pack("<I", 0x7F800000)))


class NamesTest(unittest.TestCase):
    def test_a_name_of_two_blocks_is_not_used(self):
        names = {"D_1": "speed", "D_2": "speed", "D_3": "height"}
        with patch.object(data_in_c, "readable_names", lambda: names):
            self.assertEqual(data_in_c.block_names(["D_1", "D_2", "D_3", "D_4"]), {"D_3": "height"})
            self.assertEqual(data_in_c.block_names(["D_1", "D_3"]), {"D_1": "speed", "D_3": "height"})


class ReportTest(unittest.TestCase):
    def report(self, rows):
        rep = {"measures": {}, "categories": [{"id": i, "measures": {}} for i in ("core", "levels", "level_01", "other")]}
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, "data.tsv")
            Path(path).write_text("# head\n" + "".join("\t".join(map(str, r)) + "\n" for r in rows))
            with patch.object(progress, "DATA", path):
                total = progress.add_data(rep, "pal")
        return total, rep["measures"], {c["id"]: c["measures"] for c in rep["categories"]}

    def test_the_sums(self):
        total, top, part = self.report([("pal", "frontbin", ".data", 100, 50), ("pal", "level_01", ".data", 300, 300),
                                        ("us", "level_01", ".data", 7, 7)])
        self.assertEqual(total, [400, 350])
        self.assertEqual((top["total_data"], top["matched_data"], top["matched_data_percent"]), ("400", "350", 87.5))
        self.assertEqual(part["core"]["matched_data_percent"], 50.0)
        self.assertEqual(part["levels"]["total_data"], "300")
        self.assertEqual(part["level_01"]["matched_data"], "300")
        self.assertEqual(part["other"], {})

    def test_a_disc_without_rows_has_no_data_number(self):
        total, top, _ = self.report([("us", "level_01", ".data", 7, 7)])
        self.assertIsNone(total)
        self.assertEqual(top, {})


class RepositoryTest(unittest.TestCase):
    def test_the_table_and_the_files_agree(self):
        with patch("builtins.print"):
            self.assertEqual(data_in_c.check(), 0)

    def test_no_values_are_in_the_files(self):
        for path in (ROOT / "src" / "data").rglob("*.c"):
            rest = data_in_c.BLOCK.sub("", path.read_text())
            self.assertNotIn("{", rest, path)


if __name__ == "__main__":
    unittest.main()
