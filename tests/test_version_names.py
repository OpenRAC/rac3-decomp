"""Cross-version address rules for shared-source symbols."""
import struct
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import gp
import level_symbols
import version_map


class SharedNamesTest(unittest.TestCase):
    def names_for_gp(self, pointer):
        mapping = SimpleNamespace(by_pal={}, supplemental={}, us_level_rows=lambda: ())
        with patch.object(gp, "gp_of", return_value=pointer):
            return version_map.UsNames(mapping, "levels", 39)

    def test_resident_data_alias_takes_its_address_from_relocations(self):
        alias = "D_001B1000_00401234"
        names = self.names_for_gp(0x248140)
        code = struct.pack("<III", 0x3C020000, 0x90420000, 0x03E00008)
        ref = (0x3C02001B, 0x90421500, 0x03E00008)
        relocs = [(0, level_symbols.R_MIPS_HI16, alias), (4, level_symbols.R_MIPS_LO16, alias)]

        values = level_symbols.derive(code, struct.pack("<III", *ref), relocs, 0x400000, names.gp)
        self.assertEqual(values, {alias: 0x1B1500})
        self.assertIsNone(names.expected(alias))
        self.assertEqual(names.expected("D_001B1000"), 0x1B1000)

        for changed in (
            (0x3C03001B, ref[1], ref[2]),  # different destination register
            (ref[0], 0x80421500, ref[2]),  # different load opcode
            (ref[0], ref[1], 0x00000000),  # different non-relocated instruction
        ):
            with self.subTest(words=changed), self.assertRaises(level_symbols.Differ):
                level_symbols.derive(code, struct.pack("<III", *changed), relocs, 0x400000, names.gp)

    def test_resident_function_alias_keeps_its_address(self):
        names = self.names_for_gp(0x248140)
        self.assertEqual(names.expected("func_00120000_00401234"), 0x120000)
        self.assertEqual(names.expected("func_00120000"), 0x120000)

    def test_sda_slots_keep_their_per_program_rule(self):
        self.assertEqual(self.names_for_gp(gp.STORY_GP).expected("D_001D5000_sda"), 0x1D5000)
        self.assertIsNone(self.names_for_gp(0x248140).expected("D_001D5000_sda"))
