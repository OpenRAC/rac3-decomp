"""PAL identifiers versus stable report keys, with and without a migrated program."""
import importlib.util
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import name_parts
import rename
import srcfiles
import symbols

HAVE_PACKAGES = bool(importlib.util.find_spec("elftools") and importlib.util.find_spec("capstone"))


class Symbols(unittest.TestCase):
    def setUp(self):
        self.rows = [
            dict(symbol="func_00120000", name="play", tier="recovered", program="mp_core", spellings=""),
            dict(symbol="D_00120020", name="track", tier="descriptive", program="mp_core",
                 spellings="D_00120020,D_120020,D_00120020_00120000"),
            dict(symbol="func_00120008", name="guess", tier="candidate", program="mp_core", spellings=""),
            dict(symbol="func_00120000", name="other", tier="descriptive", program="", spellings=""),
        ]
        self.forward = rename.mapping_for(self.rows)
        self.reverse = {v: k for k, v in self.forward.items()}
        mock = patch.object(symbols, "tables", return_value=({"mp_core": self.forward}, self.reverse))
        mock.start()
        self.addCleanup(mock.stop)

    def test_program_and_tier(self):
        self.assertEqual(symbols.source("mp_core", "func_00120000"), "play")
        self.assertEqual(symbols.source("boot_elf", "func_00120000"), "func_00120000")
        self.assertEqual(symbols.source("mp_core", "func_00120008"), "func_00120008")
        self.assertIsNone(symbols.address("guess"))
        self.assertIsNone(symbols.address("other"))
        self.assertFalse(symbols.is_function("track"))
        with patch.object(name_parts, "native_pairs", return_value=[]):
            parts = name_parts.scoped_names(self.rows, {})
        header = name_parts.header_text("boot_elf", parts["boot_elf"])
        self.assertIn("#define other func_00120000", header)
        self.assertNotIn("#define play ", header)

    def test_marker_and_asm(self):
        block = "/* localdecomp:start play */\nvoid play(void) {}\n/* localdecomp:end play */\n"
        for text in (block, 'INCLUDE_ASM("asm", play);\n', 'ASM_FUNC("asm", play);\n'):
            self.assertEqual(srcfiles.split_chunks(text), [(0x120000, 1, text)])
            self.assertTrue(srcfiles.is_own_chunk(text, "func_00120000"))
        self.assertFalse(srcfiles.is_own_chunk(block, "func_00120008"))

    def test_typed_variants_are_distinct(self):
        self.assertEqual(symbols.key("track_short"), "D_120020")
        self.assertEqual(symbols.key("track_00120000"), "D_00120020_00120000")
        self.assertEqual(symbols.address("track_00120000"), 0x120020)
        self.assertEqual(symbols.address("track_short"), 0x120020)
        self.assertIsNone(symbols.address("track_extra"))

    def test_rewrite_roundtrip(self):
        text = '''struct Thing { int D_00120020; };
/* localdecomp:start func_00120000 */
__asm__(".extern D_00120020, 4");
void func_00120000(void) {
    x-> /*field*/ D_00120020 = y.D_00120020 + D_00120020;
    puts("func_00120000");
    func_00120008();
}
/* localdecomp:end func_00120000 */
'''
        result, _ = rename.rewrite(text, self.forward)
        self.assertIn("struct Thing { int D_00120020; };", result)
        self.assertIn("x-> /*field*/ D_00120020 = y.D_00120020 + track;", result)
        self.assertIn("localdecomp:start play", result)
        self.assertIn('puts("func_00120000")', result)
        self.assertIn("func_00120008();", result)
        self.assertIn(".extern track, 4", result)
        self.assertEqual(rename.rewrite(result, self.reverse)[0], text)

    def test_rejects_shadowing_before_write(self):
        import tempfile
        with tempfile.TemporaryDirectory() as root:
            path = Path(root) / "file.c"
            for collision in ("int play;", "#define play(x) old(x)", "int f(int play) {return play;}"):
                with self.subTest(collision=collision), patch.object(rename, "files", return_value=[path]):
                    original = collision + "\nvoid func_00120000(void) {}\n"
                    path.write_text(original)
                    with self.assertRaisesRegex(ValueError, "collision: play"):
                        rename.changes(self.forward)
                    self.assertEqual(path.read_text(), original)

    def test_missing_owner_or_data_is_stale(self):
        with patch.object(rename, "files", return_value=[]):
            with self.assertRaisesRegex(ValueError, "no localdecomp block"):
                rename.changes(self.forward, {"func_00120000": "play"})
            with self.assertRaisesRegex(ValueError, "no mp_core source"):
                rename.changes(self.forward, {"D_00120020": "track"})

    def test_us_twin_and_alias(self):
        import version_map
        with patch.object(version_map, "covered", return_value=[]):
            twins = version_map.Map.__new__(version_map.Map)
            twins.by_pal = {("mp_core", "func_00120000"):
                            dict(pal="func_00120000", us="func_00121000", place="00121000", size=20, state="C")}
            self.assertEqual(twins.us_place("mp_core", "play"), (None, 0x121000, 20))

    @unittest.skipUnless(HAVE_PACKAGES, "check.py needs pyelftools and capstone")
    def test_snippet_discovery(self):
        import check
        code = """/* int func_00120008(void) { */
void play(void (*callback)(void)) {
    if (callback &&
        func_00120008()) { callback(); }
}
int func_00120000(id) int id; {return id;}
"""
        self.assertEqual(check.definitions(code), ["play", "func_00120000"])
