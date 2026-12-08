import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import level_tree as lt  # noqa: E402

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


if __name__ == "__main__":
    unittest.main()
