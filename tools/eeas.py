"""Sony's assembler, ee-as 2.10-ee-001003-1, for the `@eeas` pseudo-flag in text_parts.txt.

Sony assembled its library objects with the binutils of its own SDK release, not with SN's
assemblers. The difference shows where the compiler's `.s` leaves a `jal` or `jr` delay slot to
the assembler (`.set reorder`) and the instruction before it is a macro that expands to several
instructions (`lw $4,67268($16)`, `la`, `dli`): ee-as 2.10-ee moves the expansion's last
instruction into the delay slot, while SN's bin/ee-as.exe and ee/bin/as.exe (`@newas`, both
2.9-ee-991111b) leave a `nop` there. Level 39's Sony libraries (`@ee29`, `@ee296` files) have
the filled slots.

A range whose flags contain `@eeas` is compiled as usual (SN's compiler, or Sony's with `@ee29` /
`@ee296`), and its assembly is then assembled by this program instead of the driver's `-c`
step, with the options the driver would have given it (as_options()). It takes the place of
`@newas` and `@ps2as`, so a line may hold only one of the three. As for @ee29, the assembly does
not go through tools/asm_filter.py: the short-loop and divide padding it adds are SN's
assembler's, not this one's.

The program exists only as an i386 Linux binary (rac3-toolchains/native-ee/bin/ee-as), run
through a wrapper where the system has no 32-bit loader (rac3-toolchains/native-bin/ee-as, or
mac-bin/ee-as on a Mac). Where it is: --eeas PROGRAM, else env UYA_EEAS. There is no default:
a file that asks for @eeas without either stops with an error saying so.
"""
import os
import subprocess

FLAG = "@eeas"
ENV = "UYA_EEAS"
VERSION = "2.10-ee-001003-1"
# the other assembler choices; a range may name only one assembler
OTHER_ASSEMBLERS = ("@newas", "@ps2as")


def wanted(flags):
    """True if a text_parts.txt flag list asks for Sony's ee-as."""
    return FLAG in flags


def check_flags(flags):
    """Raise ValueError when a flag list names Sony's ee-as and another assembler."""
    if wanted(flags):
        other = [f for f in flags if f in OTHER_ASSEMBLERS]
        if other:
            raise ValueError("%s and %s both choose the assembler; use one" % (FLAG, " ".join(other)))


def program(path=None):
    """The ee-as program: `path`, else env UYA_EEAS."""
    p = path or os.environ.get(ENV)
    if not p:
        raise FileNotFoundError("Sony's ee-as %s is needed for an %s range: set %s (or --eeas) to the "
                                "program, e.g. rac3-toolchains/native-bin/ee-as" % (VERSION, FLAG, ENV))
    p = os.path.expanduser(p)
    if not os.path.isfile(p):
        raise FileNotFoundError("Sony's ee-as not found: %s (from --eeas or %s)" % (p, ENV))
    return p


def as_options(flags, cflags=()):
    """The options gcc's driver gives the assembler for a range (its specs' *asm and
    *subtarget_asm_optimizing_spec, the same in SN 2.95.3 and Sony 2.96): -G as given, -EL,
    -O2 for -O/-O1/-O2 and -O3 for -O3 (nothing for -O0 or -Os), -mabi=eabi, then the
    project's -Wa,... options split at their commas."""
    out = []
    g = [f for f in flags if f.startswith("-G")]
    if g:
        out.append(g[-1])
    out.append("-EL")
    opt = [f for f in flags if f.startswith("-O")]
    if opt and opt[-1] in ("-O", "-O1", "-O2"):
        out.append("-O2")
    elif opt and opt[-1] == "-O3":
        out.append("-O3")
    out.append("-mabi=eabi")
    for f in cflags:
        if f.startswith("-Wa,"):
            out += [w for w in f[4:].split(",") if w]
    return out


# The program as shipped has a bug that makes its output depend on the machine: md_convert_frag
# (tc-mips.c), shrinking a relaxed macro expansion, moves the frag's variable part back with
# memcpy() over overlapping memory (`memcpy(p - removed, p, size)`). Glibc's memcpy, as today's
# i386 builds of it pick it for the CPU, the size and the alignment, may copy such a range in an
# order that overwrites bytes before it reads them: an expansion's `lui` then comes out as the
# expansion's last instruction (func_L39_004D7770's `lw $3,$L25($2)` as `lw $v1,0($v1)`,
# func_L39_004D05D8's `lbu $2,D_L39_00443890($5)` as a second `lbu`). The frag's address, so
# whether a copy goes wrong, moves with the heap: the locale (setlocale's allocations), the
# glibc version and the CPU all change it, which is why LC_ALL=C broke level 39 on one machine and
# C.UTF-8 on another. The glibc of 2000 copied forwards, which is what retail's objects have.
# patch() replaces that one call with a forward copy (`rep movsb`, 12 bytes in place of the call
# and its argument pushes; the function restores %esp from %ebp, and %edi is free there), so
# every machine, locale and environment gives retail's bytes. program() refuses the unpatched
# binary.
ORIGINAL_SHA1 = "f032e5a5c6ab638897feba07464f326ce094fc77"
PATCHED_SHA1 = "0ba99925e1f33bc87db179fc7524eaf4bf549ce3"
PATCH_OFFSET = 0x31DCC         # file offset of 0x08079DCC, in md_convert_frag
PATCH_OLD = bytes.fromhex("89d029f0535250e8d8f7fcff")   # mov edx,eax; sub esi,eax; push ebx,edx,eax; call memcpy
PATCH_NEW = bytes.fromhex("89d729f787d689d9f3a489d6")   # mov edx,edi; sub esi,edi; xchg edx,esi; mov ebx,ecx;
                                                        # rep movsb; mov edx,esi
_checked = {}


def _sha1(path):
    import hashlib
    with open(path, "rb") as f:
        return hashlib.sha1(f.read()).hexdigest()


def check_program(p):
    """Raise RuntimeError when P is the unpatched ee-as binary itself (a wrapper script that runs
    it elsewhere, e.g. in a container, cannot be checked here: patch the binary it runs)."""
    st = os.stat(p)
    key = (p, st.st_size, st.st_mtime_ns)
    if key not in _checked:
        _checked[key] = st.st_size == 2169068 and _sha1(p) == ORIGINAL_SHA1
    if _checked[key]:
        raise RuntimeError("%s is Sony's ee-as %s without the overlapping-memcpy fix, whose output depends on "
                           "the locale and the machine: run `python3 tools/eeas.py --patch %s` (keeps the "
                           "original as %s.orig)" % (p, VERSION, p, p))


def patch(path):
    """Patch the ee-as binary at PATH in place (the original kept as PATH.orig). Returns a message."""
    with open(path, "rb") as f:
        data = bytearray(f.read())
    import hashlib
    sha = hashlib.sha1(data).hexdigest()
    if sha == PATCHED_SHA1:
        return "%s: already patched" % path
    if sha != ORIGINAL_SHA1 or data[PATCH_OFFSET:PATCH_OFFSET + len(PATCH_OLD)] != PATCH_OLD:
        raise SystemExit("%s: not ee-as %s (SHA-1 %s, expected %s)" % (path, VERSION, sha, ORIGINAL_SHA1))
    data[PATCH_OFFSET:PATCH_OFFSET + len(PATCH_NEW)] = PATCH_NEW
    assert hashlib.sha1(data).hexdigest() == PATCHED_SHA1
    orig = path + ".orig"
    if not os.path.exists(orig):
        os.rename(path, orig)
    mode = os.stat(orig).st_mode
    with open(path, "wb") as f:
        f.write(data)
    os.chmod(path, mode)
    return "%s: patched (SHA-1 %s; the original is %s)" % (path, PATCHED_SHA1, orig)


def assemble(flags, cflags, spath, opath, cwd=None, path=None, capture=False):
    """Assemble spath into opath with Sony's ee-as. Returns the CompletedProcess."""
    prog = program(path)
    check_program(prog)
    cmd = [prog] + as_options(flags, cflags) + ["-o", opath, spath]
    if capture:
        return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)
    print(" ".join(cmd), flush=True)
    return subprocess.run(cmd, cwd=cwd)


if __name__ == "__main__":
    import sys
    if len(sys.argv) != 3 or sys.argv[1] != "--patch":
        raise SystemExit("usage: python3 tools/eeas.py --patch PATH/TO/ee-as   (the i386 Linux binary itself)")
    print(patch(os.path.expanduser(sys.argv[2])))
