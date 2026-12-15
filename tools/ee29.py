"""Sony's ee-gcc 2.9-ee-991111 for the `@ee29` pseudo-flag in text_parts.txt.

Most of the game was built with SN's ee-gcc 2.95.3, the toolchain's normal
compiler. The library code linked into the executables came prebuilt from
Sony's own compiler instead: i5bootn's libgcc (soft-float, 64-bit division,
`__main`) and its small libc/SIO helpers were built with ee-gcc
2.9-ee-991111 (docs/compiler_matrix_i5bootn.md). A text_parts.txt range whose
flags contain `@ee29` is compiled to assembly with that compiler, through its
**driver** (bin/ee-gcc.exe), never cc1 directly: the driver passes the target
predefines (`__mips__`, `__R5900__`, ...) that libgcc's longlong.h needs.

The assembly is then assembled with the project's normal assembler, like
every other range, but it does **not** go through tools/asm_filter.py: that
filter reproduces the short-loop padding of the assembler SN's code was built
with, and Sony's library objects don't have it (with the filter,
`__do_global_ctors` gets one nop too many; without it every libgcc function
the Windows 2.9-ee builds right matches). Every path that compiles C
(build_text.py, try_func.py, try_in_context.py, permuter_setup.py,
localdecomp) skips the filter for an @ee29 range.

Where the compiler is:

  * env UYA_EE29: the 2.9-ee folder (the one holding bin/ and lib/gcc-lib/);
  * otherwise C:/tools/testfolder/ee-gcc2.9-991111 (the maintainer's layout).

The folder must have bin/ee-gcc.exe (the Windows build: committed matches
must use it, since the maintainer builds on Windows) or bin/ee-gcc (a Linux
build, e.g. 2.9-ee-991111-01, for experiments only). A Windows build runs
through UYA_RUNNER (wibo) on Linux and macOS. Set UYA_EE29_RUNNER to
select a runner for this compiler alone. Its cc1/cpp folder
(lib/gcc-lib/ee/<version>/) is passed with -B, and its include folder (if it
has one) with -I, explicitly: under wibo the driver can't always find them
from its own location.

The rest of the range's flags (for example `-O2 -G0`) are passed to the 2.9
driver as they are, so write only options it knows on an @ee29 line (no
-fopt-stack, -mvu0-use-vf0-vf2, ...). The project's -B options (SN's
assembler) are dropped for the compile step.
"""
import hashlib
import os
import re
import shutil
import subprocess
import tempfile

FLAG = "@ee29"
REVISION_01 = "@991111-01"
DEFAULT_ROOT = "C:/tools/testfolder/ee-gcc2.9-991111"


def wanted(flags):
    """True if a text_parts.txt flag list asks for the 2.9-ee compiler."""
    return FLAG in flags


def strip(flags):
    """The flag list without the pseudo-flag."""
    return [f for f in flags if f not in (FLAG, REVISION_01)]


def root(path=None):
    return os.path.expanduser(path or os.environ.get("UYA_EE29") or DEFAULT_ROOT)


def gcc_lib(path=None):
    """lib/gcc-lib/ee/<version>/ of the 2.9-ee folder (cc1, cpp, specs)."""
    base = os.path.join(root(path), "lib", "gcc-lib", "ee")
    try:
        vers = sorted(d for d in os.listdir(base) if os.path.isdir(os.path.join(base, d)))
    except OSError:
        vers = []
    if not vers:
        raise FileNotFoundError("2.9-ee compiler not found: no %s/<version>/ (set UYA_EE29 to the "
                                "ee-gcc2.9-991111 folder)" % base.replace("\\", "/"))
    return os.path.join(base, vers[0])


# The Windows cc1 has a bug that makes its output depend on the machine: combine_givs (loop.c) reads
# reg_single_usage[REGNO (g1->dest_reg)] without a bounds check, and strength_reduce's
# biv-increment conversion can have made more registers than scan_loop left room for. What lies
# past the array then decides whether the giv may combine: on Windows the next heap block's header
# (not zero: it may not), under wibo zeros (it may). func_L39_004ED888, OpenSSL's SHA1_Update, has
# such a loop, and retail has the code Windows gives. fixed_cc1() compares the register with the
# array's own num_elements and treats one past the end as used once, so every host and heap
# gives that code. The test's end is written shorter to make room; nothing else moves.
CC1_ORIGINAL_SHA1 = "401245d4d6e54dd8028ee7e799ca97e3d8de18a1"
CC1_FIXED_SHA1 = "1ff8195a38053eadb3a002207ed33aaa66d878f7"
CC1_OFFSET = 0x8B8E1           # file offset of 0x0048B8E1, in combine_givs
CC1_OLD = bytes.fromhex(
    "83780c01751c"             # cmp [eax+0xc],DEST_REG; jne may_combine
    "8b48108b3d8c7e5c008b4908"  # ecx = REGNO (g1->dest_reg); edi = reg_single_usage
    "8b4c8f1085c97408"         # ecx = its element; zero: may_combine
    "81f9c0085e007568"         # not const0_rtx: the next giv
    "8b48348b5028f6c5088955087406"  # may_combine: this_benefit = g1->benefit, and one more for
    "8bca41894d08")            # g1->no_const_addval
CC1_NEW = bytes.fromhex(
    "83780c017520"
    "8b48108b3d8c7e5c008b4908"
    "3b0f7374"                 # cmp ecx,[edi] (num_elements); jae the next giv
    "8b4c8f1085c97408"
    "81f9c0085e007564"
    "8b5028f6403508740142895508"
    "909090")
FIXED_DIR = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "build", "ee29-cc1")


def fix_cc1(data):
    """The Windows cc1's bytes with combine_givs' bounds check (above)."""
    if hashlib.sha1(data).hexdigest() != CC1_ORIGINAL_SHA1:
        raise ValueError("not the cc1.exe of ee-gcc 2.9-ee-991111")
    end = CC1_OFFSET + len(CC1_OLD)
    assert data[CC1_OFFSET:end] == CC1_OLD and len(CC1_NEW) == len(CC1_OLD)
    fixed = data[:CC1_OFFSET] + CC1_NEW + data[end:]
    assert hashlib.sha1(fixed).hexdigest() == CC1_FIXED_SHA1
    return fixed


def fixed_cc1(lib, out=FIXED_DIR):
    """The folder with the fixed copy of LIB's cc1.exe, written when it is not there yet (the
    toolchain itself is left as it is), or None when LIB has another cc1 or none."""
    folder = os.path.join(out, CC1_FIXED_SHA1[:12])
    target = os.path.join(folder, "cc1.exe")
    try:
        with open(os.path.join(lib, "cc1.exe"), "rb") as f:
            data = f.read()
    except OSError:
        return None
    if hashlib.sha1(data).hexdigest() != CC1_ORIGINAL_SHA1:
        return None
    if not os.path.isfile(target):
        os.makedirs(folder, exist_ok=True)
        # Compiles run side by side: each writes its own file and renames it into place.
        fd, tmp = tempfile.mkstemp(dir=folder)
        with os.fdopen(fd, "wb") as f:
            f.write(fix_cc1(data))
        os.chmod(tmp, 0o755)
        try:
            os.replace(tmp, target)
        except PermissionError:  # Windows: another compile already runs the one it wrote
            os.unlink(tmp)
            if not os.path.isfile(target):
                raise
    return folder


def command(path=None, runner=None):
    """The driver command as a list, with its -B and -I options:
    [runner,] ee-gcc(.exe), -B<gcc-lib>/, [-B<the fixed cc1's folder>/,] [-I <gcc-lib>/include]."""
    r = root(path)
    exe = os.path.join(r, "bin", "ee-gcc.exe")
    native = os.path.join(r, "bin", "ee-gcc")
    cmd = []
    if os.path.exists(exe) or not os.path.exists(native):
        if os.name != "nt":
            cmd.append(os.environ.get("UYA_EE29_RUNNER") or runner or os.environ.get("UYA_RUNNER") or "wibo")
        cmd.append(exe)
    else:
        cmd.append(native)
    lib = gcc_lib(path)
    cmd.append("-B" + lib.replace("\\", "/").rstrip("/") + "/")
    fixed = fixed_cc1(lib) if exe in cmd else None
    if fixed:
        cmd.append("-B" + fixed.replace("\\", "/") + "/")  # the driver takes the last -B's cc1
    inc = os.path.join(lib, "include")
    if os.path.isdir(inc):
        cmd += ["-I", inc]
    return cmd


def compile_flags(flags, cflags=()):
    """Options for the 2.9 driver's -S step: the range's flags without any
    pseudo-flag (@ee29, and an assembler choice like @newas or @ps2as,
    which only matters to the assembling step), then the project's compile
    options without SN's -B (the assembler choice) and -Wa (assembler
    options; the -S step doesn't assemble). @ps2as also needs
    -DNO_MACRO_INC here, as build_text.py's expand_flags() adds it for SN's
    compiler (Ps2EeAs can't read include/macro.inc)."""
    out = [f for f in flags if not f.startswith("@")]
    if "@ps2as" in flags and "-DNO_MACRO_INC" not in out:
        out.append("-DNO_MACRO_INC")
    out += [f for f in cflags if not f.startswith(("-B", "-Wa,"))]
    return out


_LINE1_RE = re.compile(r'^([ \t]*#[ \t]*line[ \t]+)1([ \t]+")', re.M)


def fix_line_directives(text):
    """The Windows 2.9-ee cpp turns `#line 1 "file"` into `# 0 "file"`,
    which its cc1 rejects ("invalid #-line"); other line numbers work. The
    build and the tools put `#line 1` in front of slices and contexts, so
    those become `#line 2` (error messages in that stretch are one line
    late)."""
    return _LINE1_RE.sub(lambda m: m.group(1) + "2" + m.group(2), text)


def compile_commands(driver, flags, cflags, cpath, spath, preprocessed, path=None):
    """Driver invocations for one source. The -01 back end takes already preprocessed C."""
    options = compile_flags(flags, cflags)
    if REVISION_01 not in flags:
        return [driver + ["-S"] + options + ["-o", spath, cpath]]
    directory = os.path.abspath(os.path.join(root(path), "991111-01"))
    compiler = "cc1.exe" if any(item.lower().endswith("ee-gcc.exe") for item in driver) else "cc1"
    executable = os.path.join(directory, compiler)
    if not os.path.isfile(executable):
        raise FileNotFoundError("Sony 2.9-ee-991111-01 needs %s (see docs/build/ee29-01.md)" % executable)
    prefix = "-B" + directory.replace(os.sep, "/").rstrip("/") + "/"
    return [
        driver + ["-E"] + options + ["-o", preprocessed, cpath],
        driver + [prefix, "-x", "cpp-output", "-S"] + options + ["-o", spath, preprocessed],
    ]


def to_asm(flags, cflags, cpath, spath, cwd=None, path=None, runner=None, capture=False):
    """Compile cpath to assembly spath with the 2.9 driver. Each run gets its
    own TMP folder (the driver keeps its .i file there). Returns the
    CompletedProcess."""
    tmp = tempfile.mkdtemp(prefix="ee29_")
    env = dict(os.environ, TMP=tmp, TEMP=tmp, TMPDIR=tmp)
    driver = command(path, runner)
    src = cpath
    if any(c.lower().endswith("ee-gcc.exe") for c in driver):
        text = open(os.path.join(cwd or ".", cpath), errors="replace").read()
        fixed = fix_line_directives(text)
        if fixed != text:
            # the copy keeps the source's name, so .file and messages still name it
            src = os.path.join(tmp, "src", os.path.basename(cpath))
            os.makedirs(os.path.dirname(src))
            with open(src, "w", newline="\n") as f:
                f.write(fixed)
    try:
        commands = compile_commands(driver, flags, cflags, src, spath, os.path.join(tmp, "source.i"), path)
        stdout, stderr = [], []
        for cmd in commands:
            if not capture:
                print(" ".join(cmd), flush=True)
            result = subprocess.run(cmd, cwd=cwd, env=env, capture_output=capture, text=capture)
            if capture:
                stdout.append(result.stdout)
                stderr.append(result.stderr)
            if result.returncode:
                break
        if capture:
            result.stdout, result.stderr = "".join(stdout), "".join(stderr)
        return result
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
