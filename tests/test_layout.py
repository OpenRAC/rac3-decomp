"""Checks for reversible moves and local type tables."""
import io
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import move_src
import rename
import srcfiles


class LayoutTest(unittest.TestCase):
    def test_moves_in_both_directions(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d).resolve()
            old = "src/frontbin/381000.c"
            new = "src/frontbin/ui/draw.c"
            table = "key\told_path\tnew_path\nfunc_00381000\t%s\t%s\n" % (old, new)
            (root / old).parent.mkdir(parents=True)
            (root / old).write_text("/* localdecomp:start func_00381000 */\n")
            self.assertEqual(move_src.layout_moves(root, io.StringIO(table)), {old: new})
            with self.assertRaises(ValueError):
                move_src.layout_moves(root, io.StringIO(table.replace("ui/", "../")))
            (root / new).parent.mkdir()
            (root / old).rename(root / new)
            self.assertFalse(move_src.layout_moves(root, io.StringIO(table)))
            self.assertEqual(move_src.layout_moves(root, io.StringIO(table), True), {new: old})
            self.assertNotEqual(srcfiles.object_stem(new), srcfiles.object_stem(new.replace("ui/", "save/")))

    def test_local_names(self):
        for decl in ("struct S", "union S", "enum S"):
            source = decl + ' { X }; /* S */ const char *s = "S";'
            row = dict(old="S", new="Entry", evidence="test", header="")
            result = rename.local_changes(source, [row])
            self.assertEqual(result, source.replace(" S {", " Entry {"))
            self.assertEqual(rename.local_changes(result, [row]), result)
        with self.assertRaises(ValueError):
            rename.local_changes("typedef int S; int Entry;", [row])
        row.update(old="S.value_at_08", new="flags")
        source = "typedef struct { int value_at_08; } S; int f(S s) { return s.value_at_08; }"
        self.assertEqual(rename.local_changes(source, [row]), source.replace("value_at_08", "flags"))
