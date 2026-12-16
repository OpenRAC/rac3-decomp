#!/usr/bin/env python3
"""Run a command in the rac3-build container (tools/docker/Dockerfile), with this repository
mounted at /rac3: the toolchains are in the image, so the host needs only Docker (or Podman) and
Python. The rac3-work volume is mounted at /work: tools/docker/build.sh builds there, because
Sony's 32-bit compilers cannot read files through a Windows or macOS folder mount (their inode
numbers are 64-bit: "Value too large for defined data type"). The image is built the first time (about 20 minutes: the toolchains are made in it), and
again when the Dockerfile or what it copies changes.

    python3 tools/docker/run.py bash tools/docker/build.sh          # the whole PAL build
    python3 tools/docker/run.py python3 tools/check.py FILE.c func_X
    python3 tools/docker/run.py --docker /path/to/docker bash tools/docker/build.sh us

Standard library only: it runs on Windows, macOS and Linux as the launcher starts it.
"""

import argparse
import hashlib
import os
import shutil
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
TOOLS = REPO / "tools"
IMAGE = "rac3-build"
WORK = "rac3-work"  # the volume build.sh builds in
# What the Dockerfile copies: a change to any of them makes a new image.
INPUTS = ("docker/Dockerfile", "docker/toolchains.sh", "requirements.txt", "eeas.py", "compiler")


def image_tag() -> str:
    """rac3-build:<hash of the image's inputs>, so an older image is never used by mistake."""
    h = hashlib.sha256()
    for name in INPUTS:
        path = TOOLS / name
        files = sorted(p for p in path.rglob("*") if p.is_file()) if path.is_dir() else [path]
        for f in files:
            h.update(f.relative_to(TOOLS).as_posix().encode() + b"\0")
            h.update(f.read_bytes().replace(b"\r\n", b"\n") + b"\0")
    return f"{IMAGE}:{h.hexdigest()[:12]}"


def find_cli(given: str | None) -> str:
    for name in ([given] if given else []) + [os.environ.get("CONTAINER_CLI", ""), "docker", "podman"]:
        if name and (Path(name).is_file() or shutil.which(name)):
            return name
    sys.exit("Docker was not found: install Docker Desktop (or Podman) and start it")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--docker", help="the docker (or podman) program (default: docker, else podman)")
    ap.add_argument("command", nargs=argparse.REMAINDER, help="the command to run in the container")
    args = ap.parse_args()
    command = args.command[1:] if args.command[:1] == ["--"] else args.command
    if not command:
        ap.error("name a command, such as: bash tools/docker/build.sh")
    cli = find_cli(args.docker)
    tag = image_tag()
    if subprocess.run([cli, "image", "inspect", tag], capture_output=True).returncode != 0:
        print(f"Building the {tag} image (once; about 20 minutes)...", flush=True)
        subprocess.run([cli, "build", "--platform", "linux/386", "-t", tag,
                        "-f", str(TOOLS / "docker" / "Dockerfile"), str(TOOLS)], check=True)
    opts = ["--security-opt", "label=disable"] if Path(cli).stem == "podman" else []
    jobs = os.environ.get("JOBS")
    if jobs:
        opts += ["-e", f"JOBS={jobs}"]
    run = [cli, "run", "--rm", "--platform", "linux/386", *opts,
           "-v", f"{REPO}:/rac3", "-v", f"{WORK}:/work", "-w", "/rac3", tag, *command]
    return subprocess.run(run).returncode


if __name__ == "__main__":
    sys.exit(main())
