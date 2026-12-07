/* p12 (2026-12-07): MATCH under an @ps2as line. With the byte store written as a wrap,
 * `m->b8 = (s32)lerp(...) % 256;` (as matched func_L30_00343E10 / func_L30_00347C20), this C gives 162 of 162 with
 * `--flags=@ps2as`, i.e. with @ps2as added to L30_00346FB8.c's line (which makes it the line of the next file,
 * L30_003477C8.c). The 11 words that were left (hA / h8 load order, li a0 late) came from combine's USE insns: the
 * remainder's quotient part is folded away at the byte store and combine leaves `(use (reg))` insns at the head of
 * the block, which take scheduler slots and emit no code. No dead conditional and no delayed zero. Under the
 * file's present line (no @ps2as): 134, the constants' encoding. Left to do: the line change (or a cut), with the
 * `.extern D_L30_001DCFF0, 4` / `.extern D_L30_001DCF40, 4` hints the file's other functions then need. */
/* Split points (2026-12-07, measured on dead-conditional forms that matched in PR #224 but were ruled steering; labels read from the sched2 dump): two splits in the func_L03_0034B440 argument set-up. (1) After move $a2, $zero, lh $v1, 8($s2) (h8) and cvt.s.w $f12 (hA), before li.s $f14, 1.0. (2) After that li.s, before cvt.s.w $f13 (h8) and li $a0, 1. The match also needed `.extern D_L30_001DCFF0, 4` and `.extern D_L30_001DCF40, 4` hints with @ps2as on L30_00346FB8.c's line, and a delayed zero `z = p->hE >> 16` for $a2 (ruled steering). */
/* w2 (2026-12-02): 11 diff under the vu0 + @ps2as line (needs a cut). Retail loads m->hA before p->h8 and sets a0=1 late. All 11: -fno-sched-interblock, -fno-sched-spec, -fsched-spec-load, -fno-gcse, -fno-strength-reduce, -mno-split-addresses, -fno-rerun-loop-opt, -fno-defer-pop, -fno-strict-aliasing. Worse: -fstrict-aliasing 41, -fno-schedule-insns 148, -fno-expensive-optimizations 138, -fno-delayed-branch 167. */
/* r2f (2026-11-30): no wording found. With -fno-schedule-insns2 (diagnosis only) the region is our sched1 order and differs from retail only in li a0,1 (retail has it after the last cvt), so the retail order is sched1's order with a0 late, and sched2 left hA before h8. Any do { } while (0) in this function puts .p2align 3 on the next label (the epilogue), which costs one nop and about 11 words. Loop-note barriers only mirror retail: do/while statement expressions in any argument or argument subset (36 forms), locals with do { } while (0) between them (54 orders) and an inline wrapper with do/while give a0 early and a2 late (22 or more). A barrier or a label after the call gives the right lh order, but a0 and a1 still issue early (16 or more). do/while around each run of top-level or init statements (66 forms) was worse. Also tried a statement-expression result, the flag test as an inline function or macro, and int arguments: 11. The callee (src/levels/shared/L03_0034B440.c) takes 5 parameters; a K&R or varargs prototype promotes the floats to double (79/13). */
/* r2d (2026-11-30): sched2 dump: a0 = 1, a1 = 0, a2 = 0 all p=46 with no dependence, ready at t=1; retail issues a2 at t=1 but a0/a1 only after the last cvt, as if they depended on it (the same signature as func_L30_00347C20 and func_L33_0034F250, the first call after the flag-guarded init block). Tried an inline wrapper taking s32 or f32 t/period (11) and all 20 EABI-equivalent int/float orders of the callee's prototype through an alias: 11 each. */
/* w2a (2026-11-30), tried without gain: the join reached by `if (!(p->hA & 1)) goto join;`, the last f1C store through a temp, a null pointer local as the second argument, m->hA through a pointer local: the same 11. */
/* PAL near miss (k6 a6, 2026-11-26): func_L30_00347060 (648 B, levels 30-36), a particle update
 * callback (sibling of func_L30_0034E548 / func_L30_00350050), written from retail. 11 diff with
 * --flags "-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as": the file's line
 * (L30_00346FB8.c) has no @ps2as, and without it 6.2831855f becomes a .lit4 load (137 diff).
 * Typed structs for the moby, the particle and the owner took 55 -> 20, f4 read before the flag
 * test 20 -> 11. What differs: the func_L03_0034B440 call loads p->h8 before m->hA (retail hA
 * first) and the argument conversions follow in that order; arg temps, casts and statement
 * orders do not change it. */
#include "common.h"
/* localdecomp:start func_L30_00347060 */
#include "vu0.h"
__asm__(".extern D_L30_001DCF80, 4");
__asm__(".extern D_L30_001DCF84, 4");
__asm__(".extern D_L30_001DCF90, 4");
__asm__(".extern D_L30_001DCF94, 4");
__asm__(".extern D_L30_001DCF98, 4");
__asm__(".extern D_L30_001DCF9C, 4");
__asm__(".extern D_L30_001DCFA0, 4");
__asm__(".extern D_L30_001DCFAC, 4");
__asm__(".extern D_L30_001DCFB0, 4");
__asm__(".extern D_L30_001DCFF4, 4");
__asm__(".extern D_L30_001DCFF8, 4");
extern s32 D_L30_001DCF80;
extern s32 D_L30_001DCF84;
extern f32 D_L30_001DCF90;
extern f32 D_L30_001DCF94;
extern f32 D_L30_001DCF98;
extern f32 D_L30_001DCF9C;
extern f32 D_L30_001DCFA0;
extern f32 D_L30_001DCFAC;
extern f32 D_L30_001DCFB0;
extern f32 D_L30_001DCFF4;
extern f32 D_L30_001DCFF8;
typedef struct {
    u8 p0[4];
    s32 color;
    u8 b8;
    u8 p9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
} M_00347060;
typedef struct {
    u8 p0[0xA0];
    f32 fA0;
} S_00347060;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[0x68 - 0x20];
    S_00347060 *f68;
} O_00347060;
typedef struct {
    O_00347060 *owner;
    s32 f4;
    s16 h8;
    u16 hA;
    u16 pC;
    u16 hE;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} P_00347060;
extern void func_L30_0034C958(void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L02_003BA9F8(void *, void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
void func_L30_00347060(M_00347060 *m, P_00347060 *p) {
    O_00347060 *t;
    S_00347060 *s;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    f32 ang;
    f32 r;
    f32 k;

    if (p == 0) return;
    {
    s32 f4;
    t = p->owner;
    s = t->f68;
    f4 = p->f4;
    if (p->hA & 1) {
        if (t == 0 || s == 0 || f4 == 0) return;
        *(vu0_q *)&m->pos = *(vu0_q *)&t->pos;
        func_L30_0034C958(&m->pos, D_L30_001DCF90);
        ang = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        r = func_003824E0(D_L30_001DCFB0, D_L30_001DCFAC);
        a.x = func_0038D098(s->fA0);
        a.z = func_0038D0B0(s->fA0);
        a.y = 0.0f;
        b.x = func_0038D098(ang) * r;
        b.z = func_0038D0B0(ang) * r;
        b.y = 0.0f;
        func_L02_003BA9F8(&b, &a, &c, &d);
        func_0038CE20(&c, &c, 1.0f - D_L30_001DCFF4);
        func_0038CE20(&d, &d, D_L30_001DCFF4 + 1.0f);
        vec_add_ab(&b, &c, &d);
        p->f10 = b.x;
        p->f14 = b.z;
        p->f18 = func_003824E0(D_L30_001DCFA0, D_L30_001DCF9C);
        p->f1C = func_003824E0(D_L30_001DCF98, D_L30_001DCF94);
    }
    }
    k = func_L03_0034B440(1, 0, 0, (f32)m->hA, (f32)p->h8, 1.0f);
    m->pos.x += p->f10;
    m->pos.z += p->f14;
    m->color = func_0038DBD8(D_L30_001DCF84, D_L30_001DCF80, k);
    m->fC = func_003C4088(p->f18, p->f1C, k);
    m->b8 = (s32)func_003C4088((f32)(p->hE & 0xFF), (f32)(p->hE & 0xFF) + D_L30_001DCFF8 * (f32)p->h8 * (f32)(p->hE >> 8) * 0.00390625f, k) % 256;
}
/* localdecomp:end func_L30_00347060 */
