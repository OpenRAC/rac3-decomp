#!/usr/bin/env python3
"""Build the Windows-hosted Sony EE-GCC 2.9-ee-991111-01 C compiler from its GPL sources."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

REVISION = "b595ded606227e93b8c4a447446c1d2ac093827d"
PATCH = Path(__file__).with_name("ee29-01-bison.patch")
CFLAGS = "-O2 -fcommon -std=gnu89 -Wno-error=implicit-function-declaration -Wno-error=implicit-int"
SOURCE_DIRS = {"gcc", "libiberty", "include", "config", "intl", "texinfo", "etc", "libio"}


def run(argv, cwd, env=None):
    subprocess.run([str(x) for x in argv], cwd=cwd, env=env, check=True)


def build(source, bison, work, jobs):
    git = ["git", "-C", str(source)]
    names = subprocess.check_output(git + ["ls-tree", REVISION + ":ee"], text=True).splitlines()
    paths = []
    for row in names:
        meta, name = row.split("\t", 1)
        if meta.split()[1] == "blob" or name in SOURCE_DIRS:
            paths.append("ee/" + name)
    tree = work / "source"
    tree.mkdir()
    archive = work / "source.tar"
    with archive.open("wb") as f:
        subprocess.run(git + ["archive", REVISION, *paths], stdout=f, check=True)
    run(["tar", "-xf", archive, "-C", tree], work)
    run(["patch", "-p1", "-i", PATCH], tree)

    # Old configure tests for a Unix filename. MinGW writes conftest.exe. The
    # non-executable copy also identifies the result correctly as a cross build.
    cross = shutil.which("i686-w64-mingw32-gcc")
    if not cross:
        raise SystemExit("i686-w64-mingw32-gcc is required")
    wrapper = work / "configure-cc"
    wrapper.write_text(
        "#!/usr/bin/env python3\n"
        "import os, shutil, subprocess, sys\n"
        "from pathlib import Path\n"
        "args = sys.argv[1:]\n"
        "rc = subprocess.run([os.environ['UYA_MINGW_CC'], *args]).returncode\n"
        "if not rc and '-o' in args and args[args.index('-o') + 1] == 'conftest':\n"
        "    if not Path('conftest').exists() and Path('conftest.exe').is_file():\n"
        "        shutil.copyfile('conftest.exe', 'conftest')\n"
        "        os.chmod('conftest', 0o644)\n"
        "sys.exit(rc)\n"
    )
    wrapper.chmod(0o755)
    share = bison.parent.parent / "share"
    env = dict(os.environ, CC=str(wrapper), UYA_MINGW_CC=cross, CFLAGS=CFLAGS, CC_FOR_BUILD="gcc -m32 -D_GNU_SOURCE -std=gnu89",
               AR="i686-w64-mingw32-ar", RANLIB="i686-w64-mingw32-ranlib", BISON=str(bison),
               BISON_SIMPLE=str(share / "bison.simple"), BISON_HAIRY=str(share / "bison.hairy"), LC_ALL="C")
    out = work / "build"
    out.mkdir()
    run(["bash", tree / "ee/configure", "--build=i686-pc-linux-gnu", "--host=i686-pc-mingw32",
         "--target=ee", "--disable-nls", "--enable-languages=c", "--disable-sim",
         "--without-sim", "--prefix=" + str(work / "install")], out, env)
    run(["make", "-j" + str(jobs), "all-libiberty"], out, env)
    # Preserve the host options used by the shared RAC2/RAC5 compiler recipe.
    host_flags = out / "host-flags.mk"
    host_flags.write_text("version.o real.o getpwd.o mbchar.o dyn-string.o splay-tree.o obstack.o "
                          "gcc.o mkstemp.o: override CFLAGS = -g -std=gnu89 -fcommon\n")
    make = ["make", "-j" + str(jobs), "-C", "gcc", "-f", "Makefile", "-f", host_flags,
            "LANGUAGES=c", "CC=" + str(wrapper), "CFLAGS=" + CFLAGS,
            "HOST_CC=gcc -m32 -D_GNU_SOURCE -std=gnu89", "CC_FOR_BUILD=gcc -m32 -std=gnu89", "BISON=" + str(bison)]
    run(make + ["insn-flags.h"], out, env)
    run(make + ["cc1.exe"], out, env)
    return out / "gcc/cc1.exe"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", required=True, type=Path, help="checkout of SSXModding/ps2-ee-toolchain")
    parser.add_argument("--bison", required=True, type=Path, help="path to GNU Bison 1.28")
    parser.add_argument("--output", required=True, type=Path, help="destination for cc1.exe")
    parser.add_argument("-j", "--jobs", type=int, default=4)
    args = parser.parse_args()
    bison = args.bison.resolve()
    if "1.28" not in subprocess.check_output([str(bison), "--version"], text=True).splitlines()[0]:
        parser.error("--bison must point to GNU Bison 1.28")
    destination = args.output.resolve()
    with tempfile.TemporaryDirectory(prefix="rac3-ee29-01-") as tmp:
        exe = build(args.source.resolve(), bison, Path(tmp), max(1, args.jobs))
        destination.parent.mkdir(parents=True, exist_ok=True)
        # Copy locally before replacement so installation also works across filesystems.
        with tempfile.NamedTemporaryFile(prefix=".cc1-", dir=destination.parent, delete=False) as f:
            local = Path(f.name)
        try:
            shutil.copy2(exe, local)
            os.replace(local, destination)
        finally:
            local.unlink(missing_ok=True)
    print("%s  %s" % (hashlib.sha256(destination.read_bytes()).hexdigest(), destination))


if __name__ == "__main__":
    main()
