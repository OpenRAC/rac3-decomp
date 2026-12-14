/* 2026-12-12 (note only; C body below kept at 4 diffs): under `-x c++ -fno-rtti -fno-exceptions` (SN cc1plus),
 * GNU C++ named return value (`void *func_003EE760(void *object) return r { r = object; ... }` with `do { } while (0)`
 * around `half = 0.5f;`) drops frontbin `func_003EE760` from 4 to 2 differences: `$v0` is set early enough that
 * local-alloc gives the vtable address `$a0` instead of `$v0` as in retail, leaving only a 2-row swap between
 * `move $v0, $s0` and `lui $v1, 0x80f0`. Kept as a note since the file compiles as C. */
/* k11 (2026-12-11, Opus 5.5): 4 differences (frontbin, the file's line; 6 before), 4 also for the boot_elf twin
 * func_003EEB18 with --as ps2as. It uses do { } while (0) around `half = 0.5f;`: flow counts those refs one loop
 * level deeper, so local-alloc gives 0.5 $f0 and 0.01 $f1 as retail (10 without). Left: one sched1 tie in block 0
 * (rank_for_schedule): the vtable store issues before the copy `$2 = r116`, so local-alloc gives the vtable
 * address $v0 where retail has $a0. */
/* k9 a3 retake4 (2026-12-10, stopped at wind-down; no new C tried beyond one C++ ctor check):
 * - Correction to b8's weight model (haifa-sched.c find_insn_reg_weight): reg_weight++ for EVERY SET,
 *   memory stores included, then -1 per REG_DEAD/REG_UNUSED note. So the vtable store and the copy
 *   `$2 = r116` (last use of r116 in the original stream) are both weight 0, and the stores whose value
 *   dies there are 0 too; priority ties at 2 for all (USE links are LINK_COST_FREE), class 3 for all,
 *   depend_count 1 each, so luid decides and the copy (always last in luid) loses to the vtable store
 *   in cycle 5, where both issue (memory + alu unit) and only their issue order differs from retail.
 * - What would put it first, from rank_for_schedule: (a) the copy at priority 3 (a true dependent of
 *   the copy other than the final USE, with its own dependent), (b) a copy weight of -1 (a second
 *   REG_DEAD/REG_UNUSED note on it) or a vtable store of weight 1 (its value live past the store),
 *   (c) a second forward dependence on the copy (a later insn writing $2 or r116, or reading $2),
 *   which wins on depend_count before luid. None of these is tested; each needs a source shape that
 *   leaves an extra insn or note before flow/sched1 and nothing in the final code.
 * - A plain g++ ctor (Root/Mid/Leaf, Leaf::Leaf() with the six member stores in the body,
 *   -fno-exceptions -fno-rtti through SN cc1plus) gives the C form exactly: `la $2,vt; sw $2,8;
 *   move $2,$16`, so the front end adds nothing before sched1 here. Untested: -fexceptions with a
 *   member that has a destructor (EH region notes are scheduling barriers in sched_analyze). */
/* k9 b8 retake4 (2026-12-10), sched pass research (haifa-sched.c rank_for_schedule / find_insn_reg_weight /
 * priority, ee-gcc 2.9 source in ~/RACSwarm/permute-rac2/cwork/src/gcc; dumps with -da on the file line):
 * - Retail needs sched1 (before reload) to output `$2 = obj` before the vtable store: then $2 is live over the
 *   vtable pseudo and local-alloc gives it $4 (color $3), and sched2 (luid = sched1 order, copy and stores tie on
 *   priority/class/depend_count) keeps the copy first. The final store order is then pure sched1 weight+luid:
 *   source order 8, 30, 18, 34, 1C, 38, 2C reproduces retail's 8, 30, 1C, 38, 18, 34, 2C exactly (weight 0 = the
 *   store where its value dies, +1 otherwise; `sw $0` is +1); only the copy is misplaced (10 diff).
 * - Why no C order moves the copy: every store and the copy have priority 2 (cost 1 to the block-final USE, which
 *   gets an anti-dep from every insn with no other dependent, LINK_COST_FREE), weight 0 for the copy (obj dies
 *   there) and for the vtable store (vtable dies there), class 3 (latency 1), depend_count 1 each (the USE), so
 *   INSN_LUID decides and the copy is always the last insn of the block. Sched1 at t=3/4 is full (issue rate 2)
 *   with the four constants (priority 3+). So retail's RTL must have had the copy earlier in the insn stream, or a
 *   second dependent on it, or the vtable value live past its store: none reachable from plain C here (callee
 *   declared void / void*(void*) / int() / void(void*) x four store orders: 6 best, 16 checks).
 * - Matched sibling func_003EFF18 (src/frontbin/3EFEB8.c) follows the same model: copy right after the vtable
 *   store, vtable in $2. Left: find a front-end construct that emits `$2 = this` before the member stores
 *   (g++ return-value handling in constructors, parms_have_cleanups pseudo return, named return value). */
/* c9 (2026-12-07): written as a g++ 2.95 constructor, which is what it is (func_003ED988 calls its own base
 * constructor, stores its vtable at +8 and returns the object): class Root { int f0, f4; virtual ... } (vptr at 8),
 * Mid (the base, with an asm label for func_003ED988), Leaf with f2C/f30/f34/f38, `Leaf::Leaf() { ... }`, compiled
 * by SN's cc1plus (-x c++ on the file's line). All 1370 forms (each subset of Leaf's members in the mem-initializer
 * list, the rest and f18/f1C in the body in every order; also with a virtual destructor) give 6 at best, 2 of them
 * the unresolved vtable symbol: the vtable address takes $v0 and `move $v0, $s0` follows its store, as in C. */
/* s7 (2026-12-01): the callee takes and returns the object (src/frontbin/3ED988.c defines `O_3E8420 *func_003ED988(O_3E8420 *p)`, src/frontbin/3EDDA0.c calls it with the object): that prototype and a struct type for the object are the natural form, but alone they leave 6 (best store order f8, f30, f18, f2C, f1C, f34, f38; the vtable address then takes $v0 where retail has $a0). sched1 ranks the `$v0 = p` move (priority 1, register weight +1) below every store, so it never comes before the vtable store as retail needs. Field types (f2C float or int, f30 unsigned, f8 a pointer) do not change it. */
/* s6 (2026-12-01): all 5040 orders of the seven plain stores tried (tools/check.py --target frontbin): none below 6; 6 also with the two float pairs as chained assignments (x18 = x1C = 0.5f, x34 = x38 = 0.01f) in every statement order. The store order is not what is missing. */
/* r2d (2026-11-30): the file line plus -fno-schedule-insns (9) or -fno-schedule-insns2 (10), natural store order and the 6-diff order: no flag lever either. */
/* w2a (2026-11-30), tried without gain: inline helpers: a base wrapper that calls func_003ED988 and returns the object, an init helper (void, or returning the object, as the return value), a statement expression; with the 6-diff and the natural store order: 6 / 10. */
/* US draft of func_003EE760 (rac3-uya-decomp func_003E91F8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` (a single-function override). */
/* Plain-C near miss (2026-11-22): the C below has no pins, barriers or volatile and is
   6 differences (tools/check.py, see nonmatching/README.md). The US draft's form, which reaches
   MATCH only with register pins and empty asm barriers (not allowed here), is kept as a study
   aid in the comment at the end of this file. */

/* localdecomp:start func_003EE760 */
extern void func_003ED988(void);
extern unsigned char D_001D9738[];

void *func_003EE760(unsigned char *object) {
    float half;

    func_003ED988();
    do {
        half = 0.5f;
    } while (0);
    *(void **)(object + 8) = D_001D9738;
    *(int *)(object + 0x30) = 0x80F00000;
    *(float *)(object + 0x18) = half;
    *(float *)(object + 0x1C) = half;
    *(float *)(object + 0x34) = 0.01f;
    *(float *)(object + 0x38) = 0.01f;
    *(int *)(object + 0x2C) = 0;
    return object;
}
/* localdecomp:end func_003EE760 */
