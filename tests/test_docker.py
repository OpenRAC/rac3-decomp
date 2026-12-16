"""tools/docker/toolchains.sh makes the toolchains CI makes: the same downloads at the same pins."""

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PIN = re.compile(r"^(\w+_(?:url|sha256|commit))=(\S+)$", re.M)


def pins(path: Path) -> dict[str, str]:
    return dict(PIN.findall(path.read_text(encoding="utf-8")))


class DockerToolchains(unittest.TestCase):
    def test_same_pins_as_ci(self):
        ci = pins(ROOT / ".crow" / "scripts" / "ci.sh")
        docker = pins(ROOT / "tools" / "docker" / "toolchains.sh")
        self.assertTrue(docker)
        self.assertEqual(docker, ci)


if __name__ == "__main__":
    unittest.main()
