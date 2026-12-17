"""Checks for the PAL multiplayer payload. The callback test needs only a host C compiler."""
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import levels
import targets
import unpack_wad
import version

CC = shutil.which("cc") or shutil.which("clang") or shutil.which("gcc")
LOADER = Path(targets.TARGETS["i5bootn"].path("elf"))


class MultiplayerCore(unittest.TestCase):
    def test_target(self):
        t = targets.get("mp_core")
        self.assertEqual(t.gp, 0x247FC0)
        self.assertEqual(t.unit_for(0x198D98).section, "core.text")
        self.assertIn("sha1: " + t.sha1, Path(t.path("yaml")).read_text())
        with patch.object(version, "V", "us"), self.assertRaisesRegex(SystemExit, "PAL"):
            targets.get("mp_core")

    def test_reject_wrong_loader(self):
        with self.assertRaisesRegex(ValueError, "PAL"):
            levels.mp_core_image(b"not I5BOOTN")

    @unittest.skipUnless(LOADER.is_file(), "requires the PAL loader")
    def test_loader_round_trip(self):
        loader = LOADER.read_bytes()
        image = levels.mp_core_image(loader)
        self.assertEqual(hashlib.sha1(image).hexdigest(), targets.MP_CORE.sha1)
        entry, sections = levels.read_core_elf(image)
        self.assertEqual(entry, 0x192D18)
        self.assertEqual(levels.records(entry, sections),
                         unpack_wad.decompress(loader, unpack_wad.find_wad(loader)))

    @unittest.skipUnless(CC, "requires a host C compiler")
    def test_receive_callbacks(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / ("receive.exe" if os.name == "nt" else "receive")
            subprocess.run([CC, "-std=c99", "-O2", "-DM2CTX", "-iquote", "include", "-iquote", ".",
                            "tests/mp_receive.c", "-o", str(exe)], cwd=ROOT, check=True)
            subprocess.run([str(exe)], check=True)
