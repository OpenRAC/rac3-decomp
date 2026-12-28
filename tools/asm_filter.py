#!/usr/bin/env python3
"""asm_filter.py: make compiled loops come out the way retail's assembler made them.

The R5900 has a hardware bug with very short loops, so the assembler that
built retail pads every loop to at least 6 instructions (counting the branch
and its delay slot) with nops right before the backward branch. Retail
frontbin has 142 such padded loops and not a single loop shorter than 6.

None of the assemblers we have does exactly that:
  bin/ee-as.exe  never pads a short loop, in either .set mode;
  Ps2EeAs        pads every loop to 7, one nop too many.

So between gcc and the assembler, this filter rewrites every backward branch
that closes a loop of 6 or fewer instructions (in noreorder mode, or in
reorder mode, where ee-as gives the branch a delay-slot nop but no padding):
it adds nops before the branch until the loop is 6 long, and writes the branch
as a raw `.word` whose offset the assembler computes from the label. A raw
.word is data to the assembler, so neither assembler pads it again, and the
branch bytes are the ones the assembler would have produced. In reorder mode
the delay-slot nop the assembler would have added is written out after it.

Loops whose body contains a macro instruction (a load from a symbol, `li`,
...) are left alone, since their length isn't known before assembly (unless
insn_count can tell how the assembler will expand them). Inline asm
(#APP ... #NO_APP) and .include'd asm files are left alone; the INCLUDE_ASM
files already carry raw branches (tools/fix_short_loops.py).

Used by tools/build_text.py, tools/try_func.py, localdecomp and
tools/permuter_setup.py, so every path compiles C the same way:

    ee-gcc -S ... -o part.s part.c
    python tools/asm_filter.py part.s          # rewrites in place
    python tools/asm_filter.py --ps2as part.s  # an @ps2as range
    ee-gcc -c ... -o part.o part.s
"""
import os, re, sys

REG = {**{"$%d" % i: i for i in range(32)},
       **{"$" + n: i for i, n in enumerate(
           "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split())},
       "$s8": 30}

# mnemonic -> (encoder taking register operands) ; the label is the last operand
TWO = {"beq": 4, "bne": 5, "beql": 0x14, "bnel": 0x15}
ONE = {"blez": 6, "bgtz": 7, "blezl": 0x16, "bgtzl": 0x17}
REGIMM = {"bltz": 0, "bgez": 1, "bltzl": 2, "bgezl": 3, "bltzal": 0x10, "bgezal": 0x11}
BC1 = {"bc1f": 0, "bc1t": 1, "bc1fl": 2, "bc1tl": 3}
PSEUDO_Z = {"beqz": "beq", "bnez": "bne", "beqzl": "beql", "bnezl": "bnel"}


def encode(mn, ops):
    """Branch opcode bits without the offset, or None if not a known branch."""
    if mn in PSEUDO_Z:
        return encode(PSEUDO_Z[mn], [ops[0], "$0"])
    if mn == "b":
        return encode("beq", ["$0", "$0"])
    if mn in TWO:
        return (TWO[mn] << 26) | (REG[ops[0]] << 21) | (REG[ops[1]] << 16)
    if mn in ONE:
        return (ONE[mn] << 26) | (REG[ops[0]] << 21)
    if mn in REGIMM:
        return (1 << 26) | (REG[ops[0]] << 21) | (REGIMM[mn] << 16)
    if mn in BC1:
        return (0x11 << 26) | (8 << 21) | (BC1[mn] << 16)
    return None


BRANCH_RE = re.compile(r"^(\s*)([a-z0-9]+)\s+(.*?)\s*(#.*)?$")
LABEL_RE = re.compile(r"^\s*([$.\w]+):")


SIMPLE_OPS = re.compile(r"^(addu|addiu|subu|and|andi|or|ori|xor|xori|nor|slt|slti|sltu|sltiu|sll|srl|sra|sllv|srlv|srav|"
                        r"daddu|daddiu|dsubu|dsll|dsrl|dsra|dsll32|dsrl32|dsra32|move|negu|not|lui|"
                        r"lb|lbu|lh|lhu|lw|lwu|ld|sb|sh|sw|sd|lwc1|swc1|l\.s|s\.s|lq|sq|"
                        r"add\.s|sub\.s|mul\.s|neg\.s|abs\.s|mov\.s|c\.\w+\.s|cvt\.\w+\.\w+|mtc1|mfc1|"
                        r"movz|movn|mult|multu|mult1|multu1|div|divu|mflo|mfhi|nop)$")


def insn_count(lines, noreorder=True, small=frozenset(), ps2as=False, defined=frozenset()):
    """Number of machine instructions in these .s lines, or None if unsure
    (macro instructions, which may expand to more than one word).

    `noreorder` is the .set mode at the first line. In reorder mode the
    assembler gives every branch and jump its own delay-slot nop (ee-as never
    moves an instruction into the slot), so there they count as two words.

    With `ps2as`, a reorder-mode load or store of a global that is neither
    `.extern`ed small (`small`) nor defined (`defined`) earlier counts as two
    words: single-pass Ps2EeAs doesn't know it is small yet, so it expands the
    macro to `lui` and the access (docs/compiler_matrix_findings.md)."""
    n = 0
    for l in lines:
        s = l.split("#", 1)[0].strip()
        if s.startswith(".set"):
            if "noreorder" in s:
                noreorder = True
            elif re.search(r"\breorder\b", s):
                noreorder = False
        if s.startswith(".word"):
            n += 1  # a raw instruction (inline asm, or a branch this filter already rewrote)
            continue
        am = re.match(r"\.(p2align|align)\s+(\d+)", s)
        if am and int(am.group(2)) > 2:
            return None  # 8-byte or wider padding inside the body: its length isn't known here
        if not s or s.startswith(".") or LABEL_RE.match(l):
            continue
        m = re.match(r"([a-z0-9.]+)\s*(.*)", s)
        if m and (m.group(1) in ("jal", "jalr", "b", "j", "jr") or m.group(1) in TWO or m.group(1) in ONE
                  or m.group(1) in REGIMM or m.group(1) in BC1 or m.group(1) in PSEUDO_Z):
            n += 1 if noreorder else 2  # its label operand is not a macro
            continue
        if m and m.group(1) == "li":
            im = re.match(r"^\$\w+\s*,\s*(-?\d+|-?0x[0-9a-fA-F]+)\s*(#.*)?$", m.group(2))
            if im and -0x8000 <= int(im.group(1), 0) <= 0xFFFF:
                n += 1  # a small immediate is a single addiu/ori
                continue
            if im and -0x80000000 <= int(im.group(1), 0) <= 0xFFFFFFFF and not int(im.group(1), 0) & 0xFFFF:
                n += 1  # low half zero: a single lui
                continue
            return None
        if m and m.group(1) == "la" and ps2as and not noreorder:
            # Ps2EeAs expands `la $r, SYM` of a global it doesn't know is small to
            # lui + addiu, as it does the loads and stores above.
            lm = re.match(r"^\$\w+\s*,\s*([A-Za-z_][\w.$]*)(\s*[+-]\s*(\d+|0x[0-9a-fA-F]+))?\s*$", m.group(2))
            if lm and lm.group(1) not in small and lm.group(1) not in defined:
                n += 2
                continue
            return None
        if not m or not SIMPLE_OPS.match(m.group(1)):
            return None
        ops = m.group(2)
        # a symbol operand (not reg, not N(reg), not a small number) is a macro
        last = ops.split(",")[-1].strip() if ops else ""
        if last and not re.match(r"^(\$\w+|-?\d+|-?0x[0-9a-fA-F]+|-?\d*\(\$\w+\)|-?0x[0-9a-fA-F]+\(\$\w+\)|%\w+\([^)]*\)(\(\$\w+\))?)$", last):
            # A load/store of a symbol the assembler already knows is small (an
            # earlier `.extern SYM, N` with N <= 8, the -G8 limit) is a single
            # $gp-relative word, not a lui/op macro pair.
            sm = re.match(r"^([A-Za-z_.$][\w.$]*)(\s*[+-]\s*(\d+|0x[0-9a-fA-F]+))?$", last)
            if not (sm and re.match(r"^(l[bhwd]u?|s[bhwd]|lwc1|swc1|l\.s|s\.s)$", m.group(1))):
                return None
            if sm.group(1) not in small:
                if not (ps2as and not noreorder and re.match(r"^[A-Za-z_]", sm.group(1))
                        and sm.group(1) not in defined):
                    return None
                n += 1  # Ps2EeAs's lui (the access itself is counted below)
        if m.group(1) in ("li",):
            return None
        if m.group(1) in ("div", "divu"):
            dops = [o.strip() for o in ops.split(",")]
            if not (len(dops) == 2 or (len(dops) == 3 and dops[0] in ("$0", "$zero"))):
                return None  # `div rd, rs, rt` is an assembler macro (several words)
        n += 1
    return n


# 13 retail functions save $ra with `sq` (16-byte slot) where gcc 2.95.3 writes
# `sd`, and the ones that also save $s registers lay the slots out ascending
# ($s0 lowest, $ra highest) where gcc puts $ra lowest. No compiler or flag we
# have produces that. The slot set and the frame size are the same, so for the
# functions listed in config/<program>/sq_ra_funcs.txt (compiled without -fopt-stack, which
# already gives sq for the $s registers) every callee-saved save and restore is
# rewritten to the slot retail uses. $ra is written as a raw word (sq =
# 0x7FBF0000 | off, lq = 0x7BBF0000 | off, base $sp), like the retail .s files,
# except in a branch delay slot under SN's Ps2EeAs (an @ps2as range), which
# crashes on a .word there (gcc often schedules the $ra save into one): that
# one is written as the instruction, which Ps2EeAs assembles to the same word.
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import targets  # noqa: E402
import jump_table_padding  # noqa: E402


def _sq_ra_file():
    return targets.get().path("sq_ra_funcs")


# Level functions, by catalogue name (config/levels/sq_ra_funcs.txt), as LEVEL_DIVS below:
# check.py and the NTSC-U objects compile level C under those names; tools/level_tree.py
# writes each level's table (_sq_ra_file()) under that level's names.
LEVEL_SQ_RA = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                           "config", "levels", "sq_ra_funcs.txt")


SAVE_RE = re.compile(r"^(\s*)(sd|sq|ld|lq)\s+\$(1[6-9]|2[0-3]|30|31|fp),\s*(\d+)\(\$sp\)\s*(#.*)?$")
SAVE_ORDER = [16, 17, 18, 19, 20, 21, 22, 23, 30, 31]
DELAY_SLOT_RE = re.compile(r"^(b\w*|j|jal|jr|jalr)$")




_TABLES = {}


def _file_state(path):
    try:
        st = os.stat(path)
    except OSError:
        return None
    return (st.st_size, st.st_mtime_ns, st.st_ino)


def _memo(name, paths, read):
    """READ() (a table from the files PATHS), read again only when one of the files changed: the
    build filters hundreds of files a run, against the same tables."""
    k = (name,) + tuple((p, _file_state(p)) for p in paths)
    if k not in _TABLES:
        _TABLES[k] = read()
    return _TABLES[k]


def sq_ra_funcs():
    """The functions of config/<program>/sq_ra_funcs.txt and config/levels/sq_ra_funcs.txt (a
    frozenset; the same object while the files do not change)."""
    return _memo("sq_ra", (_sq_ra_file(), LEVEL_SQ_RA), _read_sq_ra_funcs)


def _read_sq_ra_funcs():
    out = set()
    for path in (_sq_ra_file(), LEVEL_SQ_RA):
        try:
            with open(path) as f:
                out |= {l.split("#")[0].strip() for l in f if l.split("#")[0].strip()}
        except OSError:
            pass
    return frozenset(out)


def in_delay_slot(lines, i):
    """Whether line i follows a branch or jump (the previous instruction line)."""
    for p in reversed(lines[:i]):
        f = p.split("#")[0].split()
        if f:
            return bool(DELAY_SLOT_RE.match(f[0]))
    return False


def sq_rewrite(lines, ps2as=False):
    """lines: one function's .s lines, from .ent to .end."""
    saves = []  # (index, is_store, reg, offset, indent, line ending)
    for i, l in enumerate(lines):
        body = l.rstrip("\r\n")
        m = SAVE_RE.match(body)
        if m:
            saves.append((i, m.group(2) in ("sd", "sq"), (30 if m.group(3) == "fp" else int(m.group(3))), int(m.group(4)),
                          m.group(1), l[len(body):]))
    # Only loads that restore a saved (register, slot) pair count as restores;
    # an incoming stack argument loaded into $s0/$s1 (ld $17, 0x20($sp) in a
    # leaf such as func_00386D98) is not a restore and is left alone.
    stored = {(s[2], s[3]) for s in saves if s[1]}
    saves = [s for s in saves if s[1] or (s[2], s[3]) in stored]
    regs = sorted({s[2] for s in saves}, key=SAVE_ORDER.index)
    offs = sorted({s[3] for s in saves})
    if regs and len(regs) != len(offs):
        # A callee-saved register can also be stored as data (func_L01_003225F8 keeps a
        # 64-bit constant in $20 and writes it into two locals with sd): count only the
        # stores whose slot the function also loads back into the same register.
        loaded = {(s[2], s[3]) for s in saves if not s[1]}
        saves = [s for s in saves if (s[2], s[3]) in loaded]
        regs = sorted({s[2] for s in saves}, key=SAVE_ORDER.index)
        offs = sorted({s[3] for s in saves})
    if not regs or len(regs) != len(offs):
        return lines
    new_off = dict(zip(regs, offs))
    for i, store, reg, off, ind, nl in saves:
        o = new_off[reg]
        if reg == 31 and not (ps2as and in_delay_slot(lines, i)):
            w = (0x7FBF0000 if store else 0x7BBF0000) | o
            lines[i] = f"{ind}.word 0x{w:08X}  # {'sq' if store else 'lq'} $31,{o}($sp){nl}"
        else:
            lines[i] = f"{ind}{'sq' if store else 'lq'} {'$fp' if reg == 30 else '$' + str(reg)},{o}($sp){nl}"
    return lines


def metadata_name(name, table, paired=False):
    """The emitted name's measured row, or its real PAL context/counterpart row on US."""
    if name in table:
        return name
    import version
    if version.is_us():
        if re.fullmatch(r"pal_func_L\d\d_[0-9A-F]{8}\w*", name):
            return name[4:]
        if paired and name.startswith("func_U_L"):
            import version_map
            return version_map.native_level_counterpart(name)
    return name


def sq_pass(text, ps2as=False):
    funcs = sq_ra_funcs()
    if not funcs:
        return text
    out, buf, cur = [], [], None
    for line in text.splitlines(True):
        s = line.strip()
        em = re.match(r"\.ent\s+(\S+)", s)
        if cur is None and em and metadata_name(em.group(1), funcs) in funcs:
            cur, buf = em.group(1), [line]
            continue
        if cur is not None:
            buf.append(line)
            if re.match(r"\.end\s", s):
                out.extend(sq_rewrite(buf, ps2as))
                cur, buf = None, []
            continue
        out.append(line)
    out.extend(buf)
    return "".join(out)


# Retail pads most div.s / sqrt.s with 0-3 nops, which neither gcc nor an assembler
# in reorder mode keeps. config/frontbin/divs_nops.txt (tools/gen_divs_nops.py) lists, per
# function, the count in front of each div.s/sqrt.s in order; they go back in as
# raw .words. A function whose div.s/sqrt.s count differs from the table is left alone.
def _divs_file():
    return targets.get().path("divs_nops")


DIVS_RE = re.compile(r"^\s*(div\.s|sqrt\.s)\s")


# Level functions' counts, by catalogue name (config/levels/divs_nops.txt): check.py and the
# NTSC-U objects compile level C under those names; a level's build tree renames them, and
# tools/level_tree.py writes that level's table (_divs_file()) under its names.
LEVEL_DIVS = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                          "config", "levels", "divs_nops.txt")


def divs_table():
    """{function: counts} of config/<program>/divs_nops.txt and config/levels/divs_nops.txt (the
    same object while the files do not change: do not modify it)."""
    return _memo("divs", (_divs_file(), LEVEL_DIVS, os.environ.get("UYA_DIVS_NOPS") or os.devnull), _read_divs_table)


def _read_divs_table():
    rows = []
    # UYA_DIVS_NOPS: the counts of a Japanese or Korean program (tools/asian.py), which replace the others
    for path in (_divs_file(), LEVEL_DIVS, os.environ.get("UYA_DIVS_NOPS") or os.devnull):
        try:
            with open(path) as f:
                rows += [l.split("#")[0].split() for l in f]
        except OSError:
            pass
    # a count may end in "w": that div.s is also written as a raw .word, so an
    # assembler that pads div.s on its own (Ps2EeAs after an FPU move) leaves it alone
    return {r[0]: [x if x.endswith("w") else int(x) for x in r[1:]] for r in rows if len(r) > 1}


def _divs_word(line):
    m = re.match(r"\s*div\.s\s+\$f(\d+)\s*,\s*\$f(\d+)\s*,\s*\$f(\d+)\s*$", line.split("#")[0])
    if not m:
        return None
    fd, fs, ft = (int(x) for x in m.groups())
    return 0x46000003 | (ft << 16) | (fs << 11) | (fd << 6)


def divs_rewrite(lines, counts):
    idx = [i for i, l in enumerate(lines) if DIVS_RE.match(l)]
    if len(idx) != len(counts):
        return lines
    for i, n in reversed(list(zip(idx, counts))):
        ind = re.match(r"\s*", lines[i]).group(0)
        nl = lines[i][len(lines[i].rstrip("\r\n")):] or "\n"
        if isinstance(n, str):
            w = _divs_word(lines[i])
            n = int(n[:-1])
            if w is not None:
                lines[i] = f"{ind}.word 0x{w:08X}  # {lines[i].strip()}{nl}"
        lines[i:i] = [f"{ind}.word 0x00000000  # nop before div.s{nl}"] * n
    return lines


def divs_pass(text):
    table = divs_table()
    if not table:
        return text
    out, buf, cur = [], [], None
    for line in text.splitlines(True):
        s = line.strip()
        em = re.match(r"\.ent\s+(\S+)", s)
        if cur is None and em:
            name = em.group(1)
            counts = table.get(metadata_name(name, table, paired=True))
            if counts is not None:
                cur, buf, selected_counts = name, [line], counts
                continue
        if cur is not None:
            buf.append(line)
            if re.match(r"\.end\s", s):
                out.extend(divs_rewrite(buf, selected_counts))
                cur, buf = None, []
            continue
        out.append(line)
    out.extend(buf)
    return "".join(out)


EXTERN_RE = re.compile(r"^\s*\.extern\s+([A-Za-z_.$][\w.$]*)\s*,\s*(\d+|0x[0-9a-fA-F]+)")


def small_externs(lines, limit=8):
    """Symbols declared `.extern SYM, N` with 0 < N <= limit in these lines.
    A single-pass assembler only knows a symbol is small after its .extern."""
    out = set()
    for l in lines:
        m = EXTERN_RE.match(l)
        if m and 0 < int(m.group(2), 0) <= limit:
            out.add(m.group(1))
    return frozenset(out)


COMM_RE = re.compile(r"^\s*\.(?:l?comm|globl)\s+([A-Za-z_.$][\w.$]*)")


def defined_symbols(lines):
    """Symbols this file defines (a label, .comm/.lcomm or .globl) in these lines."""
    out = set()
    for l in lines:
        m = LABEL_RE.match(l) or COMM_RE.match(l)
        if m:
            out.add(m.group(1))
    return frozenset(out)


def filter_asm(text, ps2as=False):
    """`ps2as`: the output goes to Ps2EeAs (an @ps2as range); see insn_count."""
    out, labels, noreorder, app = [], {}, False, False
    text = sq_pass(text, ps2as)
    text = divs_pass(text)
    for line in text.splitlines(True):
        s = line.strip()
        if s.startswith("#APP"):
            app = True
        elif s.startswith("#NO_APP"):
            app = False
        if app:
            out.append(line)
            continue
        m = LABEL_RE.match(line)
        if m:
            labels[m.group(1)] = (len(out), noreorder)
        if s.startswith(".set"):
            if "noreorder" in s:
                noreorder = True
            elif re.search(r"\breorder\b", s):
                noreorder = False
        if s.startswith((".ent", ".end")) and not s.startswith(".endif"):
            labels = {}  # labels are per function
        bm = BRANCH_RE.match(line)
        if bm and not s.startswith("."):
            mn = bm.group(2)
            ops = [o.strip() for o in bm.group(3).split(",")]
            target = ops[-1] if ops else ""
            if target in labels:
                try:
                    bits = encode(mn, ops[:-1])
                except KeyError:
                    bits = None
                at, mode = labels[target]
                n = (insn_count(out[at + 1:], mode, small_externs(out[:at + 1]),
                                ps2as, defined_symbols(out[:at + 1]) if ps2as else frozenset())
                     if bits is not None else None)
                if n is not None and n + 2 <= 6:
                    ind = bm.group(1)
                    out.append(f"{ind}nop\n" * (4 - n))
                    out.append(f"{ind}.word 0x{bits:08X} | ((({target} - . - 4) >> 2) & 0xFFFF)"
                               f"  # {mn} {bm.group(3)}\n")
                    if not noreorder:
                        # reorder mode: the assembler would have added the
                        # delay-slot nop after a real branch, not after a .word.
                        # Written as a .word too: a plain nop here is an
                        # instruction ee-as may move into the delay slot of a
                        # jal that follows the loop, losing a word.
                        out.append(f"{ind}.word 0x00000000  # nop (delay slot)\n")
                    continue
        out.append(line)
    output = "".join(out)
    if ps2as and targets.is_level(targets.get()):
        return jump_table_padding.mark_end(output)
    return output


def main():
    args = sys.argv[1:]
    ps2as = "--ps2as" in args
    for p in (a for a in args if a != "--ps2as"):
        t = open(p, newline="").read()
        open(p, "w", newline="").write(filter_asm(t, ps2as))


if __name__ == "__main__":
    main()
