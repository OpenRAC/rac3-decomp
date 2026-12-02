"""Tests for the parallel level build without a toolchain or game data."""
import sys
import unittest
from pathlib import Path
from threading import Event
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build_levels  # noqa: E402


class BuildLevelsTest(unittest.TestCase):
    def test_reports_finished_level_while_an_earlier_level_is_running(self):
        failure_reported = Event()
        failure = "build.py failed (see build/levels/04_marcadia/build.log)"
        output = []

        def build(number, _args):
            if number == 1:
                failure_reported.wait(timeout=3)
                return number, True, "MATCH"
            return number, False, failure

        def report(message, **_kwargs):
            output.append(message)
            if message == f"04_marcadia: {failure}":
                failure_reported.set()

        argv = ["build_levels.py", "--toolchain", "unused", "-P", "2", "1", "4"]
        with patch.object(sys, "argv", argv), patch.object(build_levels, "one", build), \
                patch.object(build_levels, "print", report, create=True), \
                patch.object(build_levels.objcache, "prune", return_value=0):
            with self.assertRaises(SystemExit) as raised:
                build_levels.main()

        self.assertEqual(raised.exception.code, 1)
        self.assertEqual(output, [
            f"04_marcadia: {failure}",
            "01_veldin: MATCH",
            "1 of 2 levels match",
        ])
