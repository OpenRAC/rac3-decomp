"""Native core objects with compiler-generated data, without game inputs or tools."""
import importlib.util
import struct
import subprocess
import sys
import unittest
from contextlib import ExitStack
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import mock_open, patch

# Slicing an object reads it with pyelftools, which CI's checks job does not install.
ELFTOOLS = importlib.util.find_spec("elftools") is not None

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import asm_build
import c_text_align
import c_objects
import level_catalogue
import level_symbols
import srcfiles
import version_map


class NativeObjectsTest(unittest.TestCase):
    name = "func_U_00380000"
    relative = "src/us/boot_elf/00380000.c"

    def test_build_module_imports_without_optional_packages(self):
        process = subprocess.run([sys.executable, "-S", "-c",
                                  "import sys; sys.path.insert(0, %r); import asm_build" % str(ROOT / "tools")],
                                 capture_output=True, text=True)
        self.assertEqual(process.returncode, 0, process.stderr)

    def test_native_level_uses_its_program_gp_for_stock_check(self):
        name = "func_L39_005A34B0"
        item = ("levels", name, [("level_39", 0x5A34B0)], "src/us/levels/" + name + ".c", True)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        process = SimpleNamespace(stdout=name + ": MATCH\n")
        compiler_object = {"text": b"\0" * 8, "relocs": [], "extra": [],
                           "defined": {name: 0}, "exported": {name}}
        with patch.object(c_objects.subprocess, "run", return_value=process) as runner, \
                patch.object(c_objects.os.path, "exists", return_value=True), \
                patch.object(level_symbols, "read_object", return_value=compiler_object):
            result, obj, why = c_objects.compile_one(item, options, "unused")
        self.assertEqual((result, why), (item, "ok"))
        self.assertEqual(runner.call_args.args[0][-2:], ["--target", "level_39"])

    def test_four_mod_eight_native_level_requires_trimmed_object(self):
        address = 0x380004
        item = ("levels", self.name, [("level_39", address)], self.relative, True)
        sections = [(".text", 0x380000, 0x40, 1, b"\0" * 0x40)]
        compiler_object = {"text": b"\0" * 36, "relocs": [], "extra": [],
                           "defined": {self.name: 0}, "exported": {self.name}}

        def pieces(alignment):
            with ExitStack() as stack:
                stack.enter_context(patch.object(c_objects, "read_index", return_value={("levels", self.name): "native.o"}))
                stack.enter_context(patch.object(c_objects, "placements", return_value=[item]))
                stack.enter_context(patch.object(version_map, "Map", return_value=SimpleNamespace()))
                stack.enter_context(patch.object(version_map, "UsNames", return_value=SimpleNamespace()))
                stack.enter_context(patch.object(level_symbols, "read_object",
                                           return_value=dict(compiler_object, text_align=alignment)))
                stack.enter_context(patch.object(level_symbols, "derive", return_value={}))
                stack.enter_context(patch.object(asm_build, "program_gp", return_value=0x1DC8B0))
                return asm_build.c_pieces("level_39", sections)

        accepted, _, dropped = pieces(4)
        self.assertEqual(dropped, [])
        self.assertEqual(accepted[address][1:3], (self.name, 36))
        rejected, _, dropped = pieces(8)
        self.assertEqual(rejected, {})
        self.assertIn("padding removed", dropped[0][2])

    def test_four_mod_eight_native_compile_trims_after_stock_match(self):
        raw_name = "func_L39_005A3D9C"
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        for name in (raw_name, "func_U_L39_005A3D9C"):
            item = ("levels", name, [("level_39", 0x5A3D9C)], f"src/us/levels/{name}.c", True)
            compiler_object = {"text": b"\0" * 36, "extra": [], "defined": {name: 0}}
            with (self.subTest(name=name),
                  patch.object(c_objects.subprocess, "run", return_value=SimpleNamespace(stdout=name + ": MATCH\n")),
                  patch.object(c_objects.os.path, "exists", return_value=True),
                  patch.object(level_catalogue, "read_catalogue", return_value=[(raw_name, "shared", 36)]),
                  patch.object(c_text_align, "trim_four_aligned_function") as trim,
                  patch.object(level_symbols, "read_object", return_value=compiler_object)):
                result, obj, why = c_objects.compile_one(item, options, "unused")
                self.assertEqual((result, why), (item, "ok"))
                trim.assert_called_once_with(obj, name, 36)

    def compiler_object(self, extra=True, section=".rodata"):
        return {"text": b"\0" * 8, "relocs": [], "extra": [section] if extra else [],
                "defined": {self.name: 0}, "exported": {self.name}}

    def test_native_core_data_object_kept_after_stock_match(self):
        item = ("boot_elf", self.name, [("boot_elf", 0x380000)], self.relative, True)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        process = SimpleNamespace(stdout=self.name + ": MATCH\n")
        with patch.object(c_objects.subprocess, "run", return_value=process), \
                patch.object(c_objects.os.path, "exists", return_value=True), \
                patch.object(level_symbols, "read_object", return_value=self.compiler_object()):
            result, obj, why = c_objects.compile_one(item, options, "unused")
        self.assertEqual(result, item)
        self.assertNotEqual(obj, "-")
        self.assertEqual(why, "ok")

    def test_native_level_data_still_rejected(self):
        item = ("levels", self.name, [("level_01", 0x380000)], self.relative, True)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        process = SimpleNamespace(stdout=self.name + ": MATCH\n")
        with patch.object(c_objects.subprocess, "run", return_value=process), \
                patch.object(c_objects.os.path, "exists", return_value=True), \
                patch.object(level_symbols, "read_object", return_value=self.compiler_object(section=".data")):
            result, obj, why = c_objects.compile_one(item, options, "unused")
        self.assertEqual(obj, "-")
        self.assertIn("data of its own", why)

    def test_level_jump_tables_kept(self):
        # a level function's .rodata (its switch jump tables) goes where its code reads it
        item = ("levels", self.name, [("level_01", 0x380000)], self.relative, False)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        process = SimpleNamespace(stdout=self.name + ": MATCH\n")
        with patch.object(c_objects.subprocess, "run", return_value=process), \
                patch.object(c_objects.os.path, "exists", return_value=True), \
                patch("builtins.open", mock_open()), \
                patch.object(version_map, "chunk_text", return_value=""), \
                patch.object(level_symbols, "read_object", return_value=self.compiler_object()):
            result, obj, why = c_objects.compile_one(item, options, "unused")
        self.assertEqual(why, "ok")

    def test_shared_core_keeps_read_only_data_and_rejects_writable_data(self):
        item = ("boot_elf", self.name, [("boot_elf", 0x380000)], "shared.c", False)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        process = SimpleNamespace(stdout=self.name + ": MATCH\n")
        with patch.object(c_objects.subprocess, "run", return_value=process), \
                patch.object(c_objects.os.path, "exists", return_value=True), \
                patch("builtins.open", mock_open()), \
                patch.object(version_map, "chunk_text", return_value=""), \
                patch.object(level_symbols, "read_object") as read_object:
            read_object.return_value = self.compiler_object()
            _, obj, why = c_objects.compile_one(item, options, "unused")
            self.assertNotEqual(obj, "-")
            self.assertEqual(why, "ok")

            read_object.return_value = self.compiler_object(section=".data")
            _, obj, why = c_objects.compile_one(item, options, "unused")
            self.assertEqual(obj, "-")
            self.assertIn("data of its own", why)

    def test_native_object_without_stock_match_not_kept(self):
        item = ("boot_elf", self.name, [("boot_elf", 0x380000)], self.relative, True)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        process = SimpleNamespace(stdout=self.name + ": 1 diff\n")
        with patch.object(c_objects.subprocess, "run", return_value=process), \
                patch.object(c_objects.os.path, "exists", return_value=True), \
                patch.object(c_objects.os, "remove") as remove:
            result, obj, why = c_objects.compile_one(item, options, "unused")
        self.assertEqual(obj, "-")
        remove.assert_called_once()

    def native_file_rows(self, compiler_object):
        with patch.object(c_objects, "read_index", return_value={("boot_elf", self.name): "native.o"}), \
                patch.object(version_map, "Map", return_value=SimpleNamespace(rows=[], by_pal={})), \
                patch.object(version_map, "pal_states", return_value={}), \
                patch.object(version_map, "us_sources", return_value={("boot_elf", self.name): self.relative}), \
                patch.object(srcfiles, "read_file_list", return_value=[]), \
                patch.object(level_symbols, "read_object", return_value=compiler_object):
            return c_objects.file_pieces(write=False)

    def test_native_data_registered_as_whole_file(self):
        self.assertEqual(self.native_file_rows(self.compiler_object()),
                         [("boot_elf", self.relative, 0x380000, 0x380000, "native.o", [self.name])])

    def test_text_only_native_not_registered_twice(self):
        self.assertEqual(self.native_file_rows(self.compiler_object(extra=False)), [])

    def test_nonzero_function_offset_not_registered(self):
        compiler_object = self.compiler_object()
        compiler_object["defined"][self.name] = 4
        self.assertEqual(self.native_file_rows(compiler_object), [])

    def pieces(self, compiler_object, values, whole=False):
        sections = [(".text", 0x380000, 8, 1, b"\0" * 8)]
        files = [("boot_elf", self.relative, 0x380000, 0x380000, "native.o", [self.name])] if whole else []
        placements = [] if whole else [("boot_elf", self.name, [("boot_elf", 0x380000)], self.relative, True)]
        with ExitStack() as stack:
            stack.enter_context(patch.object(c_objects, "read_index", return_value={("boot_elf", self.name): "native.o"}))
            stack.enter_context(patch.object(c_objects, "placements", return_value=placements))
            stack.enter_context(patch.object(c_objects, "read_files", return_value=files))
            stack.enter_context(patch.object(version_map, "Map", return_value=SimpleNamespace()))
            stack.enter_context(patch.object(version_map, "UsNames", return_value=SimpleNamespace(expected=lambda name: None)))
            stack.enter_context(patch.object(level_symbols, "read_object", return_value=compiler_object))
            stack.enter_context(patch.object(level_symbols, "derive", return_value=values))
            stack.enter_context(patch.object(asm_build, "function_starts", return_value={0x380000: self.name}))
            stack.enter_context(patch.object(asm_build, "find_data", return_value=None))
            return asm_build.c_pieces("boot_elf", sections)

    def test_native_wrong_address_rejected_for_text_object(self):
        pieces, symbols, dropped = self.pieces(self.compiler_object(extra=False), {"D_U_00200000": 0x200004})
        self.assertEqual(pieces, {})
        self.assertEqual(len(dropped), 1)
        self.assertIn("should be", dropped[0][2])

    def test_native_whole_object_uses_existing_data_link_path(self):
        pieces, symbols, dropped = self.pieces(self.compiler_object(), {"\u00a7.rodata": 0x310000}, whole=True)
        self.assertEqual(dropped, [])
        self.assertEqual(pieces[0x380000][4], [(".rodata", 0x310000)])
        self.assertEqual(pieces[0x380000][3], [self.name])

    def test_native_whole_object_rejects_wrong_named_address(self):
        pieces, symbols, dropped = self.pieces(self.compiler_object(),
                                              {"\u00a7.rodata": 0x310000, "D_U_00200000": 0x200004}, whole=True)
        self.assertEqual(pieces, {})
        self.assertEqual(len(dropped), 1)

    def test_native_whole_object_without_data_place_is_rejected(self):
        pieces, symbols, dropped = self.pieces(self.compiler_object(), {}, whole=True)
        self.assertEqual(pieces, {})
        self.assertEqual(len(dropped), 1)
        self.assertIn("neither read", dropped[0][2])


class SharedCoreReadonlyTest(unittest.TestCase):
    name = "func_00380000"
    address = 0x380000
    data_address = 0x310000
    source = "src/boot_elf/text/380000.c"

    def pieces(self, *, retail_entry=0x380004, whole_file=False):
        sections = [
            (".text", self.address, 8, 1, struct.pack("<II", self.data_address, 0)),
            (".rodata", self.data_address, 4, 1, struct.pack("<I", retail_entry)),
        ]
        obj = {
            "text": bytes(8), "relocs": [(0, level_symbols.R_MIPS_32, "§.rodata")],
            "extra": [".rodata"], "defined": {self.name: 0}, "exported": {self.name},
            "rodata": [{"name": ".rodata", "data": struct.pack("<I", 4), "align": 4,
                        "relocs": [(0, level_symbols.R_MIPS_32, "§.text")]}],
        }
        files = [("boot_elf", self.source, self.address, self.address, "file.o", [self.name])] if whole_file else []
        placement = ("boot_elf", self.name, [("boot_elf", self.address)], self.source, False)
        with ExitStack() as stack:
            stack.enter_context(patch.object(c_objects, "read_index", return_value={("boot_elf", self.name): "func.o"}))
            stack.enter_context(patch.object(c_objects, "placements", return_value=[placement]))
            stack.enter_context(patch.object(c_objects, "read_files", return_value=files))
            stack.enter_context(patch.object(version_map, "Map", return_value=SimpleNamespace()))
            stack.enter_context(patch.object(version_map, "UsNames", return_value=SimpleNamespace()))
            stack.enter_context(patch.object(level_symbols, "read_object", return_value=obj))
            stack.enter_context(patch.object(asm_build, "program_gp", return_value=0))
            stack.enter_context(patch.object(asm_build, "function_starts", return_value={self.address: self.name}))
            return asm_build.c_pieces("boot_elf", sections)

    def test_standalone_core_uses_matching_table(self):
        pieces, _, dropped = self.pieces()
        self.assertEqual(dropped, [])
        self.assertEqual(Path(pieces[self.address][0]).name, "func.o")
        self.assertEqual(pieces[self.address][4], [(".rodata", self.data_address)])

    def test_mismatching_table_leaves_function_as_assembly(self):
        pieces, _, dropped = self.pieces(retail_entry=self.address)
        self.assertEqual(pieces, {})
        self.assertEqual(dropped[0][1], self.name)
        self.assertIn("entry +0x0", dropped[0][2])

    def test_existing_whole_file_keeps_precedence(self):
        pieces, _, dropped = self.pieces(whole_file=True)
        self.assertEqual(dropped, [])
        self.assertEqual(Path(pieces[self.address][0]).name, "file.o")


class CorePlacementTest(unittest.TestCase):
    """Shared (PAL) core C at a 4-mod-8 place, and a function a whole file carries after its own
    object failed."""
    name = "func_00380000"
    source = "src/mp_core/example/placement.c"

    def pieces(self, address, objects, derive, files=()):
        sections = [(".text", 0x380000, 0x20, 1, b"\0" * 0x20)]
        placement = ("mp_core", self.name, [("mp_core", address)], self.source, False)
        row = {"size": len(objects["func.o"]["text"])}
        with ExitStack() as stack:
            stack.enter_context(patch.object(c_objects, "read_index", return_value={("mp_core", self.name): "func.o"}))
            stack.enter_context(patch.object(c_objects, "placements", return_value=[placement]))
            stack.enter_context(patch.object(c_objects, "read_files", return_value=list(files)))
            stack.enter_context(patch.object(version_map, "Map", return_value=SimpleNamespace(
                by_pal={("mp_core", self.name): row})))
            stack.enter_context(patch.object(version_map, "UsNames", return_value=SimpleNamespace(
                expected=lambda name: None)))
            stack.enter_context(patch.object(level_symbols, "read_object",
                                             side_effect=lambda path: objects.get(Path(path).name, objects["func.o"])))
            stack.enter_context(patch.object(level_symbols, "derive", side_effect=derive))
            stack.enter_context(patch.object(asm_build, "program_gp", return_value=0))
            stack.enter_context(patch.object(asm_build, "function_starts", return_value={}))
            copy = stack.enter_context(patch.object(c_text_align, "copy_four_aligned_function"))
            return asm_build.c_pieces("mp_core", sections) + (copy,)

    def function(self, size, align):
        return {"text": bytes(size), "text_align": align, "relocs": [], "extra": [], "rodata": [],
                "defined": {self.name: 0}, "exported": {self.name}}

    def compile_with(self, outputs, slicer=None):
        """compile_one of the shared core function, each check printing the next of OUTPUTS."""
        item = ("mp_core", self.name, [("mp_core", 0x380000)], self.source, False)
        options = SimpleNamespace(toolchain="compiler", runner=None, ee29=None, ee296=None)
        import c_function_slice
        runs = []

        def run(args):
            runs.append(args[2])
            return 0, outputs[len(runs) - 1]

        with patch.object(c_objects.os.path, "exists", return_value=True), \
                patch.object(c_objects.os, "remove"), \
                patch("builtins.open", mock_open()), \
                patch.object(version_map, "chunk_text", return_value=""), \
                patch.object(version_map, "load", return_value=SimpleNamespace(
                    by_pal={("mp_core", self.name): {"size": 12}})), \
                patch.object(c_function_slice, "slice_text_function", side_effect=slicer) as cut, \
                patch.object(level_symbols, "read_object", return_value=self.function(12, 8)):
            return c_objects.compile_one(item, options, "unused", run=run)[1:], runs, cut

    @unittest.skipUnless(ELFTOOLS, "slicing needs pyelftools")
    def test_core_block_matching_only_in_its_whole_file_keeps_the_slice(self):
        miss = self.name + ": 3 diff\n"
        (obj, why), runs, cut = self.compile_with([miss, miss, self.name + ": MATCH\n"])
        self.assertEqual(why, "ok")
        self.assertEqual(runs[-1], str(ROOT / self.source))
        cut.assert_called_once_with(obj, obj, self.name, 12, calls_out=True, function_addends=True)

    @unittest.skipUnless(ELFTOOLS, "slicing needs pyelftools")
    def test_core_block_matching_alone_does_not_compile_its_whole_file(self):
        (obj, why), runs, cut = self.compile_with([self.name + ": MATCH\n"])
        self.assertEqual((why, len(runs)), ("ok", 1))
        cut.assert_not_called()

    @unittest.skipUnless(ELFTOOLS, "slicing needs pyelftools")
    def test_whole_file_without_a_slice_is_not_kept(self):
        miss = self.name + ": 3 diff\n"

        def refuse(*args, **kwargs):
            raise ValueError("a relocation depends on .text outside the isolated function")

        (obj, why), _, _ = self.compile_with([miss, miss, self.name + ": MATCH\n"], refuse)
        self.assertEqual(obj, "-")
        self.assertIn("no slice", why)

    def test_four_aligned_exact_object_links_without_a_copy(self):
        pieces, _, dropped, copy = self.pieces(0x380004, {"func.o": self.function(12, 4)}, lambda *a: {})
        self.assertEqual(dropped, [])
        self.assertEqual(Path(pieces[0x380004][0]).name, "func.o")
        copy.assert_not_called()

    def test_eight_aligned_exact_object_still_gets_an_aligned_copy(self):
        pieces, _, dropped, copy = self.pieces(0x380004, {"func.o": self.function(16, 8)}, lambda *a: {})
        self.assertEqual(dropped, [])
        self.assertEqual(Path(pieces[0x380004][0]).name, self.name + ".o")
        copy.assert_called_once()

    def test_whole_file_clears_the_standalone_record(self):
        objects = {"func.o": self.function(8, 8), "file.o": self.function(16, 8)}

        def derive(text, retail, relocs, address, gp):
            if len(text) == 8:
                raise level_symbols.Differ(0, "instruction differs")
            return {}

        files = [("mp_core", self.source, 0x380000, 0x380000, "file.o", [self.name])]
        pieces, _, dropped, _ = self.pieces(0x380000, objects, derive, files)
        self.assertEqual(dropped, [])
        self.assertEqual(pieces[0x380000][3], [self.name])

    def test_standalone_record_stays_without_a_whole_file(self):
        def derive(*args):
            raise level_symbols.Differ(0, "instruction differs")

        pieces, _, dropped, _ = self.pieces(0x380000, {"func.o": self.function(8, 8)}, derive)
        self.assertEqual(pieces, {})
        self.assertEqual([(a, n) for a, n, _ in dropped], [(0x380000, self.name)])


if __name__ == "__main__":
    unittest.main()
