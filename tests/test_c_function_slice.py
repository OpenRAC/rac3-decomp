"""Isolated ELF text slices without the ROM or toolchain."""
import importlib.util
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import c_objects
import level_symbols
import level_tree
import version_map


NAME = "func_L39_0066ACA8"
TEXT = (0x24040001, 0x03E00008, 0, 0, 0x0C000000, 0, 0x08000000, 0x24420001)


def compiler_fixture(target_symbol=2, data=False, sibling_instruction=TEXT[0], section_relative=False,
                     text_words=None, relocations=None, empty_rela=False):
    """Return a two-function object, one intra-function label and one extern."""
    section_names = b"\0.text\0.symtab\0.strtab\0.shstrtab\0.rel.text\0.rodata\0.rela.text\0"
    names = b"\0inside\0external\0earlier\0" + NAME.encode() + b"\0"
    text = struct.pack("<8I", sibling_instruction, *(text_words or TEXT)[1:])
    symbols = b"".join(struct.pack("<IIIBBH", *row) for row in (
        (0, 0, 0, 0, 0, 0),
        (names.index(b"inside"), 28, 0, 0, 0, 1),
        (0, 0, 0, 3, 0, 1) if section_relative else (names.index(b"external"), 0, 0, 0x10, 0, 0),
        (names.index(b"earlier"), 0, 16, 0x12, 0, 1),
        (names.index(NAME.encode()), 16, 16, 0x12, 0, 1),
    ))
    relocs = b"".join(struct.pack("<II", *r) for r in (
        relocations or ((0, (2 << 8) | 4), (16, (target_symbol << 8) | 4), (24, (1 << 8) | 4))))
    payloads = (text, symbols, names, section_names, relocs, b"nonempty" if data else b"") + \
        ((b"",) if empty_rela else ())
    blob = bytearray(52)
    fields = [(0,) * 10]
    descriptions = (
        (".text", 1, 6, 0, 0, 8, 0), (".symtab", 2, 0, 3, 2, 4, 16),
        (".strtab", 3, 0, 0, 0, 1, 0), (".shstrtab", 3, 0, 0, 0, 1, 0),
        (".rel.text", 9, 0, 2, 1, 4, 8), (".rodata", 1, 2, 0, 0, 4, 0),
        (".rela.text", 4, 0, 2, 1, 4, 12),
    )
    for raw, (section, kind, flags, link, info, align, entry) in zip(payloads, descriptions):
        blob.extend(b"\0" * (-len(blob) % align))
        fields.append((section_names.index(section.encode()), kind, flags, 0, len(blob), len(raw), link, info, align, entry))
        blob.extend(raw)
    start = len(blob)
    for field in fields:
        blob.extend(struct.pack("<10I", *field))
    blob[:16] = b"\x7fELF\x01\x01\x01" + b"\0" * 9
    struct.pack_into("<HHIIIIIHHHHHH", blob, 16, 1, 8, 1, 0, 0, start, 0, 52, 0, 0, 40, len(fields), 4)
    return bytes(blob)


@unittest.skipUnless(importlib.util.find_spec("elftools"), "ELF slicing needs pyelftools")
class ObjectSliceTest(unittest.TestCase):
    def setUp(self):
        import c_function_slice

        self.slicer = c_function_slice
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.source = Path(temporary.name) / "whole.o"
        self.destination = Path(temporary.name) / "slice.o"

    def slice(self, fixture):
        self.source.write_bytes(fixture)
        self.slicer.slice_text_function(self.source, self.destination, NAME, 16)
        self.assertEqual(self.source.read_bytes(), fixture)
        return level_symbols.read_object(self.destination)

    def test_rebases_only_selected_function_and_local_label(self):
        obj=self.slice(compiler_fixture())
        self.assertEqual(obj["text"],struct.pack("<4I",*TEXT[4:]))
        self.assertEqual(obj["relocs"],[(0,4,"external"),(8,4,"inside")])
        self.assertEqual(obj["exported"],{NAME})
        self.assertEqual(obj["defined"],{NAME:0,"inside":12})
        at=0x00101000
        ref=struct.pack("<4I",0x0C080000,0,0x08040403,TEXT[-1])
        self.assertEqual(level_symbols.derive(obj["text"],ref,obj["relocs"],at,0),
                         {"external":0x00200000,"inside":at+12})

    def test_wrong_instruction_fails_strict_comparison(self):
        obj=self.slice(compiler_fixture())
        ref=struct.pack("<4I",0x0C080000,0,0x08040403,0x24430001)
        with self.assertRaisesRegex(level_symbols.Differ,"instruction differs"):
            self.slicer.verify_placement(obj, ref, 0x00101000, 0, lambda name: None)

    def test_wrong_local_relocation_is_rejected(self):
        obj = self.slice(compiler_fixture())
        ref = struct.pack("<4I", 0x0C080000, 0, 0x08040402, TEXT[-1])
        with self.assertRaisesRegex(ValueError, "inside resolves"):
            self.slicer.verify_placement(obj, ref, 0x00101000, 0, lambda name: None)

    def test_differing_sibling_is_neither_selected_nor_rebased(self):
        a = self.slice(compiler_fixture())
        b = self.slice(compiler_fixture(sibling_instruction=0x24040002))
        self.assertEqual(a, b)
        self.assertNotIn("earlier", b["defined"])

    def test_declines_relocation_to_unselected_sibling(self):
        self.source.write_bytes(compiler_fixture(target_symbol=3))
        with self.assertRaisesRegex(ValueError,"outside the isolated function"):
            self.slicer.slice_text_function(self.source, self.destination, NAME, 16)
        self.assertFalse(self.destination.exists())

    def test_declines_allocated_data(self):
        self.source.write_bytes(compiler_fixture(data=True))
        with self.assertRaisesRegex(ValueError,"allocated data"):
            self.slicer.slice_text_function(self.source, self.destination, NAME, 16)
        self.assertFalse(self.destination.exists())


    def test_declines_text_section_relative_addends(self):
        self.source.write_bytes(compiler_fixture(section_relative=True))
        with self.assertRaisesRegex(ValueError, "outside the isolated function"):
            self.slicer.slice_text_function(self.source, self.destination, NAME, 16)
        self.assertFalse(self.destination.exists())

    def test_calls_out_keeps_a_call_to_an_earlier_function_of_the_unit(self):
        self.source.write_bytes(compiler_fixture(target_symbol=3))
        self.slicer.slice_text_function(self.source, self.destination, NAME, 16, calls_out=True)
        obj = level_symbols.read_object(self.destination)
        self.assertEqual(obj["text"], struct.pack("<4I", *TEXT[4:]))
        self.assertEqual(obj["relocs"], [(0, 4, "earlier"), (8, 4, "inside")])
        self.assertEqual(obj["defined"], {NAME: 0, "inside": 12})

    def test_calls_out_declines_a_call_with_an_addend(self):
        fixture = compiler_fixture(target_symbol=3)
        at = fixture.index(struct.pack("<I", 0x0C000000))
        self.source.write_bytes(fixture[:at] + struct.pack("<I", 0x0C000004) + fixture[at + 4:])
        with self.assertRaisesRegex(ValueError, "outside the isolated function"):
            self.slicer.slice_text_function(self.source, self.destination, NAME, 16, calls_out=True)
        self.assertFalse(self.destination.exists())

    def test_calls_out_still_declines_text_section_relative_addends(self):
        self.source.write_bytes(compiler_fixture(section_relative=True))
        with self.assertRaisesRegex(ValueError, "outside the isolated function"):
            self.slicer.slice_text_function(self.source, self.destination, NAME, 16, calls_out=True)
        self.assertFalse(self.destination.exists())


    def test_function_addends_make_a_section_relative_call_a_reference(self):
        self.source.write_bytes(compiler_fixture(section_relative=True))
        self.slicer.slice_text_function(self.source, self.destination, NAME, 16, calls_out=True,
                                        function_addends=True)
        obj = level_symbols.read_object(self.destination)
        self.assertEqual(obj["text"], struct.pack("<4I", *TEXT[4:]))
        self.assertEqual(obj["relocs"], [(0, 4, "earlier"), (8, 4, "inside")])

    def test_section_addend_reads_a_high_low_pair_with_its_carry(self):
        # lui $2, %hi(.text+0x8010); addiu $2, $2, %lo(.text+0x8010): the low half is negative
        words = struct.pack("<3I", 0x3C020001, 0x24428010, 0x0C000004)
        pairs = [(0, (2 << 8) | 5), (4, (2 << 8) | 6), (8, (2 << 8) | 4)]
        self.assertEqual([self.slicer.section_addend(pairs, i, words) for i in range(3)], [0x8010, 0x8010, 0x10])
        self.assertIsNone(self.slicer.section_addend(pairs[1:], 0, words))   # a LO16 without its HI16

    def test_function_addends_high_low_pair_to_a_function_start(self):
        words = TEXT[:4] + (0x3C020000, 0x24420000) + TEXT[6:]
        hi_lo = ((16, (2 << 8) | 5), (20, (2 << 8) | 6), (24, (1 << 8) | 4))
        self.source.write_bytes(compiler_fixture(section_relative=True, text_words=words, relocations=hi_lo))
        self.slicer.slice_text_function(self.source, self.destination, NAME, 16, calls_out=True,
                                        function_addends=True)
        obj = level_symbols.read_object(self.destination)
        self.assertEqual(obj["text"], struct.pack("<4I", 0x3C020000, 0x24420000, *TEXT[6:]))
        self.assertEqual(obj["relocs"], [(0, 5, "earlier"), (4, 6, "earlier"), (8, 4, "inside")])

    def test_function_addends_move_the_addend_out_of_the_field(self):
        words = TEXT[:4] + (0x3C020000, 0x24420004) + TEXT[6:]
        hi_lo = ((16, (2 << 8) | 5), (20, (2 << 8) | 6), (24, (1 << 8) | 4))
        fixture = bytearray(compiler_fixture(section_relative=True, text_words=words, relocations=hi_lo))
        # move "earlier" to .text+4: the pair's addend is its start, and the slice clears it
        names = b"\0inside\0external\0earlier\0"
        entry = struct.pack("<IIIBBH", names.index(b"earlier"), 0, 16, 0x12, 0, 1)
        at = fixture.index(entry)
        struct.pack_into("<II", fixture, at + 4, 4, 12)
        self.source.write_bytes(bytes(fixture))
        self.slicer.slice_text_function(self.source, self.destination, NAME, 16, calls_out=True,
                                        function_addends=True)
        obj = level_symbols.read_object(self.destination)
        self.assertEqual(obj["text"], struct.pack("<4I", 0x3C020000, 0x24420000, *TEXT[6:]))
        self.assertEqual(obj["relocs"], [(0, 5, "earlier"), (4, 6, "earlier"), (8, 4, "inside")])

    def test_function_addends_decline_an_addend_inside_a_function(self):
        fixture = compiler_fixture(section_relative=True)
        at = fixture.index(struct.pack("<I", 0x0C000000))
        self.source.write_bytes(fixture[:at] + struct.pack("<I", 0x0C000001) + fixture[at + 4:])
        with self.assertRaisesRegex(ValueError, "outside the isolated function"):
            self.slicer.slice_text_function(self.source, self.destination, NAME, 16, calls_out=True,
                                            function_addends=True)
        self.assertFalse(self.destination.exists())

    def test_empty_relocation_section_is_ignored(self):
        obj = self.slice(compiler_fixture(empty_rela=True))
        self.assertEqual(obj["relocs"], [(0, 4, "external"), (8, 4, "inside")])


class WholeOwnerCheckTest(unittest.TestCase):
    @unittest.skipUnless(importlib.util.find_spec("elftools") and importlib.util.find_spec("capstone"),
                         "check.py needs pyelftools and capstone")
    def test_whole_owner_cannot_replace_an_existing_native_source(self):
        import check

        name = "func_L39_0066ACA8"
        native = "func_L39_006683A0"
        mapped = SimpleNamespace(level_pair_rows=lambda selected: ({"us": native},))
        with (
            patch.object(version_map, "load", return_value=mapped),
            patch.object(version_map, "native_sources_by_us_name",
                         return_value={("levels", native): (native, "src/us/levels/native.c")}),
            patch.object(check, "compile_c") as compile_source,
        ):
            with self.assertRaisesRegex(ValueError, "native source"):
                check.check_whole_level(SimpleNamespace(), name, [])
        compile_source.assert_not_called()

    def test_carry_falls_back_to_the_same_whole_owner_check(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        scratch = Path(temporary.name)
        slice_bytes = b"mock sliced object"
        name = NAME
        owner = "src/levels/shared/vehicles/vehicle_update_motion.c"
        item = ("levels", name, [("level_39", 0x006683A0)], owner, False)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        calls = []

        def run(args):
            calls.append(args)
            if "--whole-level" not in args:
                return 0, f"{name}: 14 diff\n"
            Path(args[args.index("--keep-object") + 1]).write_bytes(slice_bytes)
            return 0, f"{name}: MATCH\n"

        output = scratch / "output"
        (output / "levels").mkdir(parents=True)
        with (
            patch.object(c_objects, "OUT", str(output)),
            patch.object(level_tree, "whole_c_owner", return_value=True) as eligible,
            patch.object(version_map, "chunk_text", return_value=""),
            patch.object(level_symbols, "read_object", return_value={"extra": []}) as read_object,
        ):
            _, obj, reason = c_objects.compile_one(item, options, scratch, run=run)
        self.assertEqual(reason, "ok")
        self.assertEqual(Path(obj).read_bytes(), slice_bytes)
        read_object.assert_called_once_with(obj)
        eligible.assert_called_once_with(name, owner)
        self.assertEqual(len(calls), 3)
        self.assertEqual(calls[-1][:4], ["--version", "us", str(ROOT / owner), name])
        self.assertIn("--whole-level", calls[-1])


if __name__ == "__main__":
    unittest.main()
