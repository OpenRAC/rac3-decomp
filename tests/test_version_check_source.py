"""Protected C-only Sony owners retain their genuine source context."""
import hashlib
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import level_tree
import version_map


class LevelCheckSourceTest(unittest.TestCase):
    def test_owner_check_mode_invalidates_only_sony_source_hashes(self):
        data = b"/* localdecomp:start func_L39_004B5BE8 */\nint func_L39_004B5BE8(void) { DNAS_BEGIN(func_L39_004B5BE8, 0); return 1; }\n/* localdecomp:end func_L39_004B5BE8 */\n"
        sony = "src/levels/39_multiplayer_menu/sony.c"
        sn = "src/levels/shared/sn.c"
        flags = {sony: "@ee296 @eeas -O2", sn: "-O2 @ps2as"}
        with tempfile.TemporaryDirectory() as directory:
            for path in (sony, sn):
                file = Path(directory) / path
                file.parent.mkdir(parents=True, exist_ok=True)
                file.write_bytes(data)
            with (patch.object(version_map, "ROOT", directory),
                  patch.object(level_tree, "ROOT", directory),
                  patch.object(version_map, "CORE", ()),
                  patch.object(version_map, "us_parts", return_value={}),
                  patch.object(version_map, "us_joins", return_value=[]),
                  patch.object(version_map, "dnas_tables", return_value=b"tables"),
                  patch.object(level_tree, "read_parts", return_value=flags)):
                first = version_map.file_hashes()
                self.assertEqual(first, version_map.file_hashes())
                with patch.object(version_map, "SONY_LEVEL_CHECK_CONTEXT", b"\0test-next-owner-check"):
                    next_mode = version_map.file_hashes()
        legacy = lambda path: hashlib.sha1(data + flags[path].encode() + b"tables").hexdigest()[:12]
        self.assertEqual(first[sn], legacy(sn))
        self.assertEqual(first[sn], next_mode[sn])
        self.assertNotEqual(first[sony], legacy(sony))
        self.assertNotEqual(first[sony], next_mode[sony])

    def test_sony_check_keeps_the_prelude_and_preceding_definitions(self):
        with tempfile.TemporaryDirectory() as directory:
            owner = Path(directory) / "src/levels/39_multiplayer_menu/library.c"
            owner.parent.mkdir(parents=True)
            content = "#define LIMIT 8\n/* localdecomp:start func_L39_004B5950 */\nint func_L39_004B5950(void) { DNAS_BEGIN(func_L39_004B5950, 0); return LIMIT; }\n/* localdecomp:end func_L39_004B5950 */\n/* localdecomp:start func_L39_004B5BE8 */\nint func_L39_004B5BE8(void) { return func_L39_004B5950(); }\n/* localdecomp:end func_L39_004B5BE8 */\n"
            owner.write_text(content)
            for compiler in ("@ee296",):
                with self.subTest(compiler=compiler), \
                     patch.object(level_tree, "read_parts", return_value={"src/levels/39_multiplayer_menu/library.c": compiler + " @eeas -O2"}), \
                     patch.object(level_tree, "ROOT", directory), \
                     patch.object(version_map, "ROOT", directory), \
                     patch.object(version_map, "chunk_text", return_value="int selected(void);\n") as chunk:
                    path = version_map.level_check_source("src/levels/39_multiplayer_menu/library.c", "selected", directory)
                    self.assertEqual(Path(path).read_text(), content)
                    self.assertEqual(Path(path), owner)
                    chunk.assert_not_called()
            self.assertFalse((Path(directory) / "levels_selected.c").exists())

    def test_mixed_sony_owner_keeps_raw_asm_markers_out_of_the_check_input(self):
        with tempfile.TemporaryDirectory() as directory:
            rel = "src/levels/39_multiplayer_menu/mixed.c"
            owner = Path(directory) / rel
            owner.parent.mkdir(parents=True)
            block = "/* localdecomp:start func_L39_004B5BE8 */\nint func_L39_004B5BE8(void) { DNAS_BEGIN(func_L39_004B5BE8, 0); return 1; }\n/* localdecomp:end func_L39_004B5BE8 */\n"
            owner.write_text(block + 'INCLUDE_ASM("asm/levels", func_L39_004B3948);\n')
            with (patch.object(level_tree, "read_parts", return_value={rel: "@ee296 @eeas -O2"}),
                  patch.object(level_tree, "ROOT", directory),
                  patch.object(version_map, "ROOT", directory),
                  patch.object(version_map, "chunk_text", return_value=block) as chunk):
                path = version_map.level_check_source(rel, "func_L39_004B5BE8", directory)
            self.assertNotEqual(Path(path), owner)
            self.assertEqual(Path(path).read_text(), block)
            self.assertNotIn("INCLUDE_ASM", Path(path).read_text())
            chunk.assert_called_once_with("levels", rel, "func_L39_004B5BE8")

    def test_unprotected_ee296_owner_keeps_the_existing_block_check(self):
        with tempfile.TemporaryDirectory() as directory:
            rel = "src/levels/39_multiplayer_menu/ordinary.c"
            owner = Path(directory) / rel
            owner.parent.mkdir(parents=True)
            block = "/* localdecomp:start func_L39_004B5BE8 */\nint func_L39_004B5BE8(void) { return 1; }\n/* localdecomp:end func_L39_004B5BE8 */\n"
            owner.write_text(block)
            with (patch.object(level_tree, "read_parts", return_value={rel: "@ee296 @eeas -O2"}),
                  patch.object(level_tree, "ROOT", directory),
                  patch.object(version_map, "ROOT", directory),
                  patch.object(version_map, "chunk_text", return_value=block)):
                path = version_map.level_check_source(rel, "func_L39_004B5BE8", directory)
            self.assertNotEqual(Path(path), owner)
            self.assertEqual(Path(path).read_text(), block)

    def test_sn_and_default_profiles_keep_the_existing_block_check(self):
        with tempfile.TemporaryDirectory() as directory:
            owner = "src/levels/shared/owner.c"
            block = "int selected(void) { return 1; }\n"
            for parts in ({}, {owner: "-O2 -G8 @ps2as"}, {owner: "@ee29 @eeas -O2"}):
                with self.subTest(parts=parts), \
                     patch.object(level_tree, "read_parts", return_value=parts), \
                     patch.object(version_map, "chunk_text", return_value=block) as chunk:
                    path = version_map.level_check_source(owner, "selected", directory)
                    self.assertEqual(Path(path), Path(directory) / "levels_selected.c")
                    self.assertEqual(Path(path).read_text(), block)
                    chunk.assert_called_once_with("levels", owner, "selected")


if __name__ == "__main__":
    unittest.main()
