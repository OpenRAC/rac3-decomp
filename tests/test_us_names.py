"""tools/us_names.py --levels: the names each level's NTSC-U build gives a value."""
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))
import us_names  # noqa: E402


class LevelsTable(unittest.TestCase):
    def test_only_a_resident_name_at_its_own_address_is_left_out(self):
        with tempfile.TemporaryDirectory() as root:
            level = os.path.join(root, "build", "us", "level_07")
            os.makedirs(level)
            with open(os.path.join(level, "level_07.ld"), "w") as f:
                f.write("D_001D52FC = 0x001D52FC;\nD_001DF41C = 0x001DF41C;\nD_001DF420 = 0x001DF3E0;\n"
                        "func_00382488 = 0x00382488;\n")
            with mock.patch.object(us_names, "ROOT", root):
                rows = [line for line in us_names.levels_table().splitlines() if not line.startswith("#")]
        self.assertEqual(rows, ["07\tD_001DF41C\t001DF41C", "07\tD_001DF420\t001DF3E0"])


if __name__ == "__main__":
    unittest.main()
