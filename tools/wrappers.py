"""How the whole-file builds call the compiler and the linker (tools/build.py, tools/asian.py)."""
import os
import stat

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def make_wrappers(tc, runner):
    """{"cc": path, "ld": path}: scripts that run the compiler and the linker of the toolchain TC."""
    # Wrappers live inside a fake toolchain tree (wrap/bin/...) with ee/ linked
    # to the real one, so build_text.py's "<root>/ee/bin/Ps2Ee" still resolves.
    wrap = os.path.join(ROOT, "build", "wrap")
    os.makedirs(os.path.join(wrap, "bin"), exist_ok=True)
    ee_link = os.path.join(wrap, "ee")
    if not os.path.exists(ee_link):
        try:
            os.symlink(os.path.join(tc, "ee"), ee_link)
        except FileExistsError:      # another build (tools/build_levels.py runs several) made it
            pass
    wrappers = {}
    for name, target in (("cc", "ee-gcc2953.exe"), ("ld", "ee-ld.exe")):
        path = os.path.join(wrap, "bin", name)
        tmp = "%s.%d" % (path, os.getpid())
        with open(tmp, "w") as f:
            f.write(f'#!/bin/sh\nexec "{runner}" "{os.path.join(tc, "bin", target)}" "$@"\n')
        os.chmod(tmp, os.stat(tmp).st_mode | stat.S_IEXEC)
        os.replace(tmp, path)        # whole or not at all, for the builds running beside this one
        wrappers[name] = path
    return wrappers


def text_flags(tc):
    """The options every source file is compiled with, before its own (tools/build_text.py --cflags)."""
    return ("-I include -I . -Wa,-I,include,-mips3,-mcpu=5900,-mabi=eabi "
            "-DINCLUDE_ASM_USE_MACRO_INC=1 -B" + os.path.join(tc, "bin", "ee-"))
