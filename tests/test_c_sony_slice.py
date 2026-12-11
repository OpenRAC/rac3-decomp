import importlib.util
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import level_symbols as ls

NAME = "func_L39_00000010"
SIBLING = "func_L39_00000000"
ADDRESS = 0x00510000
SIBLING_ADDRESS = 0x00520000
RO_ADDRESS = 0x00400100
JAL = 0x0C000000


def fixture(*, callee=0, unrelocated=0, table_addend=16, complete=True, ro_data=0, rela=False, first=32, last=40,
            owns_table=True):
    names = b"\0" + SIBLING.encode() + b"\0" + NAME.encode() + b"\0"
    payloads = [
        b"",
        struct.pack("<12I", 0x3C030000, 0x24630000, 0x03E00008, 0,
                    JAL | callee >> 2, unrelocated, 0x3C040000, 0x24840020,
                    0x3C020000, 0x24420000 | table_addend, 0x03E00008, 0),
        struct.pack("<6I", 4, 8, ro_data, 0, first, last),
        b"".join(struct.pack("<IIIBBH", *row) for row in (
            (0, 0, 0, 0, 0, 0), (0, 0, 0, 3, 0, 1), (0, 0, 0, 3, 0, 2),
            (1, 0, 16, 0x12, 0, 1), (names.index(NAME.encode()), 16, 32, 0x12, 0, 1))),
        names,
        b"",
        b"".join(struct.pack("<II", at, sym << 8 | kind)
                 for at, sym, kind in ((0, 2, 5), (4, 2, 6), (16, 1, 4), (24, 1, 5), (28, 1, 6 if complete else 4),
                                       (32, 2, 5), (36, 2, 6))),
        b"".join(struct.pack("<II", at, 1 << 8 | 2) for at in (0, 4, 16, 20)),
        struct.pack("<III", 16, (1 << 8) | 4, 0) if rela else b"",
    ]
    sections = [
        ("", 0, 0, 0, 0, 1, 0), (".text", 1, 6, 0, 0, 8, 0), (".rodata", 1, 2, 0, 0, 16, 0),
        (".symtab", 2, 0, 4, 3, 4, 16), (".strtab", 3, 0, 0, 0, 1, 0),
        (".shstrtab", 3, 0, 0, 0, 1, 0), (".rel.text", 9, 0, 3, 1, 4, 8),
        (".rel.rodata", 9, 0, 3, 2, 4, 8), (".rela.text", 4, 0, 3, 1, 4, 12),
    ]
    if not owns_table:
        words = list(struct.unpack("<12I", payloads[1]))
        words[8:10] = [0, 0]
        payloads[1] = struct.pack("<12I", *words)
        payloads[2] = struct.pack("<2I", 4, first if first != 32 else 8)
        payloads[6] = payloads[6][:-16]
        payloads[7] = payloads[7][:16]
    labels = b"".join(n.encode() + b"\0" for n, *_ in sections)
    payloads[5] = labels
    blob = bytearray(52)
    headers = []
    for (label, kind, flags, link, info, align, entry), data in zip(sections, payloads):
        blob.extend(bytes(-len(blob) % align))
        headers.append((labels.index(label.encode()), kind, flags, 0, len(blob), len(data), link, info, align, entry))
        blob.extend(data)
    start = len(blob)
    for hdr in headers:
        blob.extend(struct.pack("<10I", *hdr))
    blob[:16] = b"\x7fELF\x01\x01\x01" + bytes(9)
    struct.pack_into("<HHIIIIIHHHHHH", blob, 16, 1, 8, 1, 0, 0, start, 0, 52, 0, 0, 40, len(headers), 5)
    return bytes(blob)


@unittest.skipUnless(importlib.util.find_spec("elftools"), "ELF slicing needs pyelftools")
class SonySliceTest(unittest.TestCase):
    def setUp(self):
        from c_sony_slice import isolate
        self.isolate = isolate
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.source = Path(temp.name) / "whole.o"
        self.out = Path(temp.name) / "only.o"

    def slice(self, approved=lambda symbol, offset: symbol == SIBLING and offset == 0, **options):
        payload = fixture(**options)
        self.source.write_bytes(payload)
        self.isolate(self.source, self.out, NAME, 32, approved)
        self.assertEqual(self.source.read_bytes(), payload)
        return ls.read_object(self.out)

    def test_rebases_call_local_address_and_only_owned_table(self):
        obj = self.slice()
        self.assertEqual(obj["exported"], {NAME})
        self.assertEqual(obj["relocs"], [
            (0, 4, SIBLING), (8, 5, "§.text"), (12, 6, "§.text"),
            (16, 5, "§.rodata"), (20, 6, "§.rodata")])
        self.assertEqual(obj["rodata"][0]["data"], struct.pack("<II", 16, 24))
        ref = struct.pack("<8I", JAL | (SIBLING_ADDRESS >> 2), 0,
                          0x3C040051, 0x24840010, 0x3C020040, 0x24420100, 0x03E00008, 0)
        self.assertEqual(ls.derive(obj["text"], ref, obj["relocs"], ADDRESS, 0),
                         {SIBLING: SIBLING_ADDRESS, "§.text": ADDRESS, "§.rodata": RO_ADDRESS})
        ls.jump_table(obj["rodata"][0], RO_ADDRESS, ADDRESS, 32,
                      [(RO_ADDRESS, struct.pack("<II", ADDRESS + 16, ADDRESS + 24))])

    def test_declines_missing_canonical_sibling_twin(self):
        with self.assertRaisesRegex(ValueError, "missing canonical twin"):
            self.slice(approved=lambda symbol, offset: False)

    def test_omits_verified_table_owned_only_by_another_function(self):
        obj = self.slice(owns_table=False)
        self.assertEqual(obj["rodata"], [])
        self.assertEqual(obj["extra"], [])
        self.assertEqual(obj["text"], struct.pack("<8I", JAL, 0, 0x3C040000, 0x24840010,
                                               0, 0, 0x03E00008, 0))
        self.assertEqual(obj["relocs"], [(0, 4, SIBLING), (8, 5, "§.text"), (12, 6, "§.text")])

    def test_omitted_table_cannot_target_the_selected_function(self):
        with self.assertRaisesRegex(ValueError, "target from the wrong function"):
            self.slice(owns_table=False, first=32 + 4)

    def test_declines_call_to_sibling_interior(self):
        with self.assertRaisesRegex(ValueError, "outside call target"):
            self.slice(callee=4)

    def test_wrong_nonrelocated_instruction_remains_a_strict_failure(self):
        obj = self.slice(unrelocated=0x24430001)
        reference = struct.pack("<8I", JAL | (SIBLING_ADDRESS >> 2), 0,
                                0x3C040051, 0x24840010, 0x3C020040, 0x24420100, 0x03E00008, 0)
        with self.assertRaisesRegex(ls.Differ, "instruction differs"):
            ls.derive(obj["text"], reference, obj["relocs"], ADDRESS, 0)

    def test_declines_table_owned_by_sibling(self):
        with self.assertRaisesRegex(ValueError, "own one jump table exclusively"):
            self.slice(table_addend=0)

    def test_declines_wrong_first_table_target(self):
        with self.assertRaisesRegex(ValueError, "target from the wrong function"):
            self.slice(first=8)

    def test_declines_wrong_last_table_target(self):
        with self.assertRaisesRegex(ValueError, "target from the wrong function"):
            self.slice(last=8)

    def test_declines_incomplete_pair(self):
        with self.assertRaisesRegex(ValueError, "HI16/LO16 pair"):
            self.slice(complete=False)

    def test_declines_non_table_read_only_data(self):
        with self.assertRaisesRegex(ValueError, "not a set of jump tables"):
            self.slice(ro_data=42)

    def test_declines_nonempty_rela(self):
        with self.assertRaisesRegex(ValueError, "unsupported relocations"):
            self.slice(rela=True)

    def test_declines_named_text_reference_with_escaping_addend(self):
        from elftools.elf.elffile import ELFFile

        payload = bytearray(fixture(callee=40))
        self.source.write_bytes(payload)
        with self.source.open("rb") as stream:
            offset = ELFFile(stream).get_section_by_name(".rel.text")["sh_offset"]
        # The selected function symbol plus 40 would leave its 32-byte span.
        struct.pack_into("<I", payload, offset + 2 * 8 + 4, (4 << 8) | 4)
        self.source.write_bytes(payload)
        with self.assertRaisesRegex(ValueError, "named defined text"):
            self.isolate(self.source, self.out, NAME, 32, lambda name, addend: True)
        self.assertFalse(self.out.exists())


@unittest.skipUnless(importlib.util.find_spec("elftools"), "ELF slicing needs pyelftools")
class SelectedRelocationsTest(unittest.TestCase):
    def test_preserves_existing_section_pair_order(self):
        from c_sony_slice import selected_relocations, HI16, LO16
        records = [(0, HI16, "section"), (8, LO16, "section"), (4, 4, "callee")]
        self.assertEqual(selected_relocations(records, bytes(12), 0, 12), records)

    def test_reorders_only_an_equivalent_named_pair(self):
        from c_sony_slice import selected_relocations, HI16, LO16
        records = [(4, LO16, "global"), (0, HI16, "global"), (8, LO16, "global")]
        text = struct.pack("<3I", 0x3C020000, 0x24420010, 0x24420010)
        self.assertEqual(selected_relocations(records, text, 0, 8),
                         [(0, HI16, "global"), (4, LO16, "global")])

    def test_rejects_a_different_original_addend(self):
        from c_sony_slice import selected_relocations, HI16, LO16
        records = [(4, LO16, "global"), (0, HI16, "global"), (8, LO16, "global")]
        text = struct.pack("<3I", 0x3C020000, 0x24420010, 0x24420014)
        with self.assertRaisesRegex(ValueError, "change its original relocation addend"):
            selected_relocations(records, text, 0, 8)

    def test_rejects_a_high_half_with_no_selected_low_half(self):
        from c_sony_slice import selected_relocations, HI16, LO16
        with self.assertRaisesRegex(ValueError, "no equivalent LO16"):
            selected_relocations([(0, HI16, "global"), (4, LO16, "global")], bytes(8), 0, 4)


class SonyContextOwnerTest(unittest.TestCase):
    def test_complete_protected_c_owner_is_eligible_but_ordinary_crypto_is_not(self):
        import level_tree

        owner = "src/levels/39_multiplayer_menu/owner.c"
        with patch.object(level_tree, "parse_source", return_value=("", [("fn", "C", "DNAS_BEGIN(fn, 0); ")])):
            self.assertTrue(level_tree.sony_context_owner(owner, ["@ee296", "@eeas", "-O2"]))
            self.assertFalse(level_tree.sony_context_owner(owner, ["@ee29", "@eeas", "-O2"]))
        with patch.object(level_tree, "parse_source", return_value=("", [("fn", "C", "return 0;")])):
            self.assertFalse(level_tree.sony_context_owner(owner, ["@ee296", "@eeas", "-O2"]))

    def test_declines_foreign_marker_before_generating_source(self):
        import level_tree

        owner = "src/levels/39_multiplayer_menu/L39_004B5950.c"
        foreign = "src/levels/39_multiplayer_menu/L39_004B6808.c"
        name, marker = "func_L39_004B5BE8", "func_L39_004B680C"
        start = 0x004B5BE8
        functions = [(start, "C", (name,), start + 892),
                     (start + 892, "LINKER_REMNANT", (marker,), start + 896)]
        target = SimpleNamespace(level=39, units=[SimpleNamespace(end=start + 896)])
        with (
            patch.object(level_tree.lc, "read_catalogue", return_value=[]),
            patch.object(level_tree, "source_entries", return_value={
                name: (owner, "C"), marker: (foreign, "LINKER_REMNANT")}),
            patch.object(level_tree, "level_runs", return_value=([(owner, start, functions)], [])),
            patch.object(level_tree, "c_run") as generate,
        ):
            with self.assertRaisesRegex(ValueError, "another source owner's marker"):
                level_tree.sony_context_source(name, owner, target)
        generate.assert_not_called()


if __name__ == "__main__":
    unittest.main()
