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

import gp
import inventory
import levels
import targets
import unpack_wad
import version

CC = shutil.which("cc") or shutil.which("clang") or shutil.which("gcc")
LOADER = Path(targets.TARGETS["i5bootn"].path("elf"))
US_LOADER = ROOT / "baserom" / "us" / "i5bootn.elf"


class MultiplayerCore(unittest.TestCase):
    def test_target(self):
        t = targets.get("mp_core")
        self.assertEqual(t.gp, 0x247FC0)
        self.assertEqual(t.unit_for(0x198D98).section, "core.text")
        self.assertIn("sha1: " + t.sha1, Path(t.path("yaml")).read_text())
        # NTSC-U checks src/mp_core's C against its own dump (docs/build/versions.md)
        with patch.object(version, "V", "us"):
            self.assertIs(targets.get("mp_core"), targets.MP_CORE)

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
        with self.assertRaisesRegex(ValueError, "NTSC-U"):
            levels.mp_core_image(b"not I5BOOTN", v="us")
        with self.assertRaisesRegex(ValueError, "NTSC-U"):
            levels.mp_core_image(LOADER.read_bytes() if LOADER.is_file() else b"", v="us")

    def test_gp_on_both_discs(self):
        # the multiplayer program's .reginfo gp is level 39's on each disc
        self.assertEqual(gp.gp_of("mp_core", "pal"), 0x247FC0)
        self.assertEqual(gp.gp_of("mp_core", "us"), 0x248140)

    def test_ntsc_u_program_row(self):
        row = levels.read_programs_table("us")["mp_core"]
        _, payload, elf = levels.MP_CORE_SHA1["us"]
        self.assertEqual((row["path"], row["elf_sha1"], row["disc_sha1"], row["entry"]),
                         ("baserom/us/mp_core.elf", elf, payload, 0x192E08))
        self.assertEqual(row["code"], [("core.text", 0x118E80, 0x84810), (".text", 0x27B200, 0x257C8)])
        self.assertEqual(levels.MP_CORE_SHA1["pal"], (targets.TARGETS["i5bootn"].sha1, targets.MP_CORE.disc_sha1,
                                                      targets.MP_CORE.sha1))

    def test_identity_masks_its_own_core(self):
        # a call into the engine core: the same address on every disc for boot_elf, but mp_core's
        # core is its own and sits at other addresses on each disc
        jal = (3 << 26 | 0x120000 >> 2).to_bytes(4, "little") + bytes(4) + (0x03E00008).to_bytes(4, "little")
        self.assertEqual(inventory.resident_end("mp_core"), 0)
        self.assertEqual(inventory.resident_end("boot_elf"), inventory.RESIDENT_END)
        other = (3 << 26 | 0x120100 >> 2).to_bytes(4, "little") + jal[4:]
        self.assertNotEqual(inventory.identity(jal, 0x130000), inventory.identity(other, 0x130000))
        self.assertEqual(inventory.identity(jal, 0x130000, 0), inventory.identity(other, 0x130000, 0))

    def test_native_names_per_program(self):
        # src/us/ C: a plain name below 0x1D5680 is the resident engine core's, at the address it
        # spells, in boot_elf, frontbin and the levels; mp_core has no resident core, so its native
        # C names its own addresses with func_U_/D_U_ and a plain name there is not pinned
        import version_map as vm
        for names in (vm.NativeNames(None, "boot_elf"), vm.NativeNames(None, "frontbin"), vm.NativeNames(None)):
            self.assertEqual(names.expected("func_0012E3E8"), 0x12E3E8)
            self.assertEqual(names.expected("D_001A3258"), 0x1A3258)
            self.assertIsNone(names.expected("D_001D5680"))
        mp = vm.NativeNames(None, "mp_core")
        self.assertIsNone(mp.expected("func_0012E3E8"))
        self.assertIsNone(mp.expected("D_001A3258"))
        self.assertEqual(mp.expected("func_U_0012E3E8"), 0x12E3E8)
        self.assertEqual(mp.expected("D_U_00241884"), 0x241884)
        self.assertEqual(mp.expected("D_U_0029B330"), 0x29B330)

    def test_shifted_extents(self):
        # PAL: A, a linker remnant R, the C function B, C. NTSC-U has all four 0x10 higher, and its
        # cut keeps R and B as one function: B's PAL extent, moved by the anchors' distance, starts it.
        import struct
        import version_map as vm
        words = {"A": [0x24020001, 0x03E00008], "R": [0x24030005, 0], "B": [0x24020002, 0x03E00008],
                 "C": [0x24020003, 0x03E00008]}
        def section(base, order):
            return b"".join(struct.pack("<2I", *words[n]) for n in order), base
        pal_b, _ = section(0x1000, "ARBC")
        us_b = bytes(0x10) + pal_b
        pal_secs = [("core.text", 0x1000, pal_b, 6), (".text", 0x2000, b"", 6)]
        us_secs = [("core.text", 0x1000, us_b, 6), (".text", 0x2000, b"", 6)]
        cuts = {"pal": [(0x1000, 8), (0x1008, 8), (0x1010, 8), (0x1018, 8)],
                "us": [(0x1010, 8), (0x1018, 16), (0x1028, 8)]}
        def items(program, sec, v):
            if sec != "core.text":
                return []
            data, base = (pal_b, 0x1000) if v == "pal" else (us_b, 0x1000)
            return [(a, (inventory.fingerprint(data[a - base:a - base + n], a, 0), n)) for a, n in cuts[v]]
        states = {("mp_core", "func_00001010"): ("C", "x.c", 8, 0x1010),
                  ("mp_core", "func_00001008"): ("LINKER_REMNANT", "x.c", 8, 0x1008)}
        with patch.object(vm, "section_items", items):
            self.assertEqual(vm.shifted_extents("mp_core", us_secs, pal_secs, states), {0x1020: 0x1028})
            # a function whose code differs at the moved place (another constant) is not proven
            other = us_b[:0x20] + struct.pack("<I", 0x24020009) + us_b[0x24:]
            us_secs[0] = ("core.text", 0x1000, other, 6)
            self.assertEqual(vm.shifted_extents("mp_core", us_secs, pal_secs, states), {})

    @unittest.skipUnless(US_LOADER.is_file(), "requires the NTSC-U loader (tools/levels.py --version us dump)")
    def test_ntsc_u_loader_round_trip(self):
        loader = US_LOADER.read_bytes()
        image = levels.mp_core_image(loader, v="us")
        self.assertEqual(hashlib.sha1(image).hexdigest(), levels.MP_CORE_SHA1["us"][2])
        entry, sections = levels.read_core_elf(image)
        self.assertEqual(entry, 0x192E08)
        self.assertEqual(levels.records(entry, sections),
                         unpack_wad.decompress(loader, unpack_wad.find_wad(loader)))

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
                    # Each subsystem file also defines functions with PS2-only dependencies.
                    # Link only what this host test exercises.
                    strip = "-Wl,-dead_strip" if sys.platform == "darwin" else "-Wl,--gc-sections"
                    link = ["-ffunction-sections", "-fdata-sections", strip]
                    if case == "mp_room" and sys.platform == "darwin":
                        # Mach-O needs a segment as well as a section for the
                        # two PS2 .sdata externs in this host-only test.
                        link.append('-Dsection(x)=section("__DATA,__sdata")')
                    subprocess.run([CC, *link, "-std=c99", "-O2", "-DM2CTX", "-iquote", "include",
                                    "-iquote", ".", f"tests/{case}.c", "-o", str(exe)], cwd=ROOT, check=True)
                    subprocess.run([str(exe)], check=True)
