import sys
import unittest
import tempfile
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import level_tree as lt  # noqa: E402
import version_map as vm  # noqa: E402

LINE = "-O2 -G8 -fopt-stack -mno-check-zero-division"


def run(owner, start):
    return [owner, start, [(start, "C", ("func_%08X" % start,), start + 8)]]


class OtherDeclarationsTest(unittest.TestCase):
    def test_later_extern_does_not_precede_its_type(self):
        chunks = [
            ("kept", "C", "typedef struct { float x, y; } Vec;\nextern Vec pos;"),
            ("omitted", "C", 'extern Vec pos __attribute__((section(".sdata")));\n'
                             'extern int count;'),
        ]
        self.assertEqual(list(lt.other_declarations(chunks, {"kept"})), ["extern int count;"])

    def test_keep_declarations_when_both_blocks_are_omitted(self):
        chunks = [("a", "C", "typedef int ID;\nextern ID item;"), ("b", "C", "extern ID item;")]
        self.assertEqual(list(lt.other_declarations(chunks, set())),
                         ["typedef int ID;", "extern ID item;", "extern ID item;"])

    def test_keep_a_list_of_attributed_objects(self):
        stmt = "extern ID item __attribute__((aligned(4))), other __attribute__((aligned(4)));"
        chunks = [("kept", "C", "typedef int ID;\nextern ID item;"), ("omitted", "C", stmt)]
        self.assertEqual(list(lt.other_declarations(chunks, {"kept"})), [stmt])

    def test_preserve_other_objects_and_prototypes(self):
        chunks = [
            ("kept", "C", "typedef int ID;\nextern ID item;\nextern int n;"),
            ("omitted", "C", "extern ID next;\nextern ID item, more;\nextern ID read(void);\nextern int n;"),
        ]
        self.assertEqual(list(lt.other_declarations(chunks, {"kept"})),
                         ["extern ID next;", "extern ID item, more;", "extern ID read(void);", "extern int n;"])


class UnitsOfTest(unittest.TestCase):
    def test_a_listed_file_goes_into_the_unit_before_it(self):
        runs = [run("a.c", 0x100), run("b.c", 0x200), run("c.c", 0x300)]
        units = lt.units_of(3, runs, {"a.c": LINE, "b.c": LINE, "c.c": LINE}, {"b.c"}, {"a.c", "b.c", "c.c"})
        self.assertEqual([(start, owner, [r[0] for r in unit]) for start, owner, unit in units],
                         [(0x100, "a.c", ["a.c", "b.c"]), (0x300, "c.c", ["c.c"])])

    def test_without_the_table_every_run_is_a_unit(self):
        runs = [run("a.c", 0x100), run("b.c", 0x200)]
        units = lt.units_of(3, runs, {}, set(), {"a.c", "b.c"})
        self.assertEqual([owner for _, owner, _ in units], ["a.c", "b.c"])

    def test_the_flags_are_compared_as_a_set(self):
        parts = {"a.c": LINE + " -mvu0-use-vf0-vf2", "b.c": "-mvu0-use-vf0-vf2 " + LINE}
        units = lt.units_of(3, [run("a.c", 0x100), run("b.c", 0x200)], parts, {"b.c"}, {"a.c", "b.c"})
        self.assertEqual(len(units), 1)

    def test_other_flags_are_refused(self):
        with self.assertRaisesRegex(ValueError, "same flags"):
            lt.units_of(3, [run("a.c", 0x100), run("b.c", 0x200)], {"a.c": LINE + " @ps2as", "b.c": LINE},
                        {"b.c"}, {"a.c", "b.c"})

    def test_a_listed_file_needs_a_c_run_before_it(self):
        with self.assertRaisesRegex(ValueError, "no C run before it"):
            lt.units_of(3, [run("b.c", 0x200)], {}, {"b.c"}, {"b.c"})
        with self.assertRaisesRegex(ValueError, "no C run before it"):
            lt.units_of(3, [run("front end", 0x100), run("b.c", 0x200)], {}, {"b.c"}, {"b.c"})


class JoinsTableTest(unittest.TestCase):
    def test_comments_and_blank_lines(self):
        import tempfile
        with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False) as fh:
            fh.write("# heading\n\nsrc/levels/shared/a.c  # why\nsrc/levels/shared/b.c\n")
        try:
            self.assertEqual(lt.read_joins(fh.name), {"src/levels/shared/a.c", "src/levels/shared/b.c"})
        finally:
            Path(fh.name).unlink()

    def test_the_repository_table_names_source_files(self):
        for rel in lt.read_joins():
            self.assertTrue((Path(lt.ROOT) / rel).is_file(), rel)

    def test_the_ntsc_u_table_names_native_level_files(self):
        for rel in vm.us_joins():
            self.assertTrue(rel.startswith("src/us/levels/") and (Path(lt.ROOT) / rel).is_file(), rel)


class NativeRunBeforeTest(unittest.TestCase):
    """version_map.c_run_before(): the NTSC-U C a native file of config/us/joins.txt is compiled after."""
    places = [(0x100, "u_a"), (0x200, "u_b"), (0x300, "u_c"), (0x400, "u_h")]
    pal = {"u_a": "p_a", "u_b": "p_b", "u_c": "p_c"}

    def before(self, unit, has_c=lambda name: True):
        return vm.c_run_before(self.places, 3, self.pal.get, unit, has_c)

    def test_the_c_right_before_it_in_its_unit(self):
        self.assertEqual(self.before(["p_a", "p_b", "p_c"]), ["u_a", "u_b", "u_c"])

    def test_it_stops_at_a_function_without_c(self):
        self.assertEqual(self.before(["p_a", "p_b", "p_c"], has_c=lambda name: name != "u_b"), ["u_c"])

    def test_it_stops_at_a_function_of_another_unit(self):
        self.assertEqual(self.before(["p_b", "p_c"]), ["u_b", "u_c"])
        self.assertEqual(self.before(["p_a"]), [])

    def test_it_keeps_the_unit_order(self):
        self.assertEqual(self.before(["p_c", "p_b", "p_a"]), ["u_c"])


class NativeOwnerContextTest(unittest.TestCase):
    def setUp(self):
        import level_catalogue
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.owner = "src/levels/shared/unit.c"
        self.native = "src/us/levels/update.c"
        self.pal = ["func_L02_00300000", "func_L02_00300008", "func_L02_00300010"]
        self.us = ["func_L02_00400000", "func_L02_00400008", "func_L02_00400010"]
        self.write(self.owner, self.blocks(self.pal))
        self.write(self.native, self.blocks(self.us[-1:]))
        self.first = "src/us/levels/first.c"
        self.write(self.first, self.blocks(self.us[:1]))
        self.rows = [dict(program="levels", pal=p, us=u, state="C", status="match")
                     for p, u in zip(self.pal, self.us)]
        self.parts = {self.native: LINE, self.first: LINE}
        catalogues = {
            "pal": [(n, "shared", 8, "", False, [(2, 0x300000 + i * 8)]) for i, n in enumerate(self.pal)],
            "us": [(n, "shared", 8, "", False, [(2, 0x400000 + i * 8)]) for i, n in enumerate(self.us)]}
        for target, name, value in [
            (lt, "ROOT", str(self.root)), (lt, "SRC", str(self.root / "src/levels")),
            (vm, "ROOT", str(self.root)), (vm, "us_sources", lambda: {
                ("levels", self.us[0]): self.first, ("levels", self.us[-1]): self.native}),
            (vm, "us_parts", lambda: self.parts),
            (vm, "distinct_level_pairs", lambda: [(self.pal[-1], self.us[-1])]),
            (lt, "read_joins", lambda: set()), (lt, "read_parts", lambda: {self.owner: LINE}),
            (level_catalogue, "read_catalogue", lambda path: catalogues["us" if "/us/" in str(path) else "pal"])]:
            patcher = patch.object(target, name, value)
            patcher.start()
            self.addCleanup(patcher.stop)
        self.catalogues = catalogues

    def write(self, rel, text):
        path = self.root / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, newline="\n")

    @staticmethod
    def blocks(names):
        return "".join("/* localdecomp:start %s */\nvoid %s(void) {}\n/* localdecomp:end %s */\n"
                       % (n, n, n) for n in names)

    def context(self):
        return vm.native_joined_context(self.native, SimpleNamespace(rows=self.rows))

    def test_real_complete_owner_prefix_and_new_documented_pair(self):
        # The generated map need not contain the new target's pair yet.
        self.rows.pop()
        sources, text = self.context()
        self.assertEqual(sources, [self.first, self.owner])
        self.assertLess(text.index(self.us[0] + "(void)"), text.index("pal_" + self.pal[1] + "(void)"))
        self.assertNotIn("void pal_" + self.pal[-1], text)

    def test_missing_assembly_or_noncontiguous_original_unit_is_rejected(self):
        original = self.blocks(self.pal)
        for text in (self.blocks(self.pal[-1:]), self.blocks(self.pal[:-1]), original.replace(self.blocks(self.pal[:1]),
                     'INCLUDE_ASM("asm/levels", %s);\n' % self.pal[0]), self.blocks(self.pal[::-1])):
            with self.subTest(text=text):
                self.write(self.owner, text)
                with self.assertRaisesRegex(ValueError, "no joined or complete"):
                    self.context()
        self.write(self.owner, original)
        self.catalogues["pal"].insert(1, ("func_L02_00300004", "shared", 4, "", False, [(2, 0x300004)]))
        with self.assertRaisesRegex(ValueError, "no joined or complete"):
            self.context()

    def test_real_c_prefix_and_equal_profiles_are_required(self):
        self.rows[1]["status"] = "nomatch"
        with self.assertRaisesRegex(ValueError, "no C right before"):
            self.context()
        self.rows[1]["status"] = "match"
        self.parts[self.first] = LINE + " -g"
        with self.assertRaisesRegex(ValueError, "same flags"):
            self.context()
        self.parts[self.first] = self.parts[self.native] = LINE + " -g"
        with self.assertRaisesRegex(ValueError, "complete PAL owner.*same flags"):
            self.context()

    def test_a_later_remnant_does_not_invalidate_the_real_c_prefix(self):
        before = self.context()
        self.write(self.owner, self.blocks(self.pal) +
                   'LINKER_REMNANT("asm/levels", func_L02_00300018);\n')
        self.catalogues["pal"].append(("func_L02_00300018", "shared", 8, "", True, [(2, 0x300018)]))
        self.assertEqual(self.context(), before)


class ExistingNativeJoinsTest(unittest.TestCase):
    def test_all_seven_existing_joined_file_contexts_remain_valid(self):
        for suffix in ("003BEFE8", "003BFEF0", "003C0DF8", "003C1D00", "003C2C08", "003C4A08", "003C5908"):
            rel = "src/us/levels/func_L03_%s.c" % suffix
            with self.subTest(rel=rel):
                self.assertIn(rel, vm.us_joins())
                sources, text = vm.native_joined_context(rel)
                self.assertTrue(sources)
                self.assertIn("localdecomp:start", text)


if __name__ == "__main__":
    unittest.main()
