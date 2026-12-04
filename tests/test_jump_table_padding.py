import os
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))
import jump_table_padding as pad
import level_symbols as ls


def table_object(marker=24, tail=b"\0" * 8):
    from io import BytesIO
    code = bytes(range(24))
    table = struct.pack("<6I", *range(0, 24, 4)) + tail
    names = b"\0.text\0.rodata\0.symtab\0.strtab\0.shstrtab\0.rel.rodata\0"
    strings = b"\0" + pad.END_SYMBOL.encode() + b"\0"
    symbols = bytes(16) + struct.pack("<IIIBBH", 0, 0, 0, 3, 0, 1)
    symbols += struct.pack("<IIIBBH", 1, marker, 0, 0, 0, 2)
    relocs = b"".join(struct.pack("<II", i, (1 << 8) | ls.R_MIPS_32) for i in range(0, 24, 4))
    sections = [(".text", 1, 6, 4, code, 0, 0, 0), (".rodata", 1, 2, 16, table, 0, 0, 0),
                (".symtab", 2, 0, 4, symbols, 4, 3, 16), (".strtab", 3, 0, 1, strings, 0, 0, 0),
                (".shstrtab", 3, 0, 1, names, 0, 0, 0), (".rel.rodata", 9, 0, 4, relocs, 3, 2, 8)]
    blob = BytesIO()
    blob.write(bytes(52))
    headers = [bytes(40)]
    for name, kind, flags, align, content, link, info, entry_size in sections:
        blob.write(bytes(-blob.tell() % align))
        headers.append(struct.pack("<10I", names.index(name.encode() + b"\0"), kind, flags, 0,
                                   blob.tell(), len(content), link, info, align, entry_size))
        blob.write(content)
    blob.write(bytes(-blob.tell() % 4))
    header_at = blob.tell()
    blob.write(b"".join(headers))
    blob.seek(0)
    blob.write(b"\x7fELF\x01\x01\x01" + bytes(9))
    blob.write(struct.pack("<HHIIIIIHHHHHH", 1, 8, 1, 0, 0, header_at, 0, 52, 0, 0, 40, len(headers), 5))
    return blob.getvalue()


class JumpTablePaddingTest(unittest.TestCase):
    def test_marker_follows_only_the_emitted_table(self):
        text = "\t.rdata\n\t.align\t4\n$L9:\n" + "\t.word $L7\n" * 6 + "\t.text\n"
        marked = pad.mark_end(text)
        self.assertEqual(marked, text.replace("\t.text", pad.END_SYMBOL + ":\n\t.text"))
        self.assertEqual(pad.mark_end(marked), marked)
        for changed in (text.replace("\t.text", "\t.word 0\n\t.text"),
                        text + "\t.rdata\n", text.replace(".align\t4", ".align\t3"),
                        text + ".include \"other.s\"\n", text.replace("\t.text", "\t.word $L8\n" * 2 + "\t.text")):
            self.assertEqual(pad.mark_end(changed), changed)

    def test_adjacent_external_at_a_marked_end(self):
        at, start = 0x20000, 0x30000
        sec = {"name": ".rodata", "align": 16, "data": struct.pack("<8I", 0, 4, 8, 12, 16, 20, 0, 0),
               "relocs": [(i, ls.R_MIPS_32, "§.text") for i in range(0, 24, 4)], "switch_end": 24}
        obj = {"rodata": [sec], "text": bytes(8),
               "relocs": [(0, ls.R_MIPS_HI16, "§.rodata"), (4, ls.R_MIPS_LO16, "§.rodata")]}
        values = {"D_L03_00020018": at + 24}
        self.assertEqual(pad.link_size(obj, sec, at, values), 24)
        for other in ({}, {"D_L03_00020018": at + 20}, {"func_00020018": at + 24}):
            self.assertEqual(pad.link_size(obj, sec, at, other), 32)
        for other in (dict(sec, switch_end=None), dict(sec, switch_end=20),
                      dict(sec, data=sec["data"][:-1] + b"\x03"), dict(sec, relocs=sec["relocs"][:-1])):
            self.assertEqual(pad.link_size(obj, other, at, values), 32)
        self.assertEqual(pad.link_size(dict(obj, text=struct.pack("<II", 0, 24)), sec, at, values), 32)
        table = dict(sec, data=sec["data"][:24])
        retail = struct.pack("<6I", *(start + i for i in range(0, 24, 4)))
        ls.jump_table(table, at, start, 28, [(at, retail)])
        with self.assertRaises(ValueError):
            ls.jump_table(table, at, start, 28, [(at, retail[:4] * 6)])

    def test_link_copy_changes_only_the_marked_section_size(self):
        try:
            import elftools  # noqa: F401
        except ImportError:
            self.skipTest("pyelftools is required to read ELF objects")
        with tempfile.TemporaryDirectory() as d:
            source, dest = Path(d, "source.o"), Path(d, "linked.o")
            original = table_object()
            source.write_bytes(original)
            pad.link_copy(source, dest, ".rodata", 24)
            linked = dest.read_bytes()
            headers_at = struct.unpack_from("<I", original, 32)[0]
            self.assertEqual([i for i, (a, b) in enumerate(zip(original, linked)) if a != b],
                             [headers_at + 2 * 40 + 20])
            self.assertEqual(source.read_bytes(), original)
            a, b = ls.read_object(source), ls.read_object(dest)
            self.assertEqual(a["text"], b["text"])
            self.assertEqual(a["rodata"][0]["relocs"], b["rodata"][0]["relocs"])
            self.assertEqual(b["rodata"][0]["data"], a["rodata"][0]["data"][:24])
            for invalid in (table_object(marker=20), table_object(tail=b"\x01" + bytes(7))):
                source.write_bytes(invalid)
                with self.assertRaises(ValueError):
                    pad.link_copy(source, dest, ".rodata", 24)
                self.assertEqual(dest.read_bytes(), linked)


if __name__ == "__main__":
    unittest.main()
