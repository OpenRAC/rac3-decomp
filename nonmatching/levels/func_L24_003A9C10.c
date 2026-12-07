/* Split points (2026-12-07, measured on dead-conditional forms that matched in PR #224 but were ruled steering; labels read from the sched2 dump): retail splits the lo/hi tail three times. (1) After srl $v1, $v0, 8 (xE >> 8), with the x8 conversion (cvt.s.w $f0) and lwc1 $f20 of D_L24_001DE474 before it. (2) After li.s $f2, 0.00390625. (3) After cvt.s.w $f1 (the hi8 conversion), before mul.s $f20, $f20, $f0 and andi 0xff. */
/* w16b (2026-12-03, nobetter): 6 at all four places (24/31/33/36). The 6 depends on reading b->f4 into a local before the test (in place: 120); written here as matched twin func_L30_003502D0 does it (k = b->x4; if (m == 0 || k == 0) return;), also 6. sched2 dump: andi (178) ready at t5 (lhu t2, srl anti t4) and issues with cvt hi; retail needs it ready at t6 (t6: mul + andi, t7: cvt lo + lh a0), so retail's andi has one more dependence than ours. A scheduling barrier (do { } while (0) loop note before the andi) was tested as the only mechanism that gives that: the loop note cuts mul's dependence on cvt life, so lhu outranks lh a1 and region A comes out in the wrong order (20-25). Also tried: do { c = b->f0; } while (0) as matched func_L31_003ABD70 (6). */
/* H (2026-12-02, nobetter): 6 stays. sched2 trace: andi (170) is ready at t=5 (lhu at t=2 cost 2, srl anti-dep cost 0) and goes out with cvt hi (194); retail's order needs it not ready until t=6, which no reordering of this dependence graph gives, so retail's insns or dependences differ, not just the order. Tried: e/h with implicit conversions as func_L30_003502D0 (6), h as two statements (11), e last in the inner sum (7), B148 prototype (s16, s16, f32) (6), the a->f10 update as one ?: store (6), a local accumulator stored at the join, read before or inside the arms (44 / 35: the store moves into block 8 and changes its schedule, but not to retail's), fE through the s32 col (13). */
/* w2 (2026-12-02): 6 diff. sched2: andi (170, prio 30) issues at t5 with cvt hi (194); retail looks like andi at t6 with mul.s (183), lh a0 at t7. Six flag lines give 6 (23 without -fopt-stack). Tried: s32 color copy 7, `% 256` / `/ 256` 87, `/ 256.0f` 6, hi in a local 6, u8 casts 8, life in a local 6. */
/* r2c (2026-11-30, nobetter): 6 stays. Tried: the product D474 * life first into k (6), k with the >> 8 term (6), a fresh block-scoped u16 copy of fE (6), lo/hi block locals and the call inside the block as matched sibling func_L32_003B43F8 writes it (6), h inline in the call (6), the inner call into x first (6), e + e + ... unbracketed (17). Root cause: sibling func_L32_003B43F8's retail has this run in our order (lh a0 hoisted, andi before mul.s), so L24's retail is the odd one: its sched2 left lh a0 and the andi in source order. */
/* w2b (2026-11-30, nobetter): 6 stays. Tried: e = (f32)(u8)b->fE (lbu: 8), (f32)(u32)(b->fE & 0xFF) (6), hw reused for fE (9). */
/* k6 agent 4b (2026-11-26): still 6 rows. Swept 144 forms (four spellings of e, three of the product, three of h, the inner call in place or in x, and three statement orders) and both other float positions in func_L03_0034B148's prototype: none below 6. Permuter (box1, 6000 iterations): no change. */
/* func_L24_003A9C10 (524 B, 4 places): PAL near miss, k6 agent 4 (2026-11-26), written from the asm in the
 * style of the matched vidcomic particle updaters (func_L32_003B43F8, func_L30_003502D0). check.py at level 24:
 * 6 positional diffs, 131 = 131 words. Lever: `on = b->f4` read into a local before the `c && on` test (reorg
 * then fills the first beqz's delay slot with that load, as retail). Left: one scheduling run before the first
 * func_L03_0034B148 call: retail issues `mul.s $f20,$f20,$f0` (D474 * life) before `andi $v0,$v0,0xff` and
 * `lh $a0,0xa($s1)` after the lo conversion; here the andi goes first and the lh right after the mul.
 * Tried: lo/hi statement orders, hw temps, the product order, the call result in a local. */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L24_003A9C10 */
extern f32 D_L24_001DE464;
extern f32 D_L24_001DE468;
extern f32 D_L24_001DE46C;
extern f32 D_L24_001DE470;
extern f32 D_L24_001DE474;
extern s32 D_L24_001DE478;
extern f32 D_L24_001DE47C;
extern f32 D_L24_001DE480;
__asm__(".extern D_L24_001DE464, 4");
__asm__(".extern D_L24_001DE468, 4");
__asm__(".extern D_L24_001DE46C, 4");
__asm__(".extern D_L24_001DE470, 4");
__asm__(".extern D_L24_001DE474, 4");
__asm__(".extern D_L24_001DE478, 4");
__asm__(".extern D_L24_001DE47C, 4");
__asm__(".extern D_L24_001DE480, 4");
typedef struct { s32 f0, f4; s8 f8; u8 pad9; s16 fA; f32 fC, f10, f14, f18, f1C; } Output_3A9C10;
typedef struct { u8 *f0; s32 f4; s16 f8; u16 fA; u16 fC; u16 fE; } Input_3A9C10;
void func_L24_003A9C10(Output_3A9C10 *a, Input_3A9C10 *b) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L03_0034B148(s32, s32, f32);
    extern f32 func_003C4088(f32, f32, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    u8 *c;
    u16 hw;
    f32 s, e, k, h, x;
    s32 col;
    s32 on;

    if (b == 0) {
        return;
    }
    c = b->f0;
    on = b->f4;
    if (c == 0 || on == 0) {
        return;
    }
    {
        s = *(f32 *)(c + 0xC) * 0.0009765625f;
        if (b->fA & 1) {
            *(vu0_q *)&a->f10 = *(vu0_q *)(c + 0x10);
            a->f10 += func_003824E0(-D_L24_001DE464 * s, D_L24_001DE464 * s);
            a->f18 += func_003824E0(0.0f, D_L24_001DE468 * s);
        }
        hw = b->fC;
        if (hw & 1) {
            a->f10 = a->f10 + (D_L24_001DE46C + D_L24_001DE470 * (f32)(hw & 0xFF) * 0.00390625f);
        } else {
            a->f10 = a->f10 - (D_L24_001DE46C + D_L24_001DE470 * (f32)(hw & 0xFF) * 0.00390625f);
        }
        e = (f32)(b->fE & 0xFF);
        h = e + (e + D_L24_001DE474 * (f32)b->f8 * (f32)(b->fE >> 8) * 0.00390625f);
        a->f8 = func_003C4088(e, h, func_L03_0034B148(a->fA, b->f8, 0.0f));
        col = D_L24_001DE478 & 0xFFFFFF;
        x = func_L03_0034B148(a->fA, b->f8, 0.0f);
        a->f4 = func_0038DBD8(D_L24_001DE478, col, x);
        if (b->fA & 1) {
            a->fC = func_003824E0(D_L24_001DE480, D_L24_001DE47C);
        }
    }
}
/* localdecomp:end func_L24_003A9C10 */
