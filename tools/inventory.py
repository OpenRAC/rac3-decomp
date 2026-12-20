#!/usr/bin/env python3
"""inventory.py: every function of every program, found from the binaries alone.

    python3 tools/inventory.py              # the counts, and how they compare with src/
    python3 tools/inventory.py --diff NAME  # every difference with src/ for one program
    python3 tools/inventory.py --write      # config/inventory.tsv (and the levels' catalogue input)

The methods are rac1-decomp's (tools/overlays.py split(), code_size(); tools/overlay_remnants.py),
applied the same way to every code section: frontbin's .text, boot_elf's core.text and .text,
i5bootn's .text and the .text of the 49 level programs (tools/levels.py dump). Nothing is taken
from another decompilation's lists or from splat.

Function starts (split()):
  - the start of the section, the entry point, and every jal (or bgezal/bltzal) target inside it;
  - the instruction after a `jr $ra` and its delay slot, skipping the zero words after it;
  - after a `j` and its delay slot, when what follows the zero words is a frame opener
    (`addiu $sp, $sp, -N`): a tail call that ends a function;
  - a frame opener right after a zero word (a function the alignment padding precedes);
  - in boot_elf's core.text only, the first word after linker fill (0xCDCDCDCD): the linker fills
    only between objects, so the next object starts there and the fill is padding (AFTER_FILL).

A function's size is its bytes without the zero words after it, but with the nop in the delay
slot of its last jump (code_size()); the zero words are padding, not code. An entry made only of
zero words or linker fill (0xCDCDCDCD) is padding, not a function.

Linker remnants (rac1-decomp's rule, docs/ASM_CLASSIFICATION.md there): what the linker left of a
function it stripped, its last word. An entry is a remnant when, in its program:
  - it starts on an 8-byte boundary, and every word of it is either zero or fill, or a word that
    is not a jump or branch (no delay slot), with at least one such word;
  - the code before it is finished: going back over earlier remnants, there is a `jr $ra` and
    its delay slot, a `j` and its delay slot, or the start of the section;
  - nothing reaches it: no branch or jump lands on one of its words, and no word of the
    program (code or data) holds one of their addresses.
Remnants are counted as functions, as rac1-decomp counts them (finished original bytes).
"""
import argparse
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import levels  # noqa: E402

JR_RA = 0x03E00008
FILL = 0xCDCDCDCD
# The sections whose entries also start after linker fill (split()'s after_fill). The rule holds for
# every program (the linker fills only between objects), but it is applied to boot_elf's engine core
# only: in frontbin and boot_elf's .text it also cuts func_003A0130 (NTSC-U func_0039B198), a shared
# frontbin function whose copies sit in 51 levels, and the level catalogue (tools/level_catalogue.py)
# is cut by this split() and names its frontbin copies from config/inventory.tsv: extending it renames
# those level functions (config/levels/functions.tsv, src/levels/, config/frontend_pairs.tsv,
# include/bytematch_names.h), a change of its own.
AFTER_FILL = {("boot_elf", "core.text")}
import version  # noqa: E402
INVENTORY = version.cfg("inventory.tsv")
# NTSC-U function starts no rule above finds: a linker remnant with no padding after it to cut at
# (and, in frontbin, linker fill, which AFTER_FILL leaves alone there), so the remnant and the next
# function come out as one entry. Each start is the function after the remnant:
#   frontbin 0x395FE8: after the remnant `daddu $2, $10, $0` + nop (PAL LINKER_REMNANT func_0039ADD0),
#     the empty function PAL has as C func_0039ADD8 (its twin);
#   frontbin 0x39B1C0: after the remnant `addiu $sp, $sp, 0xB0` + nop and eight fill words (PAL
#     func_003A0130), the hand-written SPR-DMA leaf (PAL's ASM_FUNC func_003A0138 without its fill);
#   boot_elf 0x3A0400: after the same remnant (PAL func_003A0510; no fill on NTSC-U), the same leaf
#     (PAL's ASM_FUNC func_003A0540).
#   mp_core 0x17E5F0, 0x17E708, 0x17E788: each after the remnant `addiu $sp, $sp, 0x10` + nop, the
#     lobby requests NTSC-U adds (types 9 and 19) and the one PAL has as C func_0017E698;
#   mp_core 0x28B7C0: after twelve fill words, the hand-written SPR-DMA leaf (PAL's ASM_FUNC
#     func_0028B800), as frontbin's 0x39B1C0;
#   mp_core 0x296040: after the remnants that PAL keeps as LINKER_REMNANT func_00295FB0, the
#     function PAL has as C func_00296050.
US_EXTRA = {"frontbin": {0x00395FE8, 0x0039B1C0}, "boot_elf": {0x003A0400},
            "mp_core": {0x0017E5F0, 0x0017E708, 0x0017E788, 0x0028B7C0, 0x00296040}}


def words(b):
    return struct.unpack("<%dI" % (len(b) // 4), b[:len(b) // 4 * 4])


def is_frame_opener(x):
    return x >> 16 == 0x27BD and x & 0x8000


def split(w, base, extra=(), after_fill=False):
    """rac1-decomp's split(): [(word index, word count)] of each entry of a code section.
    after_fill: the first word after linker fill starts an entry too (AFTER_FILL)."""
    n = len(w)
    starts = {0} | {(a - base) // 4 for a in extra if base <= a < base + 4 * n}
    for i, x in enumerate(w):
        if x >> 26 == 3:
            t = ((x & 0x3FFFFFF) << 2) | (base & 0xF0000000)
            if base <= t < base + 4 * n:
                starts.add((t - base) // 4)
        elif is_branch_link(x):
            t = branch_target(x, base + 4 * i)
            if base <= t < base + 4 * n:
                starts.add((t - base) // 4)
        if (x == JR_RA or x >> 26 == 2) and i + 2 < n:
            j = i + 2
            while j < n and w[j] == 0:
                j += 1
            if x == JR_RA or (j < n and is_frame_opener(w[j])):
                starts.add(j)
        if is_frame_opener(x) and i and w[i - 1] == 0:
            starts.add(i)
        if after_fill and i and w[i - 1] == FILL and x != FILL:
            starts.add(i)
    s = sorted(x for x in starts if x < n)
    return [(a, b - a) for a, b in zip(s, s[1:] + [n])]


def is_branch_link(x):
    """bltzal, bgezal, bltzall, bgezall: a call (the hand-written VU0 routines call this way)."""
    return x >> 26 == 1 and (x >> 16) & 0x1F in (0x10, 0x11, 0x12, 0x13)


def ends_in_jump(x):
    """jr, j or b (beq $0, $0): a last instruction whose delay slot follows it."""
    return (x & 0xFC1FFFFF) == 0x00000008 or x >> 26 == 2 or x >> 16 == 0x1000


def code_words(ws):
    """rac1-decomp's code_size(), in words."""
    k = len(ws)
    while k and ws[k - 1] == 0:
        k -= 1
    if k < len(ws) and k and ends_in_jump(ws[k - 1]):
        return k + 1
    return k


def has_delay_slot(x):
    """A jump or branch: its next word is a delay slot."""
    op = x >> 26
    if op == 0:
        return x & 0x3F in (0x08, 0x09)                    # jr, jalr
    if op == 1:
        return (x >> 16) & 0x1F in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)   # bltz.. bgezall
    if op in (2, 3) or 4 <= op <= 7 or 0x14 <= op <= 0x17:
        return True
    if op in (0x11, 0x12) and (x >> 21) & 0x1F == 8:         # bc1x, bc2x
        return True
    return False


def branch_target(x, addr):
    op = x >> 26
    if op in (2, 3):
        return ((addr + 4) & 0xF0000000) | ((x & 0x3FFFFFF) << 2)
    if (op == 1 and (x >> 16) & 0x1F in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) or 4 <= op <= 7 or \
            0x14 <= op <= 0x17 or (op in (0x11, 0x12) and (x >> 21) & 0x1F == 8):
        off = x & 0xFFFF
        off -= 0x10000 if off & 0x8000 else 0
        return addr + 4 + 4 * off
    return None


class Section:
    def __init__(self, program, name, base, data, others=()):
        self.program, self.name, self.base = program, name, base
        self.w = words(data)
        self.others = others            # every other loaded section's words (pointers in data)
        self.vtable = set()             # function pointers of the lvl.* dispatch tables
        self.entry = None               # the program's entry point, when it is in this section

    def entries(self, extra=(), proven=None):
        """[(address, size, kind)] kind: "function" or "remnant"; padding left out. EXTRA:
        addresses that start a function whatever else holds. PROVEN: {start: end} of functions
        whose extent a byte-identical build of their C proves: no start inside one."""
        w, base = self.w, self.base
        proven = proven or {}
        extra = set(extra) | set(proven) | ({self.entry} if self.entry else set())
        # a function pointer in the program's data (outside the dispatch tables) that points just
        # after finished code (a return or jump and its delay slot, then zero words) starts one;
        # the join below still applies to it (a jump table's case can look the same)
        lo, hi = base, base + 4 * len(w)
        after = set()
        for ws in self.others:
            for x in ws:
                if lo < x < hi and not x & 3:
                    k0 = k = (x - base) // 4 - 1
                    while k > 0 and w[k] == 0:
                        k -= 1
                    # w[k] a jump is finished code only when its delay slot (a nop) lies before
                    # x; when k == k0, x is the jump's delay slot itself (a data word such as
                    # 0x00410000 that happens to equal that address), not a start
                    if k >= 1 and (w[k - 1] == JR_RA or w[k - 1] >> 26 == 2
                                   or (k < k0 and (w[k] == JR_RA or w[k] >> 26 == 2))):
                        after.add(x)
        raw = split(w, base, set(extra) | after | self.vtable, (self.program, self.name) in AFTER_FILL)
        if proven:
            spans = sorted(proven.items())
            import bisect
            keys = [a for a, _ in spans]
            def inside(x):
                i = bisect.bisect_right(keys, x) - 1
                return i >= 0 and keys[i] < x < spans[i][1]
            merged = []
            for a, n in raw:
                if merged and inside(base + 4 * a):
                    merged[-1] = (merged[-1][0], merged[-1][1] + n)
                else:
                    merged.append((a, n))
            raw = merged
        self.protected = set(extra)
        reached = set()
        for i, x in enumerate(w):
            t = branch_target(x, base + 4 * i)
            if t is not None:
                reached.add(t)
        lo, hi = base, base + 4 * len(w)
        pointed = {x for x in w if lo <= x < hi and not x & 3}
        for ws in self.others:
            pointed |= {x for x in ws if lo <= x < hi and not x & 3}
        raw = self.joined(raw, pointed)
        out = []
        for a, n in raw:
            ws = w[a:a + n]
            if all(x in (0, FILL) for x in ws):
                continue
            out.append([base + 4 * a, ws])
        result = []
        for k, (addr, ws) in enumerate(out):
            size = 4 * code_words(ws) if any(ws) else 4 * len(ws)
            kind = "function"
            if self.is_remnant(addr, ws, result, reached, pointed):
                kind = "remnant"
                size = 4 * code_words_plain(ws)
            result.append((addr, size, kind))
        return result

    def joined(self, raw, pointed):
        """Joined functions (rac1-decomp's config/overlays/joined.tsv rule, applied from the
        bytes): a conditional branch never leaves its function, so a start that one crosses (a
        branch before it to after it, or after it back to before it) is not a function start,
        unless a jal reaches it or a dispatch table points at it. Such a piece is an early
        return, a trap block or a loop after a return of the function before it."""
        w, base = self.w, self.base
        n = len(w)
        jal = set()
        cover = [0] * (n + 2)
        for i, x in enumerate(w):
            if x >> 26 == 3:
                jal.add(((x & 0x3FFFFFF) << 2) | (base & 0xF0000000))
            elif is_branch_link(x):
                jal.add(branch_target(x, base + 4 * i))
            elif x >> 26 != 2:
                t = branch_target(x, base + 4 * i)
                if t is not None and base <= t < base + 4 * n:
                    j = (t - base) // 4
                    lo, hi = min(i, j), max(i, j)
                    cover[lo + 1] += 1
                    cover[hi + 1] -= 1
        crossed, c = [False] * (n + 1), 0
        for k in range(n + 1):
            c += cover[k]
            crossed[k] = c > 0
        out = []
        for a, m in raw:
            addr = base + 4 * a
            if out and crossed[a] and addr not in jal and addr not in self.vtable and addr not in self.protected:
                pa, pn = out[-1]
                out[-1] = (pa, pn + m)
                continue
            out.append((a, m))
        return out

    def is_remnant(self, addr, ws, before, reached, pointed):
        if addr % 8:
            return False
        if not any(x not in (0, FILL) for x in ws):
            return False
        for i, x in enumerate(ws):
            if x in (0, FILL):
                continue
            if has_delay_slot(x):
                return False
        n = len(ws)
        if any(addr + 4 * i in reached or addr + 4 * i in pointed for i in range(n)):
            return False
        # the code before it is finished
        k = (addr - self.base) // 4
        if k == 0:
            return True
        j = k - 1
        while j >= 0 and self.w[j] in (0, FILL):
            j -= 1
        # back over earlier remnants
        rem = [(a, a + n) for a, n, kind in before if kind == "remnant"]
        while j >= 0:
            at = self.base + 4 * j
            r = next((r for r in reversed(rem) if r[0] <= at < r[1]), None)
            if r is None:
                break
            j = (r[0] - self.base) // 4 - 1
            while j >= 0 and self.w[j] in (0, FILL):
                j -= 1
        if j < 1:
            return j < 0
        # a return or jump whose delay slot is the word after it, or was a nop (skipped above)
        last, prev = self.w[j], self.w[j - 1]
        return prev == JR_RA or prev >> 26 == 2 or last == JR_RA or last >> 26 == 2


def code_words_plain(ws):
    k = len(ws)
    while k and ws[k - 1] in (0, FILL):
        k -= 1
    return k


def elf_sections(path):
    return elf_sections_of(open(path, "rb").read())


def elf_sections_of(d):
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    shnum, shstr = struct.unpack_from("<HH", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(shnum)]
    st = sh[shstr][4]
    out = []
    for s in sh:
        name = d[st + s[0]:d.index(b"\0", st + s[0])].decode()
        if s[3] and s[1] != 8 and s[5]:
            out.append((name, s[3], d[s[4]:s[4] + s[5]], s[2]))
    return out


# the core programs' code sections that hold EE code (.vutext is VU microcode, not counted)
CORE = {"frontbin": [".text"], "boot_elf": ["core.text", ".text"], "i5bootn": [".text"]}
# the multiplayer program unpacked from i5bootn (tools/targets.py MP_CORE, tools/levels.py
# mp_core_image()): counted with the core programs on both discs
MP_CORE = {"mp_core": ["core.text", ".text"]}
CORE_SECTIONS = dict(CORE, **MP_CORE)


def inventory_programs():
    """{program: [code section]} of the programs config/inventory.tsv lists (both versions)."""
    return dict(CORE_SECTIONS)


def program_sections(program, path, code_names):
    secs = elf_sections(path)
    out = []
    for name, base, data, _ in secs:
        if name in code_names:
            others = [words(d) for n, _, d, _ in secs if n != name]
            sec = Section(program, name, base, data, others)
            for n, _, d, _ in secs:
                if n.startswith("lvl."):
                    sec.vtable |= set(words(d))
            entry = struct.unpack_from("<I", open(path, "rb").read(0x20), 0x18)[0]
            if base <= entry < base + len(data):
                sec.entry = entry
            out.append(sec)
    return out


def all_sections():
    """{program: [Section]} for the core programs and the levels."""
    out = {}
    for prog, names in CORE.items():
        out[prog] = program_sections(prog, levels.core_elf_path(prog), names)
    for number in sorted(levels.NAMES):
        p = levels.elf_path(number)
        if os.path.exists(p):
            out[levels.dirname(number)] = program_sections(levels.dirname(number), p, [".text"])
    return out


# --- identity: what two copies of a function share (rac2-decomp's tools/levels.py identity()) ---

MEM = {0x1A, 0x1B, 0x1E, 0x1F, *range(0x20, 0x30), 0x31, 0x36, 0x37, 0x39, 0x3E, 0x3F}
# Every level program, frontbin and boot_elf's front end replace the memory from the lowest
# .lit (0x1D5680); below it, the engine core's code and data are resident and the same for all.
RESIDENT_END = 0x1D5680


def resident_end(program):
    """The end of the code and data PROGRAM shares with every program at the same addresses:
    RESIDENT_END for boot_elf and the programs that replace its upper memory, 0 for mp_core, a
    program of its own whose engine core sits at other addresses on each disc."""
    return 0 if program == "mp_core" else RESIDENT_END


def identity(b, address=0, resident_to=RESIDENT_END):
    """The words of one function with only its address fields masked: jump targets, the high
    half of a RAM address (lui), $gp offsets and the offsets on a register that holds an address.
    Every other immediate is compared, so two routines that differ in a constant, a stack slot
    or a field offset stay two functions. Jumps and address halves into the resident core are
    compared too: they are the same in every program. ADDRESS is the function's start; RESIDENT_TO
    the end of the resident core (resident_end(): 0 masks every address)."""
    w = list(words(b))
    while w and w[-1] == 0:
        w.pop()
    hi = resident_to >> 16
    tainted, grew = set(), True
    while grew:
        grew = False
        for x in w:
            op, rs, rt, rd = x >> 26, (x >> 21) & 31, (x >> 16) & 31, (x >> 11) & 31
            new = None
            if op == 0x0F and 0x10 <= x & 0xFFFF < 0x200:
                new = rt
            elif op in (0x09, 0x19) and rs in tainted:
                new = rt
            elif op == 0 and x & 0x3F in (0x21, 0x2D, 0x25) and (rs in tainted or rt in tainted):
                new = rd
            if new and new not in tainted:
                tainted.add(new)
                grew = True
    out, resident = [], {}
    for k, x in enumerate(w):
        op, rs, rt, imm = x >> 26, (x >> 21) & 31, (x >> 16) & 31, x & 0xFFFF
        if op in (2, 3):
            target = ((address + 4 * k) & 0xF0000000) | ((x & 0x3FFFFFF) << 2)
            if not (address and target < resident_to):
                x &= 0xFC000000
        elif op == 0x0F:
            resident[rt] = 0x10 <= imm < hi
            if 0x10 <= imm < 0x200 and not resident[rt]:
                x &= 0xFFFF0000
        elif rs in resident and resident[rs] and (op in MEM or op in (0x09, 0x0D, 0x19)) and rs != 29:
            pass
        elif rs == 28 and op >= 8:
            x &= 0xFFFF0000
        elif (op in MEM or op in (0x09, 0x0D, 0x19)) and rs != 29:
            small = imm < 0x1000 or imm >= 0xF000
            if rs in tainted or (rs != 0 and op != 0x0D and not small):
                x &= 0xFFFF0000
        out.append(x)
    return struct.pack("<%dI" % len(out), *out)


def fingerprint(b, address=0, resident_to=RESIDENT_END):
    import hashlib
    return hashlib.sha1(identity(b, address, resident_to)).hexdigest()[:16]


def proven_extents(program):
    """{start: end} of the functions a core program's sources have as C (tools/progress.py
    entries): a byte-identical build proves where each starts and ends. On NTSC-U, the places
    where C of src/ checks MATCH (config/us/map.tsv, tools/version_map.py)."""
    if version.is_us():
        import version_map
        return version_map.proven(program)
    import progress
    import targets
    es = progress.entries(targets.EXECUTABLES[program])
    out = {}
    for i, (_, u, a, k) in enumerate(es):
        if k == "C":
            out[a] = es[i + 1][2] if i + 1 < len(es) and es[i + 1][1] is u else u.end
    return out


def core_inventory(only=None):
    """[(program, section, address, size, kind)] of the core programs (ONLY: just those)."""
    rows = []
    for prog, names in inventory_programs().items():
        if only and prog not in only:
            continue
        proven = proven_extents(prog)
        for s in program_sections(prog, levels.core_elf_path(prog), names):
            extra = US_EXTRA.get(prog, set()) if version.is_us() else set()
            for addr, size, kind in s.entries(extra=extra, proven=proven):
                rows.append((prog, s.name, addr, size, kind))
    return rows


def read_inventory(path=INVENTORY):
    """{program: [(section, address, size, kind)]} from config/inventory.tsv."""
    out = {}
    for line in open(path):
        if line.startswith("#") or not line.strip():
            continue
        prog, sec, a, n, kind = line.rstrip("\n").split("\t")
        out.setdefault(prog, []).append((sec, int(a, 16), int(n), kind))
    return out


HEAD = """# Every function of the core programs%s, found from the binaries (tools/inventory.py --write):
# program, section, address, size in bytes (without the padding after it), kind (function or remnant).
"""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true", help="rewrite config/inventory.tsv")
    ap.add_argument("--program", action="append", choices=sorted(inventory_programs()),
                    help="find only this program's functions; --write keeps the other programs' rows")
    a = ap.parse_args()
    rows = core_inventory(a.program)
    by = {}
    for r in rows:
        by.setdefault((r[0], r[1]), []).append(r)
    for (p, s), rs in by.items():
        print("%s %s: %d functions (%d of them linker remnants), %d bytes of code"
              % (p, s, len(rs), sum(1 for r in rs if r[4] == "remnant"), sum(r[3] for r in rs)))
    print("core: %d functions, %d bytes" % (len(rows), sum(r[3] for r in rows)))
    if a.write:
        if a.program:
            kept = read_inventory(INVENTORY)
            rows = [(p, sec, x, n, k) for p in inventory_programs() for sec, x, n, k in kept.get(p, [])
                    if p not in a.program] + rows
            order = list(inventory_programs())
            rows.sort(key=lambda r: order.index(r[0]))
        with open(INVENTORY, "w", newline="\n") as f:
            f.write(HEAD % ("" if not version.is_us() else " on the NTSC-U disc"))
            for r in rows:
                f.write("%s\t%s\t%08X\t%d\t%s\n" % r)
        print("wrote", os.path.relpath(INVENTORY, ROOT))


if __name__ == "__main__":
    main()
