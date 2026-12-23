#!/usr/bin/env python3
"""check.py: compile a C file and diff its functions against retail.

(The main entry point for checking one function, as in rac1-decomp and
rac2-decomp; tools/try_func.py is its old name and still works.)

The fast command-line way to test a match, without localdecomp. It compiles
FILE.c the way tools/build_text.py would compile that address range (flags
from config/frontbin/localdecomp_flags.txt, then config/frontbin/text_parts.txt), then compares
each function word by word against the retail baserom/frontbin.elf.
Relocated fields (%hi/%lo halves, $gp offsets, jal targets) are filled in
with the symbols' real addresses (symbol_addrs_resolved.txt, or the address in
a D_/func_ name) and compared in full, so a wrong symbol or two swapped stores
show up. Only relocations against unnamed sections are still masked.

    python tools/check.py scratch/func_0039BEC0.c
    python tools/check.py scratch/f.c func_0039BEC0 --mode S --as ps2as
    python tools/check.py scratch/f.c --all-modes
    python tools/check.py scratch/f.c func_L01_003016B0 [--target level_05]

A level function (its catalogue name func_LNN_XXXXXXXX, docs/build/levels.md) is checked at one of
its places: in level NN, where it is at XXXXXXXX, or in the level --target level_MM names. Its
flags are its src/levels/ file's (config/levels/text_parts.txt) and its context that file's
prelude and earlier declarations. The names it uses are read as in that level: catalogue
names at their places there, fe_func_/func_XXXXXXXX front-end names at the level's copy,
D_LNN_XXXXXXXX at its address in level NN; any other relocated field is masked (tools/
level_symbols.py checks those in the full build, in every level).

FILE.c is a self-contained snippet: the externs and typedefs it needs, then
one or more functions. `#include "common.h"` is added if missing.

Options:
  --mode S|N         force split addresses (S) or -mno-split-addresses (N)
  --as default|ps2as|newas|eeas
                     assembler: bin/ee-as.exe (default), SN Ps2EeAs, ee/bin/as.exe,
                     Sony's ee-as 2.10-ee (tools/eeas.py); --flags=@eeas does the same
  --flags "..."      extra compiler flags (appended)
  --early-extern-size SYMBOL=SIZE
                     expose a matching compiler-emitted size before first use
  --all-modes        try S, S+ps2as, N, N+ps2as and print one line each
  --ee29 DIR         Sony ee-gcc 2.9-ee folder for @ee29 ranges (default: env
                     UYA_EE29, else C:/tools/testfolder/ee-gcc2.9-991111);
                     --flags=@ee29 compiles any function with it (tools/ee29.py)
  --ee296 DIR        Sony ee-gcc 2.96-ee folder for @ee296 ranges (default: env
                     UYA_EE296, else ~/Projects/RAC/rac3-toolchains/ee296;
                     tools/ee296.py)
  --eeas PROGRAM     Sony's ee-as 2.10-ee-001003-1 for @eeas ranges (default:
                     env UYA_EEAS; tools/eeas.py)
  --quiet            only print MATCH / N diff lines

A function of level 39's DNAS library with protected blocks (DNAS_BEGIN / DNAS_END,
include/dnas.h) goes through the build's step on its object before the diff (tools/dnas.py), so
it is compared with retail's stored, encrypted bytes; `tools/dnas_blocks.py --show FUNCTION`
prints the function with its blocks decrypted.

Toolchain: --toolchain DIR or env UYA_TOOLCHAIN (default
C:/tools/eegcc_2.95.3_sn_v1.36). On Linux/macOS pass --runner /path/to/wibo
(or env UYA_RUNNER) to run the Windows executables.

Needs: pip install -r tools/requirements.txt (pyelftools, capstone).
"""
import argparse, atexit, os, re, shutil, struct, subprocess, sys, tempfile

try:
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS64, CS_MODE_LITTLE_ENDIAN
except ImportError:
    sys.exit("tools/check.py needs pyelftools and capstone: pip install -r tools/requirements.txt")

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import srcnames
import symbols
import targets  # noqa: E402
import version  # noqa: E402  (--version us: check against the NTSC-U disc, docs/build/versions.md)
DEFAULT_TOOLCHAIN = os.environ.get("UYA_TOOLCHAIN", "C:/tools/eegcc_2.95.3_sn_v1.36")
FUNC_DEF_RE = srcnames.FUNCTION
LEVEL_FUNC = re.compile(r"^func_L(\d\d)_([0-9A-F]{8})$")
# a level function being checked: {name: (address, size)} in the level, the level's names, and
# its src/levels/ file's context (main() sets them)
LEVEL = {"places": {}, "names": None, "context": None, "fe": set()}


def definitions(src):
    """Skip local helpers, macros and control flow when discovering a snippet's functions."""
    import srcfiles
    return list(dict.fromkeys(n for n in FUNC_DEF_RE.findall(srcfiles.strip_comments(srcnames.canon(src)))
                              if symbols.is_function(n) or re.fullmatch(r"func_(?:U_)?(?:L\d\d_)?[0-9A-Fa-f]{8}", n)))


def read_table(path, keyed_by_name=False):
    rows = []
    if not os.path.exists(path):
        return rows
    with open(path) as fh:
        for line in fh:
            fields = line.split('#', 1)[0].split()
            if len(fields) < 2:
                continue
            if keyed_by_name:
                rows.append((fields[0].lower(), fields[1:]))
            else:
                rows.append((int(fields[0], 16), fields[1:]))
    return rows


def flags_for(addr):
    """Same lookup localdecomp uses: localdecomp_flags.txt, then text_parts.txt."""
    t = targets.get()
    for name, fl in read_table(t.path("localdecomp_flags"), True):
        if name == symbols.source(t.name, "func_%08X" % addr).lower():
            return fl
    best = None
    for start, fl in read_table(t.path("parts")):
        if addr >= start and (best is None or start >= best[0]):
            best = (start, fl)
    return best[1] if best else ["-O2", "-G8"]


def apply_overrides(flags, mode, asm):
    fl = [f for f in flags if f != "-mno-split-addresses"] if mode else list(flags)
    if mode == "N":
        fl.append("-mno-split-addresses")
    if asm:
        fl = [f for f in fl if f not in ("@ps2as", "@newas", "@eeas")]
        if asm != "default":
            fl.append("@" + asm)
    return fl


def expand(flags, toolchain):
    """Mirror tools/build_text.py: pseudo-flags become -B options placed last
    (gcc uses the last -B), after the default bin/ee- assembler."""
    out, bopts = [], ["-B" + os.path.join(toolchain, "bin", "ee-")]
    for f in flags:
        if f in ("@ee29", "@991111-01", "@ee296"):  # the compiler, not the assembler: see compile_c(), tools/ee29.py
            continue
        if f == "@eeas":  # Sony's ee-as, run by compile_c() itself (tools/eeas.py)
            continue
        if f == "@ps2as":
            bopts.append("-B" + os.environ.get("UYA_PS2AS_PREFIX", os.path.join(toolchain, "ee", "bin", "Ps2Ee")))
            out.append("-DNO_MACRO_INC")
        elif f == "@newas":
            bopts.append("-B" + os.path.join(toolchain, "ee", "bin") + os.sep)
        else:
            out.append(f)
    if any(f == "-DNO_MACRO_INC" for f in out):
        out = [f for f in out if not f.startswith("-Wa,")]  # Ps2EeAs rejects GNU as options
    return out + bopts


class Retail:
    def __init__(self, path):
        if not os.path.exists(path):
            sys.exit(f"{path} not found. Copy your own retail {os.path.basename(path)} to baserom/ "
                     "(it is gitignored and must never be committed).")
        elf = ELFFile(open(path, "rb"))
        self.segs = [(s["p_vaddr"], s.data()) for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"]

    def read(self, va, n):
        for base, data in self.segs:
            if base <= va < base + len(data):
                return data[va - base:va - base + n]
        return b""


def retail_size(name, fallback):
    t = targets.get()
    unit = t.unit_for(symbols.function_address(name))
    name = symbols.source(t.name, name)
    for d in ([unit.asm_dir] if unit else []) + [t.handwritten, t.remnants]:
        p = os.path.join(ROOT, d, name + ".s")
        if os.path.exists(p):
            m = re.search(r"nonmatching \w+, (0x[0-9A-Fa-f]+)", open(p, errors="ignore").read())
            if m:
                return int(m.group(1), 16)
    return fallback


MD = Cs(CS_ARCH_MIPS, CS_MODE_MIPS64 + CS_MODE_LITTLE_ENDIAN)


_REGN = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
         "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra").split()
# Capstone's generic MIPS64 mode can decode these as another CPU's instructions.
_QUAD_MEMORY = {0x1E: "lq", 0x1F: "sq", 0x36: "lqc2", 0x3E: "sqc2"}
# R5900 (EE) multimedia instructions (opcode 0x1C).
# MMI0/1/2/3 are selected by the function field, the operation by bits 6-10.
_MMI = {
    0x08: {0: "paddw", 1: "psubw", 2: "pcgtw", 3: "pmaxw", 4: "paddh", 5: "psubh", 6: "pcgth", 7: "pmaxh",
           8: "paddb", 9: "psubb", 10: "pcgtb", 16: "paddsw", 17: "psubsw", 18: "pextlw", 19: "ppacw",
           20: "paddsh", 21: "psubsh", 22: "pextlh", 23: "ppach", 24: "paddsb", 25: "psubsb", 26: "pextlb",
           27: "ppacb", 30: "pext5", 31: "ppac5"},
    0x28: {1: "pabsw", 2: "pceqw", 3: "pminw", 4: "padsbh", 5: "pabsh", 6: "pceqh", 7: "pminh", 10: "pceqb",
           16: "padduw", 17: "psubuw", 18: "pextuw", 20: "padduh", 21: "psubuh", 22: "pextuh", 24: "paddub",
           25: "psubub", 26: "pextub", 27: "qfsrv"},
    0x09: {0: "pmaddw", 2: "psllvw", 3: "psrlvw", 4: "pmsubw", 8: "pmfhi", 9: "pmflo", 10: "pinth",
           12: "pmultw", 13: "pdivw", 14: "pcpyld", 16: "pmaddh", 17: "phmadh", 18: "pand", 19: "pxor",
           20: "pmsubh", 21: "phmsbh", 26: "pexeh", 27: "prevh", 28: "pmulth", 29: "pdivbw", 30: "pexew",
           31: "prot3w"},
    0x29: {0: "pmadduw", 3: "psravw", 8: "pmthi", 9: "pmtlo", 10: "pinteh", 12: "pmultuw", 13: "pdivuw",
           14: "pcpyud", 18: "por", 19: "pnor", 26: "pexch", 27: "pcpyh", 30: "pexcw"},
}
_MMI_FN = {0x00: "madd", 0x01: "maddu", 0x04: "plzcw", 0x10: "mfhi1", 0x11: "mthi1", 0x12: "mflo1",
           0x13: "mtlo1", 0x18: "mult1", 0x19: "multu1", 0x1A: "div1", 0x1B: "divu1", 0x20: "madd1",
           0x21: "maddu1", 0x30: "pmfhl", 0x31: "pmthl", 0x34: "psllh", 0x36: "psrlh", 0x37: "psrah",
           0x3C: "psllw", 0x3E: "psrlw", 0x3F: "psraw"}


def ee_dis(word):
    """Text for an R5900-only instruction, or None."""
    op, rs, rt, rd = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
    r = lambda n: "$" + _REGN[n]
    if op in _QUAD_MEMORY:
        imm = word & 0xFFFF
        imm = imm - 0x10000 if imm & 0x8000 else imm
        reg = f"$vf{rt}" if op in (0x36, 0x3E) else r(rt)
        return f"{_QUAD_MEMORY[op]} {reg}, {hex(imm)}({r(rs)})"
    if op != 0x1C:
        return None
    fn, sa = word & 0x3F, (word >> 6) & 31
    if fn in _MMI:
        name = _MMI[fn].get(sa)
        return "%s %s, %s, %s" % (name, r(rd), r(rs), r(rt)) if name else None
    name = _MMI_FN.get(fn)
    if name is None:
        return None
    if fn in (0x34, 0x36, 0x37, 0x3C, 0x3E, 0x3F):
        return "%s %s, %s, %d" % (name, r(rd), r(rt), sa)
    return "%s %s, %s, %s" % (name, r(rd), r(rs), r(rt))


def dis(word):
    if word is None:
        return "-"
    op = word >> 26
    if op == 0x1C or op in _QUAD_MEMORY:
        ee = ee_dis(word)
        if ee:
            return ee
    ins = list(MD.disasm(struct.pack("<I", word), 0))
    if ins:
        return f"{ins[0].mnemonic} {ins[0].op_str}"
    return f".word 0x{word:08x}"


def text_c_context(name, own_src):
    """(context, source): the declarations the full build puts in front of
    `name` (build_text.function_context), and `own_src` without typedefs the
    context already defines identically."""
    import importlib.util
    spec = importlib.util.spec_from_file_location("build_text", os.path.join(ROOT, "tools", "build_text.py"))
    bt = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(bt)
    parts = bt.read_parts(targets.get().path("parts"))
    ctx = bt.function_context(None, parts, name, own_src=own_src)
    return ctx, bt.drop_repeated_typedefs(ctx, own_src)


def early_extern_metadata(text, sizes):
    if sizes is not None and not isinstance(sizes, dict):
        raise ValueError("early extern metadata must be a symbol-to-size dictionary")
    if not sizes:
        return text
    start = re.search(r"^\s*\.ent\s+\S+[^\n]*", text, re.M)
    if not start:
        raise ValueError("early extern metadata needs a compiler function entry")
    require_names = {}
    for symbol, size in sizes.items():
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", symbol) or type(size) is not int or size <= 0:
            raise ValueError("early extern metadata needs an identifier and positive integer size")
        require_names[symbol] = size
    declarations = {}
    pattern = re.compile(r"^\s*\.extern\s+([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(0x[0-9A-Fa-f]+|[0-9]+)\s*(?:#.*)?$")
    for line in text.splitlines():
        match = pattern.fullmatch(line)
        if match:
            symbol, size_text = match.groups()
            size = int(size_text, 16 if size_text.lower().startswith("0x") else 10)
            if symbol in declarations and declarations[symbol] != size:
                raise ValueError("conflicting compiler extern sizes for " + symbol)
            declarations[symbol] = size
    for symbol, size in require_names.items():
        if declarations.get(symbol) != size:
            raise ValueError("missing or different compiler-emitted extern size for " + symbol)
    metadata = "".join(".extern %s, %d\n" % (symbol, size) for symbol, size in require_names.items())
    return text[:start.start()] + metadata + text[start.start():]


def parse_extern_size(value):
    try:
        symbol, size_text = value.split("=", 1)
        size = int(size_text, 0)
    except ValueError:
        raise argparse.ArgumentTypeError("expected SYMBOL=SIZE")
    if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", symbol) or size <= 0:
        raise argparse.ArgumentTypeError("expected an identifier and positive size")
    return symbol, size


# The folders compile_c() made: the object it returns lives in one, so they go at the next check
# (reset()) or when the process ends. Kept, a carry's thousands of checks filled /tmp's inodes.
_TMPDIRS = []


def remove_tmpdirs():
    while _TMPDIRS:
        shutil.rmtree(_TMPDIRS.pop(), ignore_errors=True)


atexit.register(remove_tmpdirs)


ASM_BLOCK = re.compile(r"^[ \t]*(?:INCLUDE_ASM|ASM_FUNC|LINKER_REMNANT)\([^;\n]*\);?", re.M)


def without_asm_blocks(src, flags):
    """`src` as an @ps2as file's slice holds it. SN's assembler crashes on the .s files such a block
    includes, so the build assembles them on their own (build_text.file_slices())."""
    return ASM_BLOCK.sub("", src) if "@ps2as" in flags else src


def compile_c(src_path, flags, args, name=None):
    import build_text
    import eeas
    try:
        eeas.check_flags(flags)
    except ValueError as e:
        print("COMPILE ERROR\n" + str(e))
        return None
    src = without_asm_blocks(open(src_path).read(), flags)
    if LEVEL["names"] is not None:
        import level_tree
        src = level_tree.level_names(src, LEVEL["fe"])
        if not args.no_context:
            import build_text
            ctx = LEVEL["context"]
            src = build_text.drop_repeated_typedefs(ctx, src)
            src = '#line 1 "<source file context>"\n' + ctx + '#line 1 "%s"\n' % src_path + src
    elif US.get("context"):
        # NTSC-U C of a file config/us/joins.txt lists: after the C before it in its unit
        # (version_map.native_joined_context)
        import build_text
        ctx = US["context"]
        src = build_text.drop_repeated_typedefs(ctx, src)
        src = '#line 1 "<source file context>"\n' + ctx + '#line 1 "%s"\n' % src_path + src
    elif name and not args.no_context:
        # Compile in the same context as the full build: earlier #defines,
        # prototypes and .extern hints change code generation.
        ctx, src = text_c_context(name, src)
        src = '#line 1 "<source file context>"\n' + ctx + '#line 1 "%s"\n' % src_path + src
    if "common.h" not in src:
        src = '#include "common.h"\n' + src
    tmpdir = tempfile.mkdtemp(prefix="try_func_")
    _TMPDIRS.append(tmpdir)
    c_path = os.path.join(tmpdir, "t.c")
    o_path = os.path.join(tmpdir, "t.o")
    open(c_path, "w").write(src)
    gcc = os.path.join(args.toolchain, "bin", "ee-gcc2953.exe")
    s_path = os.path.join(tmpdir, "t.s")
    base = ([args.runner] if args.runner else []) + [gcc, "-I", "include", "-I", "."] + expand(flags, args.toolchain)
    # Without --runner the compiler is base[0], not base[1]: inserting at a fixed
    # index 2 swallowed "-S" as the argument of the preceding "-I" and gcc fell
    # through to the link step (ld: built in linker script:1: parse error).
    head = 2 if args.runner else 1
    source = (c_path if "@ee29" in flags or "@ee296" in flags else
              build_text.compiler_input(c_path, base[head:], s_path))
    cmd = base[:head] + ["-S"] + base[head:] + ["-o", s_path, source]
    if "@ee29" in flags:
        # Sony's 2.9-ee driver writes the assembly; the project's assembler (below) assembles it
        import ee29
        try:
            p = ee29.to_asm(flags, ["-I", "include", "-I", "."], c_path, s_path, cwd=ROOT,
                            path=getattr(args, "ee29", None), runner=args.runner, capture=True)
        except FileNotFoundError as e:
            print("COMPILE ERROR\n" + str(e))
            return None
        cmd = p.args
    elif "@ee296" in flags:
        # Sony's 2.96-ee cpp0 and cc1 write the assembly (tools/ee296.py); assembled below
        import ee296
        try:
            p = ee296.to_asm(flags, ["-I", "include", "-I", "."], c_path, s_path, cwd=ROOT,
                             path=getattr(args, "ee296", None), capture=True)
        except FileNotFoundError as e:
            print("COMPILE ERROR\n" + str(e))
            return None
        cmd = p.args
    else:
        p = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    if not p.returncode and os.path.exists(s_path):
        # retail's loop padding (tools/asm_filter.py), as in the full build
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import asm_filter
        assembly = open(s_path, newline="").read()
        try:
            assembly = early_extern_metadata(assembly, getattr(args, "early_extern_sizes", None))
        except ValueError as error:
            print("METADATA ERROR: " + str(error))
            return None
        # no short-loop padding for @ee29 and @ee296 ranges, nor for Sony's assembler (tools/ee29.py,
        # tools/eeas.py)
        library = "@ee29" in flags or "@ee296" in flags or "@eeas" in flags
        filtered = assembly if library else asm_filter.filter_asm(assembly, "@ps2as" in flags)
        open(s_path, "w", newline="").write(filtered)
        if "@eeas" in flags:
            # Sony's ee-as 2.10-ee instead of the driver's -c, with the full build's assembler options
            try:
                p2 = eeas.assemble(flags, [BUILD_AS_OPTIONS], s_path, o_path, cwd=ROOT,
                                   path=getattr(args, "eeas", None), capture=True)
            except FileNotFoundError as e:
                print("COMPILE ERROR\n" + str(e))
                return None
            cmd = p2.args
        else:
            cmd = (base[:head] + ["-c"] + base[head:] + build_text.assembler_language(base[head:])
                   + ["-o", o_path, s_path])
            p2 = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        p = subprocess.CompletedProcess(cmd, p2.returncode, p.stdout + p2.stdout, p.stderr + p2.stderr)
    if p.returncode or not os.path.exists(o_path):
        print("COMPILE ERROR\n" + " ".join(cmd) + "\n" + (p.stdout + p.stderr)[-3000:])
        if "<source file context>" in p.stdout + p.stderr:
            print("(an error in <source file context> means your file conflicts with an earlier "
                  "declaration in its source file (src/frontbin/); the full build would fail the same way. "
                  "--no-context compiles the file alone.)")
        return None
    if not dnas_step(o_path, open(s_path, errors="replace").read()):
        return None
    return o_path


def dnas_step(o_path, assembly):
    """The build's step for level 39's protected DNAS blocks (tools/dnas.py), on the object just
    compiled: the version's random words written into each block's stubs and the block encrypted,
    so the diff is against retail's stored bytes. On NTSC-U a block's row is under the name of the
    function's twin there. False (with the reason printed) when a block cannot be protected."""
    import dnas
    DNAS["plain"] = None
    if not dnas.has_blocks(assembly):
        return True
    name_of = None
    if version.is_us():
        import version_map
        if isinstance(US["names"], version_map.NativeNames):
            name_of = version_map.us_name
        else:
            names = US["names"]
            name_of = lambda fn: (names.level_pair(fn) or {}).get("us")
    notes = []
    with open(o_path, "rb") as f:
        before = f.read()
    try:
        if dnas.protect_object(o_path, name_of=name_of, notes=notes):
            off, size = dnas.read_object(before)["text"]
            DNAS["plain"] = before[off:off + size]
    except dnas.DnasError as e:
        print("DNAS ERROR\n%s" % e)
        return False
    for line in notes:
        print("note: " + line)
    return True


# an object with protected DNAS blocks: its .text before the step, for the listing of a diff
DNAS = {"plain": None}


def dnas_listing(name, size):
    """Retail's bytes of a function with its protected blocks decrypted (tools/dnas_blocks.py), for
    the listing of a diff: ciphertext says nothing. None when they cannot be read."""
    try:
        import dnas_blocks
        if name in US["places"]:
            number, place = US["names"].number, US["places"][name]
        else:
            number, place = LEVEL["names"].number, LEVEL["places"][name]
        words, _ = dnas_blocks.plain_words(number, place[0], max(size, place[1]))
        return struct.pack("<%dI" % len(words), *words)[:size]
    except (ValueError, KeyError, AttributeError, SystemExit):
        return None


# the assembler options tools/build.py gives every file (its cflags' -Wa,...), for @eeas ranges
BUILD_AS_OPTIONS = "-Wa,-I,include,-mips3,-mcpu=5900,-mabi=eabi"

_ADDRS = None


def program_gp():
    """The $gp of the program the check compares against (config/gp.tsv): the target's, on
    the disc --version names."""
    import gp
    return gp.gp_of(targets.get().name, version.V)


def symbol_address(name):
    """Real address of a symbol: symbol_addrs_resolved.txt first, then the
    source table and address keys (including aliases). None if unknown."""
    global _ADDRS
    if _ADDRS is None:
        _ADDRS = {}
        p = targets.get().path("symbols_resolved")
        if os.path.exists(p):
            for m in re.finditer(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", open(p).read(), re.M):
                _ADDRS[m.group(1)] = int(m.group(2), 16)
    if US["names"] is not None:
        return US["names"].expected(name)
    if LEVEL["names"] is not None:
        return LEVEL["names"].expected(name)
    if name in _ADDRS:
        return _ADDRS[name]
    import gp
    sda = gp.sda_value(name, program_gp())
    if sda is not None:
        return sda
    return symbols.address(name)


def sext16(v):
    return v - 0x10000 if v & 0x8000 else v


def resolve_relocations(elf, text):
    """Relocated instructions filled in with the real addresses, so a diff
    compares them fully. Masking them instead (the old behavior) hid real
    differences: two $gp stores swapped with each other differ only in their
    GPREL16 immediates, so a wrong statement order still reported MATCH.

    Returns ({offset: resolved word}, {offset: mask}) where the mask covers
    relocations whose symbol address is unknown (section-relative ones)."""
    resolved, mask = {}, {}
    symtab = list(elf.get_section_by_name(".symtab").iter_symbols())
    relocs = []
    for sec in elf.iter_sections():
        if isinstance(sec, RelocationSection) and sec.name in (".rel.text", ".rela.text"):
            relocs += list(sec.iter_relocations())
    relocs.sort(key=lambda r: r["r_offset"])
    word = lambda off: struct.unpack("<I", text[off:off + 4])[0]
    pending_hi = []
    for r in relocs:
        off, t = r["r_offset"], r["r_info_type"]
        sym = symtab[r["r_info_sym"]]
        addr = symbol_address(sym.name) if sym.name and sym["st_info"]["type"] != "STT_SECTION" else None
        ins = word(off)
        if addr is None:
            mask[off] = 0xFC000000 if t == 4 else 0xFFFF0000 if t in (5, 6, 7) else 0
            continue
        if t == 4:  # R_MIPS_26
            target = addr + ((ins & 0x3FFFFFF) << 2)
            resolved[off] = (ins & 0xFC000000) | ((target >> 2) & 0x3FFFFFF)
        elif t == 5:  # R_MIPS_HI16, resolved at its LO16
            pending_hi.append((off, sym.name, ins))
        elif t == 6:  # R_MIPS_LO16
            lo = sext16(ins & 0xFFFF)
            for hoff, hname, hins in [h for h in pending_hi if h[1] == sym.name]:
                full = addr + ((hins & 0xFFFF) << 16) + lo
                resolved[hoff] = (hins & 0xFFFF0000) | (((full + 0x8000) >> 16) & 0xFFFF)
            pending_hi = [h for h in pending_hi if h[1] != sym.name]
            resolved[off] = (ins & 0xFFFF0000) | ((addr + lo) & 0xFFFF)
        elif t == 7:  # R_MIPS_GPREL16
            resolved[off] = (ins & 0xFFFF0000) | ((addr + sext16(ins & 0xFFFF) - program_gp()) & 0xFFFF)
        else:
            mask[off] = 0
    for hoff, _, _ in pending_hi:  # HI16 without a LO16: fall back to masking
        mask[hoff] = 0xFFFF0000
    return resolved, mask


def diff_object(o_path, names, retail, quiet):
    with open(o_path, "rb") as _ef:
        elf = ELFFile(_ef)
        text = elf.get_section_by_name(".text").data()
        resolved, mask = resolve_relocations(elf, text)
        syms = {s.name: s for s in elf.get_section_by_name(".symtab").iter_symbols()}
    results = {}
    for name in names:
        s = syms.get(name) or syms.get(symbols.source(targets.get().name, name))
        if s is None:
            print(f"{name}: not in object"); results[name] = None; continue
        off, size = s["st_value"], s["st_size"]
        ours = text[off:off + size]
        if name in US["places"]:
            theirs = retail.read(*US["places"][name])
            if len(ours) < len(theirs):
                # one source entry holding several C functions (libgcc's _eh.c): the object's
                # following bytes are the entry's rest, as the build lays them out
                ours = text[off:off + len(theirs)]
        elif name in LEVEL["places"]:
            theirs = retail.read(*LEVEL["places"][name])
        else:
            theirs = retail.read(symbols.function_address(name), retail_size(name, size))
        n = max(len(ours), len(theirs)) // 4
        word = lambda b, i: struct.unpack("<I", b[i * 4:i * 4 + 4])[0] if i * 4 + 4 <= len(b) else None
        diffs, lines = 0, []
        # protected DNAS blocks: MATCH is decided on the stored words, as always; a diff lists
        # both sides with their blocks decrypted
        shown = None
        if DNAS["plain"] is not None:
            plain = dnas_listing(name, len(theirs))
            shown = (DNAS["plain"][off:off + len(ours)], plain) if plain is not None else None
        for i in range(n):
            a, b = word(ours, i), word(theirs, i)
            if a is not None and off + i * 4 in resolved:
                a = resolved[off + i * 4]
            m = mask.get(off + i * 4, 0xFFFFFFFF)
            same = (a is not None and b is not None and (a & m) == (b & m)) \
                or (a in (0, None) and b in (0, None))  # trailing alignment nops
            diffs += not same
            if shown:
                a = a if off + i * 4 in resolved else word(shown[0], i)
                b = word(shown[1], i)
            lines.append(("   " if same else "** ") + f"{dis(a):<40}| {dis(b)}")
        results[name] = diffs
        print(f"{name}: " + ("MATCH" if diffs == 0 else f"{diffs} diff"))
        # retail's zero words after the function beyond gcc's own alignment: the full build needs
        # TEXT_PADDING(N) after it in its file (tools/trailing_padding.py), or every later address moves
        aligned = (len(ours) + 7) & ~7
        extra = (len(theirs) - aligned) // 4 if len(theirs) > aligned else 0
        if diffs == 0 and extra and not any(theirs[aligned:]):
            print(f"{name}: note: retail has {extra} more zero word(s) after it than gcc's alignment; "
                  f"put TEXT_PADDING({extra}); after it in its file")
        if diffs and not quiet:
            if shown:
                print("   (the protected blocks are listed decrypted on both sides; ** marks a word whose "
                      "stored form differs)")
            print(f"   {'yours':<40}| retail")
            print("\n".join(lines))
    return results


def level_function(names, t):
    """Set LEVEL for checking level functions at one place: in `t` when it is a level that has
    them, else in the first one's canonical level. Returns (the level's target, flags)."""
    import level_catalogue as lc
    import level_symbols
    import level_tree
    import levels
    rows = lc.read_catalogue(version.cfg("levels", "functions.tsv", v="pal"))   # src/'s names are PAL's
    by_name = {r[0]: r for r in rows}
    for n in names:
        if n not in by_name:
            sys.exit("%s is not in config/levels/functions.tsv" % n)
    number = t.level if targets.is_level(t) else int(LEVEL_FUNC.match(names[0]).group(1))
    t = targets.get(levels.target_name(number))
    os.environ["UYA_TARGET"] = t.name
    for n in names:
        place = dict(by_name[n][5]).get(number)
        if place is None:
            sys.exit("%s is not in level %02d; its levels: %s" % (
                n, number, " ".join("%02d" % p[0] for p in by_name[n][5])))
        LEVEL["places"][n] = (place, by_name[n][2])
        print("%s: level %02d (%s) at 0x%08X, %d bytes" % (n, number, t.level_dir, place, by_name[n][2]))
    flags, ctx = level_tree.function_context(names[0], rows=rows)
    if flags is None:
        sys.exit("%s is not in src/levels/" % names[0])
    LEVEL.update(names=level_symbols.Level(number, rows, t.gp), context=ctx, fe=level_tree.front_end_names(rows))
    return t, flags


# --version us: the same C, with its own file's flags, against the NTSC-U disc. A PAL name is
# checked at its NTSC-U twin (config/us/map.tsv, tools/version_map.py); the names it uses are read
# as the NTSC-U disc has them (version_map.UsNames); any name whose NTSC-U value is not known is
# masked. US["context"]: what a native file config/us/joins.txt lists is compiled after.
US = {"places": {}, "names": None, "context": None}


def us_function(names, t, level=None):
    """Point the diff at the NTSC-U places of `names` (PAL names, or src/us/ names). Returns
    the NTSC-U dump to read."""
    import version_map
    m = version_map.load()
    program = "levels" if LEVEL["names"] is not None else t.name
    number = None
    for n in names:
        place = m.us_place(program, n, level)
        if place is None:
            sys.exit("%s has no NTSC-U twin (config/us/map.tsv); its code differs there" % n)
        number, addr, size = place
        US["places"][n] = (addr, size)
        print("%s: NTSC-U %s at 0x%08X, %d bytes" % (n, "level %02d" % number if number else program, addr, size))
    US["names"] = version_map.UsNames(m, program, number)
    import levels
    return levels.elf_path(number) if number else levels.core_elf_path(program)


def reset():
    """Forget what an earlier check in this process left behind (tools/check_batch.py runs many checks
    in one process): the level and NTSC-U places and names, the symbol table, the DNAS listing, the
    compiler's folders."""
    global _ADDRS
    remove_tmpdirs()
    _ADDRS = None
    LEVEL.clear()
    LEVEL.update(places={}, names=None, context=None, fe=set())
    US.clear()
    US.update(places={}, names=None, context=None)
    DNAS["plain"] = None


def check_whole_level(args, name, flags, sony=False):
    """Compile the PAL owner and verify one function slice at every NTSC-U placement."""
    import shutil
    import c_function_slice
    import gp
    import level_symbols
    import levels
    import version_map

    m = version_map.load()
    pairs = m.level_pair_rows(name)
    native_sources = version_map.native_sources_by_us_name()
    if any(("levels", pair["us"]) in native_sources for pair in pairs):
        raise ValueError("a whole PAL owner slice cannot replace an existing NTSC-U native source")
    rows = {r[0]: r for r in m.us_level_rows()}
    size = LEVEL["places"][name][1]
    sites = {}
    for pair in pairs:
        row = rows.get(pair["us"])
        same_protection = sony and version_map.same_dnas_shape(name, pair["us"], size, row[2] if row else None)
        if ((pair["status"] not in ("check", "nomatch", "match")
             and not (pair["status"] == "differs" and same_protection)) or not row or row[4] or row[2] != size
                or not row[5] or any(n in sites for n, _ in row[5])):
            raise ValueError("requires equal-sized, disjoint NTSC-U twins of the selected function")
        sites.update(row[5])

    if sony:
        import c_level_context
        rel = os.path.relpath(args.file, ROOT).replace(os.sep, "/")
        c_level_context.check_and_slice(args, name, rel, flags, size, sites, m, BUILD_AS_OPTIONS)
        print("Original and rebased Sony level function checked on both discs")
        print("%s: MATCH" % name)
        return
    args.no_context = True
    whole = compile_c(args.file, flags, args, name)
    if whole is None:
        return
    isolated = os.path.join(os.path.dirname(whole), "slice.o")
    c_function_slice.slice_text_function(whole, isolated, name, size)
    obj = level_symbols.read_object(isolated)
    for level, address in sites.items():
        data = Retail(levels.elf_path(level)).read(address, size)
        known = version_map.UsNames(m, "levels", level)
        target_gp = gp.gp_of(levels.target_name(level), "us")
        c_function_slice.verify_placement(obj, data, address, target_gp, known.expected)
    if args.keep_object:
        os.makedirs(os.path.dirname(os.path.abspath(args.keep_object)), exist_ok=True)
        shutil.copy(isolated, args.keep_object)
    print("Whole PAL owner slice checked at all %d NTSC-U placements" % len(sites))
    print("%s: MATCH" % name)


def main(argv=None):
    """One check, as the command line gives it (ARGV: the arguments after the program's name;
    default sys.argv's, from which version.py has already taken --version)."""
    reset()
    argv = ["check.py"] + (sys.argv[1:] if argv is None else list(argv))
    t = targets.from_argv(argv)
    us_level = t.level if targets.is_level(t) else None
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("names", nargs="*")
    ap.add_argument("--mode", choices=["S", "N"])
    ap.add_argument("--as", dest="asm", choices=["default", "ps2as", "newas", "eeas"])
    ap.add_argument("--flags", default="")
    ap.add_argument("--early-extern-size", action="append", type=parse_extern_size, default=[],
                    help="promote a matching compiler-emitted extern size before its first use (SYMBOL=SIZE)")
    ap.add_argument("--all-modes", action="store_true")
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--no-context", action="store_true",
                    help="compile the file alone, without the declarations its source file (src/frontbin/) puts in front of it")
    ap.add_argument("--whole-level", action="store_true",
                    help="check a single NTSC-U function from its whole PAL C owner")
    ap.add_argument("--native", action="store_true",
                    help="with --version us: the C is NTSC-U's own (src/us/), named by NTSC-U addresses")
    ap.add_argument("--keep-object", help="also save the compiled object here (tools/c_objects.py)")
    ap.add_argument("--object", help="diff this object instead of compiling FILE.c: the full build's object of "
                    "FILE.c (build/.../src/<unit>/<file>.o), compiled exactly as the build compiles it")
    ap.add_argument("--toolchain", default=DEFAULT_TOOLCHAIN)
    ap.add_argument("--runner", default=os.environ.get("UYA_RUNNER"))
    ap.add_argument("--ee29", default=None, help="Sony ee-gcc 2.9-ee folder for @ee29 ranges (tools/ee29.py)")
    ap.add_argument("--ee296", default=None, help="Sony ee-gcc 2.96-ee folder for @ee296 ranges (tools/ee296.py)")
    ap.add_argument("--eeas", default=None, help="Sony's ee-as 2.10-ee program for @eeas ranges (default: env "
                    "UYA_EEAS; tools/eeas.py)")
    ap.add_argument("--retail", default=t.path("elf"))
    args = ap.parse_args(argv[1:])
    args.early_extern_sizes = {}
    for symbol, size in args.early_extern_size:
        if symbol in args.early_extern_sizes and args.early_extern_sizes[symbol] != size:
            ap.error("conflicting early extern sizes for " + symbol)
        args.early_extern_sizes[symbol] = size

    with open(args.file) as _sf:
        src = _sf.read()
    aliases = srcnames.aliases(src)
    names = [aliases.get(n, n) for n in args.names] or definitions(src)
    if not names:
        sys.exit("no game function definitions found; pass the function name")
    m = LEVEL_FUNC.match(names[0])
    if args.native:
        # NTSC-U's own C (src/us/): NTSC-U names, the file's flags (config/us/text_parts.txt), no PAL context
        if not version.is_us():
            sys.exit("--native is for --version us")
        import version_map
        alone, args.no_context = args.no_context, True
        base, args.retail = version_map.native_function(names, t, args.file, US)
        rel = os.path.relpath(os.path.abspath(args.file), ROOT).replace(os.sep, "/")
        if rel in version_map.us_joins() and not alone:
            # compiled after the C before it in its unit (config/us/joins.txt); --no-context: alone
            try:
                sources, US["context"] = version_map.native_joined_context(rel)
            except ValueError as error:
                sys.exit("%s (config/us/joins.txt): %s" % (rel, error))
            print("compiled after: %s" % ", ".join(sources))
        m = LEVEL_FUNC.match(version_map.us_name(names[0]))
        if m:
            # a level function pads its div.s / sqrt.s and lays out its sq saves from config/levels/ (the level target)
            import levels
            os.environ["UYA_TARGET"] = levels.target_name(int(m.group(1)))
    elif m:
        default = args.retail == t.path("elf")
        t, base = level_function(names, t)
        if default:
            args.retail = t.path("elf")
    else:
        base = flags_for(symbols.function_address(names[0]))
    if version.is_us() and not args.native:
        args.retail = us_function(names, t, us_level)
    if args.whole_level:
        import level_symbols
        import level_tree
        rel = os.path.relpath(args.file, ROOT).replace(os.sep, "/")
        if (not version.is_us() or args.native or len(names) != 1 or not m
                or args.mode or args.asm or args.flags or args.early_extern_sizes or args.all_modes or args.object
                or t.level != int(m.group(1))):
            ap.error("--whole-level needs one function in its canonical PAL owner with its original flags")
        sony = level_tree.sony_context_owner(rel, base)
        if not sony and not level_tree.whole_c_owner(names[0], rel):
            ap.error("--whole-level needs a supported PAL source unit")
        print("flags:", " ".join(base))
        try:
            check_whole_level(args, names[0], base, sony)
        except (ValueError, level_symbols.Differ) as error:
            print("Whole PAL owner slice rejected: %s" % error)
        return
    retail = Retail(args.retail)
    print("flags:", " ".join(base))

    combos = [(args.mode, args.asm)]
    if args.all_modes:
        combos = [("S", "default"), ("S", "ps2as"), ("N", "default"), ("N", "ps2as")]
    extra = args.flags.split()
    for mode, asm in combos:
        if "@eeas" in extra and not asm:
            # --flags=@eeas: Sony's assembler in place of the file's (as --as eeas)
            asm, extra = "eeas", [f for f in extra if f != "@eeas"]
        flags = apply_overrides(base, mode, asm) + extra
        if args.all_modes:
            print(f"--- mode {mode}, assembler {asm}")
        o = args.object or compile_c(args.file, flags, args, names[0])
        if o and args.keep_object:
            import shutil
            os.makedirs(os.path.dirname(os.path.abspath(args.keep_object)), exist_ok=True)
            kept = o
            if US.get("context") and not args.object:
                # the build links the function alone: its .text and relocations out of the unit
                import c_function_slice
                kept = os.path.join(os.path.dirname(o), "slice.o")
                try:
                    c_function_slice.slice_text_function(o, kept, names[0], US["places"][names[0]][1],
                                                         calls_out=True)
                except ValueError as error:
                    print("%s: no object kept: %s" % (names[0], error))
                    kept = None
                    if os.path.exists(args.keep_object):
                        os.remove(args.keep_object)
            if kept:
                shutil.copy(kept, args.keep_object)
        if o:
            diff_object(o, names, retail, args.quiet or args.all_modes)


if __name__ == "__main__":
    main()
