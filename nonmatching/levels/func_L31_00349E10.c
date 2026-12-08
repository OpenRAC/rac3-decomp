/* p12 (2026-12-07): MATCH under `-mvu0-use-vf0-vf2 ... @ps2as`. With the byte store written as a wrap,
 * `m->b8 = (s32)lerp(...) % 256;` (as matched func_L30_00343E10), this C gives 185 of 185 with
 * `--flags="-mvu0-use-vf0-vf2 @ps2as"` (5 before; the words that were left came from combine's USE insns at the
 * head of the block). The block now includes vu0.h itself (vu0_q was undeclared in the file's context). Left to do:
 * the two flags on L31_00349DD0.c's line (or a cut) and a recheck of the file's other functions. */
/* c7 (2026-12-06, nobetter): of true_dependence's exits, only disjoint alias sets are reachable from C here (two
 * restrict pointers are sibling subsets of float's set, so mems_in_disjoint_alias_sets_p says they cannot alias;
 * one restrict pointer is a child of float's set and still conflicts). Both sums through `f32 *__restrict v =
 * m->v10` and `q = &p->f10`: 87 (v takes a register, the allocation moves); only q restrict: 5; only v: 87.
 * A pending-list flush (more than 32 refs, or a call, between the store and the load) cannot happen in this block. */
/* c6 (2026-12-06), still 5. Mechanism: sched2 keeps the LOG_LINKS sched1 made inside a block (haifa-sched only drops
 * the inter-block ones after reload). sched1 gives the p->f14 load (257) a true memory link to the v10[0] store (252):
 * two argument pointers may alias. That link survives into sched2, so the load waits the store's 2 cycles (t=9). In sched2
 * alone the link would be anti only: 257 writes $f0, which 252 reads; the register anti link is added first and the memory
 * check is skipped once a link exists. That gives retail's order exactly (load t=8, li.s 128 t=9). So in retail the
 * load had no sched1 link to the store: it was created after sched1 (reload, local-alloc moving an equivalence), or
 * sched1 flushed the pending lists in between. Tried: do-while(0) around either add 20 / both 29 / the second 31, the v10[0]
 * add copied into both branches (cross-jump) 25, both adds copied 86, -fno-schedule-insns 88; -fno-expensive-optimizations,
 * -fno-caller-saves, -fno-regmove, -fno-cse-follow-jumps, -fno-rerun-cse-after-loop, -fno-peephole: 5. */
/* w2 (2026-12-02): 5 diff. Retail and this C both load p->f14 after the v10[0] store; retail issues it one slot earlier (a sched tie, not aliasing). const views of p: still 5. Compiled as C++ (cc1plus, `-x c++`): identical code; the two sums through a C++ Vec3 temporary and an inline addxz helper: 97 (the temporary goes to the stack); plain locals read before the sums: 27. */
/* r2b (2026-11-30): sched2 dump: li.s 128 (276, prio 56) only wins because the p->f14 load (257, prio 63) waits 2 cycles on its true memory dependence on the v10[0] store (252); retail behaves as if the two cannot alias. Tried: the sums with operands swapped 10, a v10 pointer local 87, the v10[2] update first 11, the w4 or-operands swapped 7, the casts left implicit 5. */
/* w2c (2026-11-30): p->f10/p->f14 read into locals before the stores 27, both sums in locals 27, v10[2] read before the v10[0] store 5, q = &p->f10 5, const f14 (and f10) fields with cast stores 39 / 127: still 5. */
/* Fix pass (2026-11-28, Claude Opus): in the sched2 dump of the join block the p->f14 load (insn 257) depends on
 * the m->v10[0] store (252: two incoming pointers, which may alias), so it waits from t=7 to t=9 and li.s 128.0f
 * (276) takes the memory slot at t=8. Retail issues the load in the cycle right after the store, as if the two did
 * not alias (only the $f0 anti-dependence). -fstrict-aliasing / -fargument-noalias do not give it (85 / 128 diff). */
/* Wave 14c c52 (2026-11-28): 5 raw differences (was 23) under the existing line
 * '-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as' (L31_0034A740.c), at L31 and L36
 * (tools/check.py --flags '-mvu0-use-vf0-vf2 @ps2as', wc52/func_L31_00349E10/p1-31.log, p1-36.log); cut
 * 0x00349E10-0x0034A0F8 (L36 0x0034B270-0x0034B558), divs row func_L31_00349E10 2 2 2 0 0 (committed).
 * Changed against the existing draft: the callee prototype. func_L03_0034B148 is f32 (s32, s32, f32) (its matched
 * definition in L03_0034B128.c); retail passes m->hA in $a0 (the lh at +0x1B4 feeds both the alpha and the call)
 * and p->h8 in $a1 (the lh at +0x220 feeds both `hi` and the call). With the one-argument prototype the join block's
 * loads and registers were wrong (the 17 aligned words of the old note); with the real arguments the whole join's
 * registers and load order match. Left: retail issues the p->f14 load before li.s 128.0f and the v10[2] add before
 * the hA*128 mul (sched2 puts li.s 128.0 in the memory slot at the cycle after the v10[0] store; retail leaves that
 * slot empty). Tried without effect: -fno-sched-interblock / -fno-gcse / split-address variants of the line, s16 and
 * s32 locals for hA, a const view of p->f14, two 600 s permuter runs (21563 and 15849 candidates). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L31_00349E10 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[4];
    f32 f18;
    u8 pad1C[0x38];
    f32 f54;
} V_00349E10;
typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 y14;
    f32 z18;
    u8 pad1C[0x4C];
    V_00349E10 *w68;
} O_00349E10;
typedef struct {
    O_00349E10 *owner;
    s32 w4;
    s16 h8;
    u16 hA;
    u8 padC[2];
    u16 hE;
    f32 f10;
    f32 f14;
} P_00349E10;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    f32 v10[4];
} M_00349E10;
__asm__(".extern D_L31_001DD0F8, 4");
__asm__(".extern D_L31_001DD0FC, 4");
__asm__(".extern D_L31_001DD100, 4");
__asm__(".extern D_L31_001DD104, 4");
__asm__(".extern D_L31_001DD108, 4");
__asm__(".extern D_L31_001DD10C, 4");
__asm__(".extern D_L31_001DD110, 4");
__asm__(".extern D_L31_001DD114, 4");
extern f32 D_L31_001DD0F8;
extern f32 D_L31_001DD0FC;
extern f32 D_L31_001DD100;
extern f32 D_L31_001DD104;
extern f32 D_L31_001DD108;
extern f32 D_L31_001DD10C;
extern s32 D_L31_001DD110;
extern s32 D_L31_001DD114;
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern void func_L31_00349D18(void *, f32 *, f32 *, f32);

void func_L31_00349E10(M_00349E10 *m, P_00349E10 *p) {
    O_00349E10 *o;
    V_00349E10 *ov;
    f32 v[4] __attribute__((aligned(16)));
    f32 w1[4] __attribute__((aligned(16)));
    f32 w2[4] __attribute__((aligned(16)));
    f32 zero;
    f32 one;
    f32 ang;
    f32 rad;
    f32 t;
    f32 dx;
    f32 dz;
    f32 lo;
    f32 hi;
    s32 n;

    if (p == 0) {
        return;
    }
    o = p->owner;
    n = p->w4;
    ov = o->w68;
    if (o == 0) {
        return;
    }
    if (n == 0) {
        return;
    }
    if (p->hA & 1) {
        zero = 0.0f;
        one = 1.0f;
        ang = func_0038DB48(func_003824E0(zero, 6.2831855f));
        rad = D_L31_001DD0F8 * func_003824E0(zero, one);
        *(vu0_q *)m->v10 = *(vu0_q *)&o->x10;
        v[0] = func_0038D098(ang) * rad;
        v[2] = func_0038D0B0(ang) * rad;
        v[1] = zero;
        vec_add_ab(m->v10, m->v10, v);
        func_L31_00349D18(o, w1, w2, ov->f54);
        dx = o->x10 - w1[0];
        p->f10 = dx * D_L31_001DD104;
        dz = o->z18 - w1[2];
        p->f14 = dz * D_L31_001DD104;
        t = D_L31_001DD108 * rad;
        t = t / D_L31_001DD0F8;
        one = one - t;
        p->h8 = (s32)((f32)p->h8 * one);
        m->hA = (s32)((f32)m->hA * one);
        rad = rad / D_L31_001DD0F8;
        m->w4 = func_0038DBD8(D_L31_001DD110, D_L31_001DD114, sqrt_asm(rad));
    }
    m->v10[0] += p->f10;
    m->v10[2] += p->f14;
    m->w4 = (m->w4 & 0xFFFFFF) | ((s32)((f32)m->hA * 128.0f / (f32)p->h8) << 24);
    lo = (f32)(p->hE & 0xFF);
    hi = lo + D_L31_001DD10C * (f32)p->h8 * (f32)(p->hE >> 8) * 0.00390625f;
    m->b8 = (s32)func_003C4088(lo, hi, func_L03_0034B148(m->hA, p->h8, 0.0f)) % 256;
    m->fC = func_003C4088(D_L31_001DD100, D_L31_001DD0FC, (f32)m->hA / (f32)p->h8);
}
/* localdecomp:end func_L31_00349E10 */
