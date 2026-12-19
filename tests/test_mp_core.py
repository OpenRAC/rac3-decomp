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

    def test_text_read_only_data_segment(self):
        # .text's switch tables are in .data (0x278480, file 0x17A400): a splat data segment, not
        # part of a raw blob, so tools/core_rodata.py can cut it around a C file's tables
        t = targets.get("mp_core")
        blobs = {name: (start, end) for name, start, end in t.raw_blobs}
        self.assertEqual(blobs["gap_core_bss"][1], 0x17A400)
        self.assertFalse(any(s <= 0x17A400 < e for s, e in blobs.values()))
        self.assertIn("{name: data, type: data, start: 0x17A400, vram: 0x278480}",
                      Path(t.path("yaml")).read_text())
        self.assertIn(".data 0x278480 : AT(0x17A400)", Path(t.path("ld")).read_text())
        self.assertEqual(0x278480 - 0x17A400, t.unit("text").start - 0x17D080)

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
            for case in ("mp_receive", "mp_room", "mp_queue", "mp_lock", "mp_message", "mp_entries"):
                with self.subTest(case=case):
                    exe = Path(tmp) / (case + ".exe" if os.name == "nt" else case)
                    # The allocator registration routine is in the DME transport unit, and the
                    # entry list code shares its file with the key routines: discard the
                    # independent code and its PS2-only dependencies.
                    link = []
                    if case in ("mp_queue", "mp_entries"):
                        strip = "-Wl,-dead_strip" if sys.platform == "darwin" else "-Wl,--gc-sections"
                        link = ["-ffunction-sections", "-fdata-sections", strip]
                    subprocess.run([CC, *link, "-std=c99", "-O2", "-DM2CTX", "-iquote", "include",
                                    "-iquote", ".", f"tests/{case}.c", "-o", str(exe)], cwd=ROOT, check=True)
                    subprocess.run([str(exe)], check=True)
