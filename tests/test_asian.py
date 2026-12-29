"""Checks for the pairing of the Japanese and Korean functions (tools/asian.py)."""
import importlib.util
from pathlib import Path
import sys
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import asian

NUMPY = importlib.util.find_spec("numpy") is not None

JR_RA = 0x03E00008
NOP = 0
DIV_S = 0x46010003          # div.s $f0, $f0, $f1
BEQ = 0x10000004


class Section:
    def __init__(self, base, words):
        self.base, self.w = base, words


class Code:
    """A program with one section."""
    def __init__(self, words):
        self.sections = [Section(0x100000, words)]


class AsianTest(unittest.TestCase):
    @unittest.skipUnless(NUMPY, "needs numpy")
    def test_shape_masks_immediates_and_targets(self):
        a = [0x0C000010, 0x3C010012, 0x00851021, BEQ]
        b = [0x0C000999, 0x3C010034, 0x00851021, BEQ + 7]
        self.assertEqual(list(asian.shape(a)), list(asian.shape(b)))
        self.assertNotEqual(list(asian.shape([0x00851021])), list(asian.shape([0x00861021])))

    @unittest.skipUnless(NUMPY, "needs numpy")
    def test_align_continues_after_an_inserted_part(self):
        body = [0x24020000 + (i << 16) for i in range(60)]
        added = body[:30] + [0x00851021, 0x00A62821, 0x00C73021] + body[30:]
        pairs = asian.align(asian.shape(body), asian.shape(added))
        self.assertEqual((pairs[0], pairs[29], pairs[30], pairs[59]), (0, 29, 33, 62))

    def test_division_nops(self):
        words = [JR_RA, NOP, NOP, DIV_S, 0x00851021, DIV_S, BEQ, NOP, NOP, NOP, DIV_S]
        self.assertEqual(asian.division_nops(words), [1, 0, 2])

    def join(self, functions):
        """join_copies() over FUNCTIONS: {level: [(name, us, state)]}, every function the same 24 bytes of code."""
        found = {p: [(n, 0x100000, 24, 0, us, state) for n, us, state in rows] for p, rows in functions.items()}
        with mock.patch.object(asian, "Code", lambda program, v: Code([0x00851021] * 6)):
            return asian.join_copies(found, "kr"), found

    def test_division_nops_after_a_move(self):
        mtc1, add_s, div_s = 0x44810000, 0x46000000, 0x46000003
        words = [mtc1, 0, 0, div_s, add_s, 0, 0, div_s]
        self.assertEqual(asian.division_nops(words), [2, 2])
        self.assertEqual(asian.division_nops(words, after_move=True), [1, 2])

    def test_copies_take_the_pair_that_is_the_same_code(self):
        changed, found = self.join({
            "level_01": [("a", "func_hero", "same")], "level_27": [("b", "func_other", "changed")]})
        self.assertEqual((changed, found["level_27"][0][4:]), (1, ("func_hero", "same")))

    def test_multiplayer_copies_stay_apart(self):
        changed, found = self.join({
            "level_01": [("a", "func_hero", "same")], "level_40": [("b", "func_hero_mp", "changed")]})
        self.assertEqual((changed, found["level_40"][0][4]), (0, "func_hero_mp"))

    def test_a_pair_another_function_of_the_level_has_stays(self):
        changed, found = self.join({
            "level_01": [("a", "func_hero", "same")],
            "level_27": [("b", "func_other", "changed"), ("c", "func_hero", "same")]})
        self.assertEqual((changed, found["level_27"][0][4]), (0, "func_other"))

    def test_libraries_have_no_options_of_the_game(self):
        with mock.patch.object(asian.version, "V", "kr"):
            self.assertIn("-ffast-math", asian.flags("src/mp_core/gfx/tex0.c"))
            self.assertNotIn("-ffast-math", asian.flags("src/mp_core/libm/k_sin.c"))
            self.assertIn("-DVERSION_KR=1", asian.flags("src/mp_core/libm/k_sin.c"))

    @unittest.skipUnless(NUMPY, "needs numpy")
    def test_a_function_that_only_japan_lacks(self):
        body = [0x24020000 + n for n in range(8)]
        other = [0x24030000 + n for n in range(8)]
        us = Code(body + other)
        kr = Code(other + body)
        rows = [(0x100000, 32, None, "func_a"), (0x100020, 32, None, "func_b")]
        found = [("t", 0x100000, 32, False, "func_b", "same"), ("t", 0x100020, 32, False, None, "new")]
        with mock.patch.object(asian, "Code", lambda program, v: us if v == "us" else kr), \
                mock.patch.object(asian.version, "V", "kr"):
            self.assertEqual([f[4:] for f in asian.straight("mp_core", found, rows)],
                             [("func_b", "same"), ("func_a", "same")])


if __name__ == "__main__":
    unittest.main()
