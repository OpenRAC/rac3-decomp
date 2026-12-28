"""Unit tests for tools/ that need no toolchain and no game data.

  python3 -m unittest discover -s tests
"""
import importlib.util
import hashlib
import os
import re
import sys
import tempfile
import json
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests"))

import build_text  # noqa: E402
import check_repository  # noqa: E402
import ee29  # noqa: E402
import ee296  # noqa: E402
import eeas  # noqa: E402
import gen_bytematch_names  # noqa: E402
import srcfiles  # noqa: E402
import targets  # noqa: E402

SHA1 = {
    "frontbin": "5a7ff1fe9c73a63c6ce6fe7b5f80cd7cab3aa553",
    "boot_elf": "e0a4e82e9a363a64db5a555db8c8f927ef58c3d8",
    "i5bootn": "c1166658edad1b6b04b7671af77fff53f2560e71",
}


class TargetsTest(unittest.TestCase):
    def test_three_programs_and_their_sha1s(self):
        self.assertEqual(set(targets.TARGETS), set(SHA1))
        for name, sha1 in SHA1.items():
            self.assertEqual(targets.TARGETS[name].sha1, sha1)

    def test_tables_exist(self):
        for t in targets.TARGETS.values():
            for attr in ("files", "parts", "divs_nops", "sq_ra_funcs", "symbol_addrs",
                         "symbols_resolved", "yaml", "ld"):
                self.assertTrue(os.path.isfile(t.path(attr)), f"{t.name}.{attr}: {getattr(t, attr)}")

    def test_yaml_names_the_same_sha1(self):
        for t in targets.TARGETS.values():
            with open(t.path("yaml")) as f:
                yaml_text = f.read()
            m = re.search(r"^sha1:\s*([0-9A-Fa-f]{40})", yaml_text, re.M)
            self.assertIsNotNone(m, t.yaml)
            self.assertEqual(m.group(1).lower(), t.sha1)

    def test_units_do_not_overlap(self):
        for t in targets.TARGETS.values():
            spans = sorted((u.start, u.end) for u in t.units)
            for (_, end), (start, _) in zip(spans, spans[1:]):
                self.assertLessEqual(end, start, t.name)

    def test_from_argv_strips_the_option(self):
        argv = ["tool", "--target", "boot_elf", "x"]
        old = os.environ.get("UYA_TARGET")
        try:
            t = targets.from_argv(argv)
            self.assertEqual(t.name, "boot_elf")
            self.assertEqual(argv, ["tool", "x"])
            argv = ["tool", "--target=i5bootn"]
            self.assertEqual(targets.from_argv(argv).name, "i5bootn")
        finally:
            if old is None:
                os.environ.pop("UYA_TARGET", None)
            else:
                os.environ["UYA_TARGET"] = old

    def test_for_function_address(self):
        names = {t.name for t in targets.for_function_address(0x116F80)}
        self.assertEqual(names, {"boot_elf"})


class SourceListTest(unittest.TestCase):
    def test_file_lists_are_sorted_and_in_their_units(self):
        for t in targets.TARGETS.values():
            files = srcfiles.read_file_list(t.path("files"))
            self.assertTrue(files, t.name)
            starts = [s for _, s in files]
            self.assertEqual(starts, sorted(starts), t.name)
            for rel, start in files:
                self.assertIsNotNone(t.unit_for(start), f"{t.name}: {rel} at 0x{start:X}")

    def test_file_for_address(self):
        files = [("a.c", 0x100), ("b.c", 0x200)]
        self.assertEqual(srcfiles.file_for_address(files, 0x1FF), "a.c")
        self.assertEqual(srcfiles.file_for_address(files, 0x200), "b.c")

    def test_asm_label_declares_its_c_name(self):
        st = 'extern s32 func_003E9808_a003B5C10(s32) __asm__("func_003E9808");'
        self.assertEqual(srcfiles.declared_names(st), {"func_003E9808_a003B5C10"})

    def test_refresh_keeps_a_prelude_without_section(self):
        import split_text
        text = ('#include "common.h"\n\ntypedef struct { s32 a; } T_1;\nextern T_1 D_00100000;\n'
                '/* localdecomp:start func_00100000 */\ns32 func_00100000(void) { return D_00100000.a; }\n'
                '/* localdecomp:end func_00100000 */\n')
        prelude, _, chunks = srcfiles.split_file(split_text.with_section(text))
        out = split_text.render([], chunks, prelude)
        self.assertIn("typedef struct { s32 a; } T_1;", out)
        self.assertIn(srcfiles.EXT_BEGIN, out)


class FlagTableTest(unittest.TestCase):
    def write(self, text):
        fd, path = tempfile.mkstemp(suffix=".txt")
        with os.fdopen(fd, "w") as f:
            f.write(text)
        self.addCleanup(os.remove, path)
        return path

    def test_read_parts_and_lookup(self):
        parts = build_text.read_parts(self.write(
            "# comment\n00100000 -O2 -G8\n00100010 -O2 -G8 @ps2as  # one function\n00100018 -O2 -G8\n"))
        self.assertEqual(build_text.flags_for(parts, 0x100004), ["-O2", "-G8"])
        self.assertEqual(build_text.flags_for(parts, 0x100010), ["-O2", "-G8", "@ps2as"])
        self.assertEqual(build_text.flags_for(parts, 0x100018), ["-O2", "-G8"])

    def test_file_slices_group_runs_of_equal_flags(self):
        parts = [(0x0, ["-O2"]), (0x20, ["-O1"]), (0x40, ["-O2"])]
        chunks = [(0x0, 1, ""), (0x10, 2, ""), (0x20, 3, ""), (0x40, 4, ""), (0x50, 5, "")]
        self.assertEqual(build_text.file_slices(chunks, parts),
                         [(["-O2"], [0, 1]), (["-O1"], [2]), (["-O2"], [3, 4])])

    def test_pseudo_flags(self):
        cc = os.path.join("tc", "bin", "ee-gcc2953.exe")
        out = build_text.expand_flags(["-O2", "@ps2as", "@ee29"], cc)
        self.assertEqual(out[0], "-O2")
        self.assertTrue(out[1].startswith("-B") and out[1].endswith("Ps2Ee"))
        self.assertIn("-DNO_MACRO_INC", out)
        self.assertNotIn("@ee29", out)
        self.assertTrue(ee29.wanted(["-O2", "@ee29"]))
        self.assertFalse(ee29.wanted(["-O2"]))

    @unittest.skipIf(os.name == "nt", "Windows launches the compiler directly")
    def test_ee29_runner_override_changes_the_compile_key(self):
        with tempfile.TemporaryDirectory() as d:
            sdk = Path(d)
            (sdk / "lib" / "gcc-lib" / "ee" / "test").mkdir(parents=True)
            (sdk / "bin").mkdir()
            native = sdk / "bin" / "ee-gcc"
            native.touch()
            source = sdk / "probe.c"
            source.write_text("int probe(void) { return 7; }\n")
            with patch.dict(os.environ, {"UYA_EE29_RUNNER": "alternate-runner"}):
                self.assertEqual(ee29.command(d, "regular-runner")[0], str(native))
            (sdk / "bin" / "ee-gcc.exe").touch()
            with patch.object(build_text, "EE29", d), patch.object(build_text, "RUNNER", "regular-runner"):
                with patch.object(build_text.CACHE, "enabled", True):
                    inputs = ("cc", ["@ee29"], [], [], [], str(source), str(source.with_suffix(".s")))
                    with patch.dict(os.environ, {"UYA_EE29_RUNNER": ""}):
                        self.assertEqual(ee29.command(d, "regular-runner")[0], "regular-runner")
                        regular = build_text.compile_key(*inputs).hexdigest()
                    with patch.dict(os.environ, {"UYA_EE29_RUNNER": "alternate-runner"}):
                        self.assertEqual(ee29.command(d, "regular-runner")[0], "alternate-runner")
                        self.assertNotEqual(build_text.compile_key(*inputs).hexdigest(), regular)

    def test_ee29_fixed_cc1_is_a_copy_and_only_of_the_known_compiler(self):
        with tempfile.TemporaryDirectory() as d:
            lib, out = Path(d) / "lib", Path(d) / "out"
            lib.mkdir()
            self.assertIsNone(ee29.fixed_cc1(str(lib), str(out)))
            before = b"head" + ee29.CC1_OLD + b"tail"
            after = b"head" + ee29.CC1_NEW + b"tail"
            (lib / "cc1.exe").write_bytes(before)
            self.assertIsNone(ee29.fixed_cc1(str(lib), str(out)))
            with patch.object(ee29, "CC1_OFFSET", 4), \
                    patch.object(ee29, "CC1_ORIGINAL_SHA1", hashlib.sha1(before).hexdigest()), \
                    patch.object(ee29, "CC1_FIXED_SHA1", hashlib.sha1(after).hexdigest()):
                folder = Path(ee29.fixed_cc1(str(lib), str(out)))
                self.assertEqual(ee29.fixed_cc1(str(lib), str(out)), str(folder))
            self.assertEqual((folder / "cc1.exe").read_bytes(), after)
            self.assertEqual((lib / "cc1.exe").read_bytes(), before)
            self.assertEqual([p.name for p in folder.iterdir()], ["cc1.exe"])

    def test_ee29_revision_01_preprocesses_before_using_the_selected_compiler(self):
        with tempfile.TemporaryDirectory() as d:
            sdk = Path(d)
            backend = sdk / "991111-01"
            backend.mkdir()
            driver = ["runner", "ee-gcc.exe", "-Bstock/"]
            flags = [ee29.FLAG, ee29.REVISION_01, "-O2", "-G0", "-mgas", "-msplit-addresses"]
            args = (driver, flags, ["-I", "include"], "src.c", "out.s", "temp.i", d)
            with self.assertRaisesRegex(FileNotFoundError, "cc1.exe"):
                ee29.compile_commands(*args)
            (backend / "cc1.exe").touch()
            cpp, cc = ee29.compile_commands(*args)
            self.assertEqual(cpp, driver + ["-E", "-O2", "-G0", "-mgas", "-msplit-addresses",
                                            "-I", "include", "-o", "temp.i", "src.c"])
            self.assertEqual(cc[:len(driver) + 4],
                             driver + ["-B" + backend.as_posix() + "/", "-x", "cpp-output", "-S"])
            self.assertEqual(cc[-3:], ["-o", "out.s", "temp.i"])
            self.assertEqual(build_text.expand_flags(flags, "ee-gcc"), flags[2:])
            plain = ee29.compile_commands(driver, flags[:1] + flags[2:], [],
                                          "src.c", "out.s", "unused", d)
            self.assertEqual(plain, [driver + ["-S"] + flags[2:] + ["-o", "out.s", "src.c"]])

    def test_ee296_options(self):
        # @ee296 (tools/ee296.py): dropped from the SN driver's options, kept for the assembler choice;
        # cpp0 gets -I/-D and __OPTIMIZE__, cc1 the rest, nobody -B or -Wa
        cc = os.path.join("tc", "bin", "ee-gcc2953.exe")
        out = build_text.expand_flags(["@ee296", "@newas", "-O2", "-G0"], cc)
        self.assertNotIn("@ee296", out)
        self.assertTrue(out[0].startswith("-B") and out[1:] == ["-O2", "-G0"])
        self.assertTrue(ee296.wanted(["@ee296", "-O2"]))
        self.assertFalse(ee296.wanted(["@ee29", "-O2"]))
        cpp, cc1 = ee296.split_flags(["@ee296", "@newas", "-O2", "-G0"],
                                     ["-I", "include", "-I", ".", "-Wa,-I,include", "-DX=1", "-Btc/bin/ee-"])
        self.assertEqual(cpp, ["-I", "include", "-I", ".", "-DX=1", "-D__OPTIMIZE__"])
        self.assertEqual(cc1, ["-O2", "-G0"])
        self.assertIn("-DNO_MACRO_INC", ee296.split_flags(["@ee296", "@ps2as", "-O0"])[0])
        self.assertNotIn("-D__OPTIMIZE__", ee296.split_flags(["@ee296", "-O0"])[0])

    def test_eeas_options(self):
        # @eeas (tools/eeas.py): dropped from the driver's options and from Sony's compilers' options,
        # the assembler gets what the driver's specs would give it, plus the project's -Wa options
        cc = os.path.join("tc", "bin", "ee-gcc2953.exe")
        self.assertEqual(build_text.expand_flags(["@ee296", "@eeas", "-O2", "-G0"], cc), ["-O2", "-G0"])
        self.assertTrue(eeas.wanted(["@ee29", "@eeas", "-O2"]))
        self.assertFalse(eeas.wanted(["@ee29", "@newas", "-O2"]))
        self.assertEqual(ee29.compile_flags(["@ee29", "@eeas", "-O2", "-G8"]), ["-O2", "-G8"])
        self.assertEqual(ee296.split_flags(["@ee296", "@eeas", "-O2", "-G0"])[1], ["-O2", "-G0"])
        self.assertEqual(eeas.as_options(["@ee296", "@eeas", "-O2", "-G0"]), ["-G0", "-EL", "-O2", "-mabi=eabi"])
        self.assertEqual(eeas.as_options(["@ee29", "-O2", "-G8", "-fno-strict-aliasing"],
                                         ["-I", "include", "-Wa,-I,include,-mips3,-mcpu=5900,-mabi=eabi"]),
                         ["-G8", "-EL", "-O2", "-mabi=eabi", "-I", "include", "-mips3", "-mcpu=5900", "-mabi=eabi"])
        self.assertEqual(eeas.as_options(["-O1"]), ["-EL", "-O2", "-mabi=eabi"])
        self.assertEqual(eeas.as_options(["-O3", "-G4"]), ["-G4", "-EL", "-O3", "-mabi=eabi"])
        for o in ("-O0", "-Os"):
            self.assertEqual(eeas.as_options([o]), ["-EL", "-mabi=eabi"])

    def test_eeas_one_assembler(self):
        eeas.check_flags(["@ee29", "@eeas", "-O2"])
        eeas.check_flags(["@ee296", "@newas", "-O2"])
        for other in ("@newas", "@ps2as"):
            with self.assertRaises(ValueError):
                eeas.check_flags(["@ee296", "@eeas", other, "-O2"])

    def test_eeas_program(self):
        with tempfile.TemporaryDirectory() as d:
            prog = os.path.join(d, "ee-as")
            with open(prog, "w"):
                pass
            with patch.dict(os.environ, {"UYA_EEAS": prog}):
                self.assertEqual(eeas.program(), prog)
            with patch.dict(os.environ, {}, clear=True):
                self.assertEqual(eeas.program(prog), prog)
                with self.assertRaisesRegex(FileNotFoundError, "UYA_EEAS"):
                    eeas.program()
                with self.assertRaises(FileNotFoundError):
                    eeas.program(os.path.join(d, "missing"))
            # the overlapping-memcpy fix: any other file passes the check, and only the shipped
            # binary can be patched (the patch is the same length as what it replaces)
            eeas.check_program(prog)
            with self.assertRaises(SystemExit):
                eeas.patch(prog)
            self.assertFalse(os.path.exists(prog + ".orig"))
            self.assertEqual(len(eeas.PATCH_OLD), len(eeas.PATCH_NEW))

    @unittest.skipUnless(importlib.util.find_spec("elftools") and importlib.util.find_spec("capstone"),
                         "tools/check.py needs pyelftools and capstone")
    def test_check_as_override(self):
        # check.py --as eeas / --flags=@eeas: Sony's assembler in place of the file's
        import check
        self.assertEqual(check.apply_overrides(["@ee296", "@newas", "-O2", "-G0"], None, "eeas"),
                         ["@ee296", "-O2", "-G0", "@eeas"])
        self.assertEqual(check.apply_overrides(["@ee29", "@eeas", "-O2"], None, "newas"),
                         ["@ee29", "-O2", "@newas"])
        self.assertEqual(check.apply_overrides(["@ee29", "@eeas", "-O2"], None, "default"), ["@ee29", "-O2"])
        self.assertNotIn("@eeas", " ".join(check.expand(["@ee29", "@eeas", "-O2"], "tc")))

    @unittest.skipUnless(importlib.util.find_spec("elftools") and importlib.util.find_spec("capstone"),
                         "tools/check.py needs pyelftools and capstone")
    def test_check_disassembles_vu0_load_and_store(self):
        import check
        self.assertEqual(check.dis(0xD8BFFFF0), "lqc2 $vf31, -0x10($a1)")
        self.assertEqual(check.dis(0xF8A30020), "sqc2 $vf3, 0x20($a1)")

    def test_every_flag_table_parses(self):
        for t in targets.TARGETS.values():
            parts = build_text.read_parts(t.path("parts"))
            self.assertTrue(parts, t.name)
            for _, flags in parts:
                eeas.check_flags(flags)
        # the level code's table (tools/level_tree.py): one assembler per file too
        for line in (ROOT / "config" / "levels" / "text_parts.txt").read_text().splitlines():
            if line.strip() and not line.startswith("#"):
                eeas.check_flags(line.split("\t", 1)[1].split())


class EntryPointTest(unittest.TestCase):
    def test_old_names_are_the_new_modules(self):
        import todo
        import triage
        self.assertIs(triage, todo)
        for old, new in (("try_func", "check"), ("triage", "todo")):
            text = (ROOT / "tools" / (old + ".py")).read_text()
            self.assertIn('run_path(os.path.join(_HERE, "%s.py"), run_name="__main__")' % new, text)
            self.assertTrue((ROOT / "tools" / (new + ".py")).is_file())

    def test_progress_report_is_current(self):
        import progress
        rep, rows = progress.report()
        progress.add_data(rep, "pal")
        self.assertEqual((ROOT / "progress" / "report.json").read_text(), json.dumps(rep, indent=1) + "\n")
        self.assertEqual(rep["measures"]["total_functions"], sum(sum(c.values()) for _, c in rows))

    def test_progress_table(self):
        import progress
        row = {"C": 6, "ASM_FUNC": 1, "LINKER_REMNANT": 1, "DNAS_KEY_TABLE": 1, "INCLUDE_ASM": 2}
        text = progress.text_table([("frontbin", row)])
        self.assertIn("| frontbin | 11 | 9 (81.8%) | 6 | 1 | 1 | 1 | 2 |", text)

    def test_one_flag_line_per_source_file(self):
        import srcfiles
        for name, t in targets.TARGETS.items():
            starts = [s for _, s in srcfiles.read_file_list(t.path("files"))]
            with open(t.path("parts")) as f:
                lines = [int(l.split()[0], 16) for l in f if l.split("#", 1)[0].strip()]
            self.assertEqual(sorted(lines), sorted(starts), name)

    def test_readme_takes_progress_from_bytematch(self):
        # The README shows ByteMatch's badges only, so progress never needs a README commit.
        text = (ROOT / "README.md").read_text()
        self.assertIn("bytematch.dev/OpenRAC/rac3-decomp.svg", text)
        self.assertNotIn("<!-- progress", text)


class ByteMatchNamesTest(unittest.TestCase):
    def test_source_owners_exclude_references(self):
        with tempfile.TemporaryDirectory() as directory:
            source = Path(directory)
            (source / "functions.c").write_text(
                "extern void func_00300000(void);\n"
                "/* localdecomp:start func_L01_00300100 */\n"
                "void func_L01_00300100(void) { func_00300000(); }\n"
                "/* localdecomp:end func_L01_00300100 */\n"
                'INCLUDE_ASM("path", func_L01_00300200);\n'
                'ASM_FUNC("path", func_00300300);\n'
                'LINKER_REMNANT("path", func_00300400);\n'
                'DNAS_KEY_TABLE("path", func_L39_00300480);\n',
                newline="\n",
            )
            (source / "functions.s").write_text(
                ".globl func_00300500\n"
                "func_00300600:\n"
                "    jal func_00300700\n",
                newline="\n",
            )
            with patch.object(gen_bytematch_names, "SRC", source):
                self.assertEqual(
                    gen_bytematch_names.source_names(),
                    {"func_L01_00300100", "func_L01_00300200", "func_00300300",
                     "func_00300400", "func_L39_00300480", "func_00300600"},
                )


class RepositoryCheckTest(unittest.TestCase):
    def test_tables_check_passes(self):
        errors = []
        check_repository.check_tables(errors)
        self.assertEqual(errors, [])

    def test_game_data_check_flags_an_elf(self):
        with tempfile.TemporaryDirectory() as d:
            Path(d, "x.txt").write_bytes(b"\x7fELF\x01\x01")
            Path(d, "frontbin.elf").write_bytes(b"")
            old_root, old_list = check_repository.ROOT, check_repository.tracked_files
            check_repository.ROOT = Path(d)
            check_repository.tracked_files = lambda: ["x.txt", "frontbin.elf"]
            try:
                errors = []
                check_repository.check_game_data(errors)
            finally:
                check_repository.ROOT, check_repository.tracked_files = old_root, old_list
            self.assertTrue(any("x.txt" in e and "ELF" in e for e in errors), errors)
            self.assertTrue(any("frontbin.elf" in e for e in errors), errors)


class GpTest(unittest.TestCase):
    """config/gp.tsv (tools/gp.py): each program's $gp, and the sda names' values."""

    def test_table_has_every_program(self):
        import gp
        import levels
        table = gp.read_table()
        for version, path in (("pal", "config/levels/levels.tsv"), ("us", "config/us/levels/levels.tsv")):
            rows = levels.read_table(os.path.join(ROOT, path))
            for program in ["frontbin", "boot_elf"] + [levels.target_name(r["number"]) for r in rows]:
                self.assertIn((version, program), table)
            for r in rows:
                want = gp.STORY_GP if r["number"] < 39 else None
                if want is not None:
                    self.assertEqual(table[(version, levels.target_name(r["number"]))], want)
        self.assertEqual(table[("pal", "boot_elf")], gp.STORY_GP)
        self.assertEqual({table[("pal", "level_%02d" % n)] for n in range(39, 54)}, {0x247FC0})
        self.assertEqual({table[("us", "level_%02d" % n)] for n in range(39, 56)}, {0x248140})

    def test_sda_value(self):
        import gp
        self.assertEqual(gp.sda_value("D_001DA700_sda", gp.STORY_GP), 0x1DA700)
        self.assertEqual(gp.sda_value("D_001DA700_sda", 0x247FC0), 0x245E10)
        self.assertIsNone(gp.sda_value("D_001DA700", 0x247FC0))
        self.assertIsNone(gp.sda_value("D_L39_001DA700_sda", 0x247FC0))

    def test_globals_kinds(self):
        import level_globals as lg
        self.assertEqual([lg.kind(n) for n in ("D_001DA700_sda", "D_L39_00245E10", "D_001D4BE0",
                                               "D_L39_0024D490_b")], ["sda", "level", "core", "alias"])

    def test_level_names_follow_the_levels_gp(self):
        import level_symbols as ls
        rows = [("func_L39_00500000", "levels", 8, 0, 0, [(39, 0x500000)])]
        mp, story = ls.Level(39, rows, 0x247FC0), ls.Level(1, rows, 0x1DC8B0)
        self.assertEqual(mp.expected("D_001DA700_sda"), 0x245E10)
        self.assertEqual(story.expected("D_001DA700_sda"), 0x1DA700)
        self.assertEqual(mp.expected("D_001DA700"), 0x1DA700)      # a plain name states its address
        self.assertEqual(mp.expected("func_L39_00500000"), 0x500000)


class LevelCodeTest(unittest.TestCase):
    """tools/level_symbols.py and tools/level_tree.py: level C's names, from synthetic words."""

    @staticmethod
    def words(*ws):
        import struct
        return struct.pack("<%dI" % len(ws), *ws)

    def test_derive_reads_values_from_relocations(self):
        import level_symbols as ls
        # lui $5, %hi(D); addiu $5, $5, %lo(D); jal f; sw $0, %gp_rel(G)($gp)
        mine = self.words(0x3C050000, 0x24A50000, 0x0C000000, 0xAF800000)
        theirs = self.words(0x3C050024, 0x24A52930, 0x0C0F1B7C, 0xAF80FDF8)
        relocs = [(0, ls.R_MIPS_HI16, "D"), (4, ls.R_MIPS_LO16, "D"), (8, ls.R_MIPS_26, "f"),
                  (12, ls.R_MIPS_GPREL16, "G")]
        v = ls.derive(mine, theirs, relocs, 0x3C6F48, 0x1DC8B0)
        self.assertEqual(v, {"D": 0x242930, "f": 0x3C6DF0, "G": 0x1DC6A8})

    def test_derive_refuses_other_bytes(self):
        import level_symbols as ls
        with self.assertRaises(ls.Differ) as e:
            ls.derive(self.words(0x27BDFFF0, 0x0C000000), self.words(0x27BDFFE0, 0x0C000001),
                      [(4, ls.R_MIPS_26, "f")], 0x300000, 0)
        self.assertEqual(e.exception.offset, 0)
        with self.assertRaises(ls.Differ):         # one name, two values
            ls.derive(self.words(0x0C000000, 0x0C000000), self.words(0x0C000001, 0x0C000002),
                      [(0, ls.R_MIPS_26, "f"), (4, ls.R_MIPS_26, "f")], 0x300000, 0)

    def test_jump_table_must_be_the_levels(self):
        import level_symbols as ls
        # two entries into an object placed at 0x3F79D8, then the .align's zero words
        sec = {"name": ".rodata", "data": self.words(0x560, 0x5EC, 0, 0), "align": 16,
               "relocs": [(0, ls.R_MIPS_32, "\u00a7.text"), (4, ls.R_MIPS_32, "\u00a7.text")]}
        level = [(0x2BB8C0, self.words(7, 7, 7, 7, 0x3F7F38, 0x3F7FC4, 0, 0, 9))]
        ls.jump_table(sec, 0x2BB8D0, 0x3F79D8, 0x1000, level)
        for bad in ([(0x2BB8C0, self.words(7, 7, 7, 7, 0x3F7F38, 0x3F7FC0, 0, 0, 9))],    # an entry
                    [(0x2BB8C0, self.words(7, 7, 7, 7, 0x3F7F38, 0x3F7FC4, 0, 1, 9))],    # padding
                    [(0x2BB8C0, self.words(7, 7, 7, 7, 0x3F7F38))]):                      # outside
            with self.assertRaises(ValueError):
                ls.jump_table(sec, 0x2BB8D0, 0x3F79D8, 0x1000, bad)
        with self.assertRaises(ValueError):          # not 16-aligned
            ls.jump_table(sec, 0x2BB8D4, 0x3F79D8, 0x1000, level)

    def test_split_data_around_a_table(self):
        import level_symbols as ls
        text = ('.include "macro.inc"\n\n.section .data, "wa"\n\n'
                'dlabel D_A\n    /* 0 002BB8C8 01000000 */ .word 0x00000001\n'
                '    /* 4 002BB8CC 02000000 */ .word 0x00000002\nenddlabel D_A\n\n'
                'nonmatching jtbl_002BB8D0\n\ndlabel jtbl_002BB8D0\n'
                '    /* 8 002BB8D0 387F3F00 */ .word 0x003F7F38\n'
                '    /* C 002BB8D4 00000000 */ .word 0x00000000\nenddlabel jtbl_002BB8D0\n\n'
                'dlabel D_B\n    /* 10 002BB8D8 03000000 */ .word 0x00000003\nenddlabel D_B\n')
        pieces, aliases = ls.split_data(text, {0x2BB8D0: (8, "x.o(.rodata);")})
        self.assertEqual([k for k, _ in pieces], ["asm", "c", "asm"])
        self.assertEqual(pieces[1][1], "x.o(.rodata);")
        self.assertIn("D_A", pieces[0][1])
        self.assertNotIn("jtbl_002BB8D0", pieces[0][1] + pieces[2][1])
        self.assertTrue(pieces[2][1].startswith('.include "macro.inc"'))
        self.assertIn("0x00000003", pieces[2][1])
        self.assertEqual(aliases, {"jtbl_002BB8D0": 0x2BB8D0})
        with self.assertRaises(ValueError):          # the span ends inside an item
            ls.split_data(text, {0x2BB8D0: (6, "x.o(.rodata);")})
        with self.assertRaises(ValueError):          # no item starts there
            ls.split_data(text, {0x2BB8D2: (8, "x.o(.rodata);")})

    def test_split_data_table_read_as_strings(self):
        # splat can write a table's words as strings, one over two lines (level 23's 0x2C00A0)
        import level_symbols as ls
        text = ('.include "macro.inc"\n\n.section .data, "wa"\n\n'
                'dlabel D_A\n    /* 0 002C0098 01000000 */ .word 0x00000001\n'
                '    /* 4 002C009C 02000000 */ .word 0x00000002\nenddlabel D_A\n.align 3\n'
                '    /* 8 002C00A0 */ .asciz "(E:"\n    /* 28453A00 */\n.align 2\n'
                '    /* C 002C00A4 */ .ascii "\\x8C"\n                      .asciz "F:"\n'
                '    /* 8C463A00 */\n.align 2\n'
                '    /* 10 002C00A8 CC493A00 */ .word 0x003A49CC\n'
                '    /* 14 002C00AC A8483A00 */ .word 0x003A48A8\n'
                'dlabel D_B\n    /* 18 002C00B0 03000000 */ .word 0x00000003\nenddlabel D_B\n')
        pieces, _ = ls.split_data(text, {0x2C00A0: (0x10, "x.o(.rodata);")})
        self.assertEqual([k for k, _ in pieces], ["asm", "c", "asm"])
        self.assertNotIn('"F:"', pieces[0][1] + pieces[2][1])
        self.assertIn("0x00000003", pieces[2][1])

    def test_split_data_after_a_table_ending_4_mod_8(self):
        import level_symbols as ls
        text = ('.include "macro.inc"\n\n.section .data, "wa"\n\n.align 3\n'
                'dlabel jtbl_002BB8D0\n    /* 8 002BB8D0 387F3F00 */ .word 0x003F7F38\n'
                '    /* C 002BB8D4 CDCDCDCD */ .word 0xCDCDCDCD\nenddlabel jtbl_002BB8D0\n\n.align 3\n'
                'dlabel D_B\n    /* 10 002BB8D8 03000000 */ .word 0x00000003\nenddlabel D_B\n')
        pieces, _ = ls.split_data(text, {0x2BB8D0: (4, "x.o(.rodata);")})
        self.assertEqual([k for k, _ in pieces], ["c", "asm4", "asm"])
        self.assertIn("0xCDCDCDCD", pieces[1][1])
        self.assertTrue(pieces[1][1].startswith('.include "macro.inc"'))
        self.assertNotIn(".align", pieces[1][1])
        self.assertIn(".text", pieces[1][1])
        self.assertIn("0x00000003", pieces[2][1])

    def test_split_data_fill_word_between_two_tables(self):
        import level_symbols as ls
        text = ('.include "macro.inc"\n\n.section .data, "wa"\n\n.align 3\n'
                'dlabel jtbl_002BB8D0\n    /* 8 002BB8D0 387F3F00 */ .word 0x003F7F38\n'
                'enddlabel jtbl_002BB8D0\n\n.align 3\n'
                '    /* C 002BB8D4 CDCDCDCD */ .word 0xCDCDCDCD\n'
                'dlabel jtbl_002BB8D8\n    /* 10 002BB8D8 407F3F00 */ .word 0x003F7F40\n'
                'enddlabel jtbl_002BB8D8\n')
        pieces, _ = ls.split_data(text, {0x2BB8D0: (4, "x.o(.rodata);"), 0x2BB8D8: (4, "y.o(.rodata);")})
        self.assertEqual([k for k, _ in pieces], ["c", "asm4", "c"])
        self.assertIn("0xCDCDCDCD", pieces[1][1])
        self.assertNotIn(".align", pieces[1][1])
        self.assertIn(".text", pieces[1][1])

    def test_expected_values(self):
        import level_symbols as ls
        rows = [("func_L01_00301558", "shared", 8, "", False, [(1, 0x301558), (5, 0x304500)]),
                ("func_003820F0", "frontbin", 8, "", False, [(1, 0x3F27B0), (5, 0x3EC770)])]
        level = ls.Level(5, rows)
        self.assertEqual(level.expected("func_L01_00301558"), 0x304500)
        self.assertEqual(level.expected("fe_func_003820F0"), 0x3EC770)
        self.assertEqual(level.expected("D_L05_001E0000"), 0x1E0000)
        self.assertIsNone(level.expected("D_L01_001E0000"))
        self.assertEqual(level.expected("D_00143950"), 0x143950)

    def test_tree_names_and_padding(self):
        import level_tree
        fe = {"func_003820F0"}
        self.assertEqual(level_tree.level_names("func_003820F0(); func_L01_003820F0(); fe_func_003820F0();", fe),
                         "fe_func_003820F0(); func_L01_003820F0(); fe_func_003820F0();")
        self.assertEqual(level_tree.text_padding(0x1000, 0x1C, 0x1020), 0)    # gcc's one nop
        self.assertEqual(level_tree.text_padding(0x1000, 0x1C, 0x1030), 4)
        self.assertEqual(level_tree.text_padding(0x1000, 0x18, 0x1018), 0)

    def test_alignment_nop_before_fill(self):
        import level_tree
        word = lambda *w: b"".join(x.to_bytes(4, "little") for x in w)
        # 0x1000: three code words, 0x100C: a zero word, 0x1010..0x1020: the linker's fill, 0x1020: the next file
        level_tree._RETAIL[99] = (0x1000, word(1, 2, 3, 0, *([0xCDCDCDCD] * 4)))
        try:
            self.assertEqual(level_tree.alignment_nop(99, 0x1000, 0x0C), 1)
            self.assertEqual(level_tree.fill_words(99, 0x1000, 0x0C, 0x1020), 0)
            self.assertEqual(level_tree.fill_words(99, 0x1000, 0x10, 0x1020), 4)
            self.assertEqual(level_tree.alignment_nop(99, 0x1000, 0x08), 0)     # ends 8-aligned
            level_tree._RETAIL[99] = (0x1000, word(1, 2, 3, 0xCDCDCDCD, 0xCDCDCDCD))
            self.assertEqual(level_tree.alignment_nop(99, 0x1000, 0x0C), 0)     # fill right at the end
            self.assertEqual(level_tree.fill_words(99, 0x1000, 0x0C, 0x1018), 2)
        finally:
            del level_tree._RETAIL[99]

    def test_zero_words_before_fill(self):
        import level_tree
        word = lambda *w: b"".join(x.to_bytes(4, "little") for x in w)
        # 0x1000: one code word, 0x1004..0x101C: six zero words, 0x101C: one fill word, 0x1020: the next file
        level_tree._RETAIL[99] = (0x1000, word(1, *([0] * 6), 0xCDCDCDCD))
        try:
            self.assertEqual(level_tree.zero_words(99, 0x1000, 0x04, 0x1020), 6)
            self.assertEqual(level_tree.fill_words(99, 0x1000, 0x04 + 6 * 4, 0x1020), 1)
            self.assertEqual(level_tree.zero_words(99, 0x1000, 0x04, 0x1010), 3)    # stops at the next function
        finally:
            del level_tree._RETAIL[99]

    def test_parse_source(self):
        import level_tree
        text = ('#include "common.h"\r\n\r\nINCLUDE_ASM("asm/levels", func_L01_002F7800);\r\n\r\n'
                '/* localdecomp:start func_L01_002F7808 */\r\nvoid func_L01_002F7808(void) {\r\n}\r\n'
                '/* localdecomp:end func_L01_002F7808 */\r\n')
        with tempfile.TemporaryDirectory(dir=ROOT) as d:
            path = os.path.join(d, "x.c")
            with open(path, "w", newline="") as f:
                f.write(text)
            prelude, chunks = level_tree.parse_source(os.path.relpath(path, ROOT))
        self.assertEqual(prelude, '#include "common.h"\r\n\r\n')
        self.assertEqual([(n, k) for n, k, _ in chunks], [("func_L01_002F7800", "INCLUDE_ASM"),
                                                          ("func_L01_002F7808", "C")])


if __name__ == "__main__":
    unittest.main()


class LevelDivsNopsTest(unittest.TestCase):
    """tools/level_tree.py: the committed level div.s padding table reaches each level's build."""

    def test_rows_of_the_level_only(self):
        import level_tree
        with tempfile.TemporaryDirectory() as d:
            table = os.path.join(d, "divs_nops.txt")
            with open(table, "w") as f:
                f.write("# comment\nfunc_L08_00000010 2 0 1\nfunc_L09_00000020 1\n"
                        "func_L08_00000030\nfunc_U_L08_00000040 2\n")
            rows = level_tree.read_divs_nops(table)
            self.assertEqual(sorted(rows), ["func_L08_00000010", "func_L09_00000020", "func_U_L08_00000040"])
            places = [(0x00400010, ["func_L08_00000010"]), (0x00400030, ["func_L08_00000030"]),
                      (0x00400040, ["func_U_L08_00000040"])]
            level_tree.write_divs_nops(d, 8, places, rows)
            with open(os.path.join(d, "divs_nops.txt")) as f:
                lines = [l for l in f if not l.startswith("#")]
            self.assertEqual(lines, ["func_00400010 2 0 1\n", "func_00400040 2\n"])

    def test_committed_table_parses(self):
        import level_tree
        for name, line in level_tree.read_divs_nops().items():
            self.assertIsNotNone(re.fullmatch(r"func_(?:U_)?L\d\d_[0-9A-F]{8}", name), name)
            self.assertTrue(all(re.match(r"\d+w?$", x) for x in line.split()[1:]), line)


class LevelSqRaTest(unittest.TestCase):
    """The level sq-$ra table: tools/level_tree.py writes each level's copy under its names, and
    tools/asm_filter.py reads the catalogue-name table as it is (check.py, the NTSC-U objects)."""

    def test_rows_of_the_level_only(self):
        import level_tree
        with tempfile.TemporaryDirectory() as d:
            table = os.path.join(d, "sq_ra_funcs.txt")
            with open(table, "w") as f:
                f.write("# comment\nfunc_L08_00000010\nfunc_L09_00000020  # other level\n")
            rows = level_tree.read_sq_ra_funcs(table)
            self.assertEqual(sorted(rows), ["func_L08_00000010", "func_L09_00000020"])
            places = [(0x00400010, ["func_L08_00000010"]), (0x00400030, ["func_L08_00000030"])]
            level_tree.write_sq_ra_funcs(d, 8, places, rows)
            with open(os.path.join(d, "sq_ra_funcs.txt")) as f:
                lines = [l for l in f if not l.startswith("#")]
            self.assertEqual(lines, ["func_00400010\n"])  # under the level's own names

    def test_committed_table_parses(self):
        import level_tree
        for name in level_tree.read_sq_ra_funcs():
            self.assertTrue(re.match(r"func_L\d\d_[0-9A-F]{8}$", name), name)

    def test_filter_reads_the_catalogue_table(self):
        import asm_filter
        old = asm_filter.LEVEL_SQ_RA
        with tempfile.TemporaryDirectory() as d:
            asm_filter.LEVEL_SQ_RA = os.path.join(d, "sq_ra_funcs.txt")
            with open(asm_filter.LEVEL_SQ_RA, "w") as f:
                f.write("# comment\nfunc_L08_00000010\n")
            try:
                self.assertIn("func_L08_00000010", asm_filter.sq_ra_funcs())
                text = ("\t.ent\tfunc_L08_00000010\n"
                        "\tsd\t$31,0($sp)\n\tsq\t$16,16($sp)\n\tsq\t$17,32($sp)\n"
                        "\tld\t$31,0($sp)\n\tlq\t$17,32($sp)\n\tlq\t$16,16($sp)\n"
                        "\t.end\tfunc_L08_00000010\n")
                out = asm_filter.sq_pass(text)
            finally:
                asm_filter.LEVEL_SQ_RA = old
        self.assertIn("sq $16,0($sp)", out)
        self.assertIn("sq $17,16($sp)", out)
        self.assertIn(".word 0x7FBF0020", out)   # sq $31,32($sp): $ra in the highest slot
        self.assertIn(".word 0x7BBF0020", out)

    def test_ra_in_a_delay_slot_under_ps2as(self):
        # Ps2EeAs crashes on a .word in a branch delay slot: there $ra's save is the instruction
        import asm_filter
        lines = ["\t.ent\tf\n", "\tsq\t$16,16($sp)\n", "\t.set\tnoreorder\n", "\tbne\t$17,$0,$L3\n",
                 "\tsd\t$31,0($sp)\n", "\t.set\treorder\n", "\tld\t$31,0($sp)\n", "\tlq\t$16,16($sp)\n",
                 "\t.end\tf\n"]
        ps2 = "".join(asm_filter.sq_rewrite(list(lines), ps2as=True))
        self.assertIn("\tsq $31,16($sp)\n", ps2)
        self.assertIn(".word 0x7BBF0010", ps2)          # the restore is not in a delay slot
        gnu = "".join(asm_filter.sq_rewrite(list(lines)))
        self.assertIn(".word 0x7FBF0010", gnu)


class ShortLoopLiTest(unittest.TestCase):
    """tools/asm_filter.py: an `li` whose low half is zero is one `lui`, so a short loop holding one is
    still padded to retail's 6 words (func_L39_005E0510's `func_003E8630(0x30000, i)` loop: Ps2EeAs
    itself would pad it to 7)."""

    def test_lui_li_counts_one_word(self):
        import asm_filter
        self.assertEqual(asm_filter.insn_count(["\tli\t$4,196608\t\t\t# 0x30000\n"]), 1)
        self.assertIsNone(asm_filter.insn_count(["\tli\t$4,196609\n"]))   # lui + ori: left alone

    def test_short_loop_with_lui_li_is_padded(self):
        import asm_filter
        text = ("\t.set\tnoreorder\n$L5:\n\tjal\tfunc_003E8630\n"
                "\tli\t$4,196608\t\t\t# 0x30000\n\taddiu\t$16,$16,1\n\tslt\t$2,$17,$16\n"
                "\tbeq\t$2,$0,$L5\n\tmove\t$5,$16\n")
        out = asm_filter.filter_asm(text, ps2as=True)
        self.assertIn(".word 0x1040", out)          # the branch written raw, so Ps2EeAs adds no nop
        self.assertNotIn("\tnop\n", out)  # 4 words + branch + slot: already 6, no padding


class SetupLabelsTest(unittest.TestCase):
    """tools/setup_asm.py: an address a call word reaches inside a catalogue row is a branch label for
    splat, not a function start (level 39's DNAS blocks hold words that decode as jals)."""

    def test_calls_inside(self):
        import setup_asm
        JAL = lambda to: 0x0C000000 | ((to >> 2) & 0x3FFFFFF)
        BAL = lambda at, to: 0x04110000 | (((to - at - 4) >> 2) & 0xFFFF)     # bgezal $zero
        base = 0x1000
        words = [JAL(0x1008), JAL(0x1010), BAL(0x1008, 0x100C), 0, JAL(0x1018), 0x1000FFFF, JAL(0x2000), 0x08000406]
        spans = [(0x1000, 0x1010), (0x1010, 0x1018)]
        # 0x1008 and 0x100C are inside the first row; 0x1010 starts a row; 0x1018 and 0x2000 are in none;
        # a branch (0x1000FFFF) or a j (0x08000406, to 0x1018) is no call
        self.assertEqual(setup_asm.calls_inside(words, base, spans), [0x1008, 0x100C])
        self.assertEqual(setup_asm.calls_inside(words, base, []), [])

    def test_setup_symbols(self):
        import setup_asm
        text = setup_asm.setup_symbols({0x1010, 0x1000, 0x1020}, {0x1020}, [0x1008, 0x1010])
        self.assertEqual(text, "func_00001000 = 0x00001000;\nfunc_00001010 = 0x00001010;\n"
                               ".L00001008 = 0x00001008; // type:label\n")
        # without labels the file is what it was before them
        self.assertEqual(setup_asm.setup_symbols({0x1000}, set()), "func_00001000 = 0x00001000;\n")


class LevelBoundariesTest(unittest.TestCase):
    """tools/level_catalogue.py: config/levels/boundaries.tsv's edits change the rows they name
    and the entries their joins take in, and no other row."""

    @staticmethod
    def level(base, words):
        import struct
        return base, struct.pack("<%dI" % len(words), *words)

    def setUp(self):
        import level_catalogue as lc
        self.lc = lc
        JR, NOP, POP = 0x03E00008, 0, 0x27BD0020          # jr $ra, nop, addiu $sp,$sp,0x20
        RET1, RETV = 0x24020001, 0x8C820030              # addiu $v0,$zero,1; lw $v0,0x30($a0)
        FILL = 0xCDCDCDCD
        # level 1: [POP NOP | JR RET1] [JR RETV JR RET1] [JR NOP] [JR (POP)] [JR RET1 FILL ...]
        self.data = {1: self.level(0x1000, [POP, NOP, JR, RET1, JR, RETV, JR, RET1, JR, NOP, JR, POP, NOP, NOP,
                                            0x3C020001, JR, RET1, FILL, JR, RETV]),
                     2: self.level(0x2000, [POP, NOP, JR, RET1, JR, NOP])}
        def place(n, a, size, rem=False):
            base, text = self.data[n]
            return (a, text[a - base:a - base + size], rem, None)
        self.per_level = {1: [place(1, 0x1000, 16), place(1, 0x1010, 16), place(1, 0x1020, 8),
                              place(1, 0x1028, 4), place(1, 0x102C, 4, True), place(1, 0x1038, 16),
                              place(1, 0x1048, 8)],
                          2: [place(2, 0x2000, 16), place(2, 0x2010, 8)]}
        self.rows = lc.catalogue_rows(self.per_level, {}, {})

    def apply(self, edits):
        return self.lc.apply_boundaries(self.per_level, self.data, self.rows, edits, {}, {})[0]

    def test_start_split_join_size(self):
        names = {r[0]: r for r in self.rows}
        self.assertIn("func_L01_00001000", names)
        rows = self.apply([("func_L01_00001000", "start", "+0x8", 1), ("func_L01_00001010", "split", "+0x8", 2),
                           ("func_L01_00001028", "join", "1", 3), ("func_L01_00001038", "size", "12", 4)])
        got = {r[0]: (r[1], r[2], r[4], r[5]) for r in rows}
        self.assertEqual(got["func_L01_00001000"], ("shared", 4, True, [(1, 0x1000), (2, 0x2000)]))
        self.assertEqual(got["func_L01_00001008"], ("shared", 8, False, [(1, 0x1008), (2, 0x2008)]))
        self.assertEqual(got["func_L01_00001010"][1:3], (8, False))
        self.assertEqual(got["func_L01_00001018"][3], [(1, 0x1018)])
        self.assertEqual(got["func_L01_00001028"][1:], (8, False, [(1, 0x1028)]))
        self.assertNotIn("func_L01_0000102C", got)             # the delay slot the join took in
        self.assertEqual(got["func_L01_00001038"][1], 12)      # without the fill word
        # rows no edit names keep their places
        for name in ("func_L01_00001020", "func_L01_00001048"):
            self.assertEqual(got[name][3], names[name][5])

    def test_cut(self):
        """cut: the entry (with the K entries after it) is the pieces named, and nothing else moves."""
        names = {r[0]: r for r in self.rows}
        rows = self.apply([("func_L01_00001000", "cut", "+0x0:0x4r,+0x8:0x8", 1),
                           ("func_L01_00001010", "cut", "+0x0:0x8,+0x8:0x8", 2),
                           ("func_L01_00001028", "cut", "1/+0x0:0x8", 3),
                           ("func_L01_00001038", "cut", "+0x0:0xc", 4)])
        got = {r[0]: (r[1], r[2], r[4], r[5]) for r in rows}
        self.assertEqual(got["func_L01_00001000"], ("shared", 4, True, [(1, 0x1000), (2, 0x2000)]))
        self.assertEqual(got["func_L01_00001008"], ("shared", 8, False, [(1, 0x1008), (2, 0x2008)]))
        self.assertEqual(got["func_L01_00001010"][1:3], (8, False))
        self.assertEqual(got["func_L01_00001018"][3], [(1, 0x1018)])
        self.assertEqual(got["func_L01_00001028"][1:], (8, False, [(1, 0x1028)]))
        self.assertNotIn("func_L01_0000102C", got)             # the entry the cut took in
        self.assertEqual(got["func_L01_00001038"][1], 12)      # without the fill word
        for name in ("func_L01_00001020", "func_L01_00001048"):
            self.assertEqual(got[name][3], names[name][5])
        self.assertEqual(self.lc.parse_cut("2/+0x0:0x10,+0x18:0x4r,+0x20:0x8o"),
                         (2, [(0, 16, False, False), (24, 4, True, False), (32, 8, False, True)]))
        # `o`: a piece that is a row of its own though level 2 has its code where level 1's row has no place
        rows = self.apply([("func_L01_00001010", "cut", "+0x0:0x8,+0x8:0x8o", 1)])
        got = {r[0]: r[5] for r in rows}
        self.assertEqual(got["func_L01_00001018"], [(1, 0x1018)])
        for bad in ("+0x0", "0x0:0x8", "+0x0:0x8,+0x4:0x8", "+0x2:0x8", "+0x0:0"):
            with self.assertRaises(SystemExit):
                self.lc.parse_cut(bad)
        with self.assertRaises(SystemExit):                    # a piece that runs past its entries
            self.apply([("func_L01_00001010", "cut", "+0x0:0x8,+0x8:0x10", 1)])

    def test_variant_and_unknown_names(self):
        rows = self.apply([("func_L01_00001000", "variant", "2", 1)])
        got = {r[0]: r[5] for r in rows}
        self.assertEqual(got["func_L01_00001000"], [(1, 0x1000)])
        self.assertEqual(got["func_L02_00002000"], [(2, 0x2000)])
        with self.assertRaises(SystemExit):
            self.apply([("func_L01_00009999", "size", "4", 1)])

    def test_committed_tables_parse(self):
        """Both versions' tables (config/levels/ and config/us/levels/boundaries.tsv): one edit per name."""
        import version
        for v in ("pal", "us"):
            path = version.cfg("levels", "boundaries.tsv", v=v)
            names = [name for name, edit, arg, _ in self.lc.read_boundaries(path)]
            self.assertEqual(len(names), len(set(names)), path)
            for name, edit, arg, _ in self.lc.read_boundaries(path):
                self.assertTrue(re.match(r"func_L\d\d_[0-9A-F]{8}$", name), name)
                self.assertIn(edit, self.lc.EDITS)
