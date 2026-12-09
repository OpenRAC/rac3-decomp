import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import level_tree as lt  # noqa: E402
import version_map as vm  # noqa: E402

LINE = "-O2 -G8 -fopt-stack -mno-check-zero-division"


def run(owner, start):
    return [owner, start, [(start, "C", ("func_%08X" % start,), start + 8)]]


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


if __name__ == "__main__":
    unittest.main()
