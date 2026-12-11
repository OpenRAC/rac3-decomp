/* k9 a5 retake3 (2026-12-10): still 42 (same draft); pass research only, no new match. Findings for the next holder:
 * - madd profitability: the SN compiler's *mul_acc_si_r5900 condition r5900_madd_profitable_p (mips.c) rejects the
 *   madd when the PLUS's addend register is set by an insn in LOG_LINKS (same basic block). That is why the else
 *   branch never gets one (its D_L01_00278E20 address is built in-block) and why the build branch's p[0] can: its D
 *   is the pseudo loop.c hoisted out of the outer loop (insns 162/163, later spilled and rematerialised by reload, so
 *   the final lui/addiu still sits in the block). The giv init's addend (D-16, in-block from loop.c) can never madd.
 *   So retail's build branch needs exactly: p[0]'s i*80 product with ONE use at combine time.
 * - Combine can also re-derive retail's pair from a SHARED product: a 3-insn chain i1 = mult (kept for the giv,
 *   added_sets_1), i2 = (plus r179 D), i3 = a copy Y = i2 with the store through Y gives PARALLEL[madd, mult], which
 *   try_combine splits into mult + madd (the "PARALLEL of two independent SETs" split needs i1). A 2-insn chain with
 *   added_sets_2 cannot split. So a surviving copy of p[0]'s address (Y living past cse2's block, e.g. a user variable
 *   referenced later) would also do it; plain `pt = &D[i].p[0]` / `*(pt = ...) = q` / inline-function params expand
 *   straight into the target or are propagated by cse (59-73, no madd).
 * - cse2's path for the build branch is "656 to 197" (outer loop top through the build branch to the inner loop
 *   label; -dt prints ";; Processing block" lines). Only a CODE_LABEL (cse_end_of_basic_block), a SETJMP note, a
 *   volatile asm flush or a set of i/80 (invalidate) between p[0] and the giv init would stop the sharing, and the
 *   jump pass right before cse2 deletes unused labels, so the label would need a live jump. j = 1 inside the
 *   do-while(0) keeps the duplicated exit test `if (j >= 5)` alive through cse1 (LOOP_END ends cse1's block) and gcse
 *   ("0 const props": cprop drops a comparison it cannot fold), and cse2 folds it, but its target is the loop exit,
 *   so the giv init stays on the same path (50).
 * - Per-file flags probed on the cut line: -fno-rerun-loop-opt 165, -fno-rerun-cse-after-loop 182 (build branch right,
 *   rest far off: without cse2 the else keeps duplicate D/high loads and spills), -fno-cse-follow-jumps 125,
 *   -fno-schedule-insns 122, -fno-expensive-optimizations 56, -fno-sched-interblock 42 (no change); dropping
 *   -fopt-stack 68; dropping -mvu0-use-vf0-vf2 does not compile.
 * - Loop top (5 rows): our D_L01_001E18D0 address is a loop.c movable (insn 31, "moved": threshold*savings*lifetime
 *   >= insn_count 301), spilled, and reload rematerialises it as high + lo_sum, which sched2 issues lui-first
 *   (longer chain). Retail's order (sll first, lui/addiu adjacent) fits a single combined `la` insn in the loop,
 *   i.e. the address not hoisted in retail; that depends on the outer loop's real-insn count and movable order.
 * - The 29C0 high gets s4 here because i dies (sched1 order) before that pseudo is born; in retail the madd after the
 *   `lui s5` keeps i live there, so it is a consequence of the sharing, as are the build branch's pre-call rows.
 * - Also tried this shift (all >= 42): j = 1 / while form inside the group (50), separate do-while groups (45-49),
 *   p[0] in its own block (42), `j <= 4` (42), p[0] through a block/function-scope pointer or an inline helper
 *   (59-176), pointer-based else loop 2 (96-111).
 */
/* k9 a5 retake2 (2026-12-10): 42 at all 34 places under the cut line (was 60). Same cut as b5 below (own file
 * src/levels/shared/L01_003402E8.c after L01_00340248.c, "-O2 -G8 -fopt-stack -mno-check-zero-division
 * -mvu0-use-vf0-vf2 @ps2as"). Change: the build branch's call, p[0] store and `sign = 1.0f` grouped in a
 * do { } while (0) (rac2 src/pal/game/0034F068-menu-g8.c precedent, as func_L01_0030F6C0): its loop-depth ref
 * weights give retail's i / i*2 / 80 / i+1 = s4 / s5 / s7 / fp. Other ranges of the same group: 42-72 (sweep of
 * every contiguous range of the six build statements, wrapping p[0]+sign alone 49, the call alone 59).
 * Still differs (42): retail's separate mult + mtlo/madd for p[0] (and the sched/regs around it).
 * Pass research (RTL dumps -dL -dt -dc -dG on this snippet):
 * - The sharing is cse2 (rerun_cse_after_loop): loop pass 1 strength-reduces the build loop's p[j-1] giv and emits
 *   its init (insn 974: i * r180, r180 = the 80 every mult shares after loop pass 2 merges all the 80 constants
 *   into insn 161's movable) right after p[0]'s own i * r180 (insn 163) in the same cse block, so cse2 turns 974
 *   into a copy of r179; r179 then has two uses and combine cannot form *mul_acc_si_r5900 (madd). With
 *   -fno-rerun-cse-after-loop the build branch gets retail's mult + madd and s4/s7, but the else branch (where
 *   retail DOES share p[0]'s product with loop 2's giv) then gets a madd too (181). So in retail something between
 *   p[0]'s store and the build loop's preheader ends cse2's block or flushes its table, and only in the build branch.
 * - Ruled out as that boundary: LOOP_END notes (cse2 runs after_loop and ignores them; every do-while(0) placement
 *   still shares), statement order (p[0] before/after sign, before the call 66), for/while/do-while/j-from-0
 *   loop forms (60/60/60/162), sign in the for init, *p / cast / vec_copy stores (60/60/74), rac2's alias table
 *   for the p[j-1] reads (rac2 L00_003B4EF8-g8.c D_L00_0023D9E0_1: two givs, 151-191), the 1000-insn cse flush
 *   (213 insns in the whole function), commutative operand order (cse matches a*b with b*a), cse flags
 *   (-fno-cse-follow-jumps/-skip-blocks 125-166).
 * - What does flush cse's table: a volatile asm with no outputs or clobbers (bare ASM_OPERANDS; rac2's
 *   qcopy/qzero_nc notes). rac2's matched twin stores p[0] with qcopy (volatile lq $2/sq $2 asm, "memory"
 *   clobber); retail rac3 has lq $3 ... sq $3 six insns apart, i.e. a scheduled C TImode copy, and rac3 has no
 *   approved lq/sq helper, so that route is not open here.
 */
/* k9 b5 (2026-12-10): 60 at level 01 under the cut line (was 64). Cut made and checked in a worktree: new file
 * src/levels/shared/L01_003402E8.c holding only this function, text_parts line
 * "-O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 @ps2as" after L01_00340248.c (8-aligned at all 34
 * places); -fno-gcse on that file is far worse (187). Change: the else loop's difference as
 * vec_sub_ab(&d[j], &p[j], &p[j - 1]) gives retail's lqc2 vf1 (p[j-1]) / vf2 (p[j]) / vsub vf2 (-4).
 * Still differs, with what decides it:
 * - p[0]'s mult+mtlo/madd: cse2 (after loop) replaces the loop's giv-init mult (i * r80) with p[0]'s product, so
 *   combine cannot form the madd; this also takes two uses off i and 80, so global alloc ranks i*2 and i+1 first
 *   (s4/s7 here) and i / 80 get s5/fp (retail s4/s7 for i / 80, s5/fp for i*2 / i+1).
 * - D_L01_001E18D0's lui is hoisted (gcse PRE of the high part); retail rematerialises lui/addiu at the loop top
 *   after i*2. D_L01_001E18D8 in the then branch: its base is hoisted out of the outer loop by loop.c
 *   (high matches the else branch's, savings 3), retail builds it in the block; that shifts sched1 so
 *   `sign = 1.0f` (li.s f20) issues after the func_00382580 call where retail has it before (either C order
 *   gives the same here). A pointer to the timer (`&D[i]` or a function-scope pointer) is worse (150-174) or
 *   folds back by cprop (same 60). */
/* w3c (2026-11-30), 64 (cut line): aimed at retail's separate mult + mtlo/madd for the p[0] address: p[0] stored as *(vu0_v4 *)&D[i] (64), moved before the call (70) or after sign = 1 (64), through a block pointer e = &D[i] for p[0] only (85) or in its own block (76), the whole build loop through e (171); none gives a madd, cse2 shares the product with the giv each time. */
/* func_L01_003402E8 (Claude wave 14 r63, 2026-11-28). Replaces the earlier draft of this function (Round 26 W8 draft). */
/* func_L01_003402E8 (lightning bolts, 716 B, 34 places), wave 14 r63 near miss.
 * Needs another flag line: retail loads li.s 0.17453292 / 0.7853982 / 0.1 as lui/ori/mtc1 (Ps2EeAs, @ps2as) and
 * reaches D_L01_001E29C0 through a hoisted `lui $s5` (split addresses). Its file's line
 * (-mno-split-addresses, no @ps2as) cannot assemble this C (GNU as: "illegal operands sq/lqc2" on symbol
 * operands) and cannot give those words. Under L01_003405B8.c's line
 * "-O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 @ps2as" (tools/check.py --mode S --as ps2as,
 * level 01) this is 64 diff; the round-26 draft is 169 there.
 * Changed against the draft: one S_003402E8 {vu0_v4 p[5]} at D_L01_00278E20 with 1-based loops over p[j-1]/p[j]
 * (gives retail's giv bases and countdown counters), d[j] for j = 1..4, a block-scoped counter per branch
 * (retail: s1 in the build loop, s3 in both else loops), and the else branch's D_L01_001E18D8 through a local
 * pointer set at its start (retail's $s6; a global reference is hoisted out of the outer loop).
 * Still differs: the build branch stores p[0] through `mtlo; madd` with its own mult (here cse shares one
 * i*80 product with the loop base), so i / i*2 / 80 / i+1 get s5/s4/fp/s7 instead of s4/s5/s7/fp; the
 * else loop's vsub uses vf1/vf2 swapped; a few scheduling words follow from these. */
#include "common.h"

/* localdecomp:start func_L01_003402E8 */
typedef struct {
    vu0_v4 p[5];
} S_003402E8;

extern s16 D_L01_001E18D8[];
extern S_003402E8 D_L01_00278E20[];
extern vu0_v4 D_L01_001E29C0;
extern f32 D_L01_001DD154;
__asm__(".extern D_L01_001DD154, 4");

void func_L01_003402E8(u8 *self) {
    extern f32 func_003824E0(f32, f32);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    vu0_v4 q;
    vu0_v4 dir;
    vu0_v4 t;
    vu0_v4 d[5];
    f32 sign;
    s32 i;
    vu0_v4 *dp = d;

    q = *(vu0_v4 *)(self + 0x10);
    for (i = 0; i < 4; i++) {
        if (D_L01_001E18D0[i] != 0) {
            D_L01_001E18D0[i] = D_L01_001E18D0[i] - 1;
            if (D_L01_001E18D0[i] < 0) {
                D_L01_001E18D0[i] = 0;
            }
            if (D_L01_001E18D0[i] == 0) {
                s32 j;

                D_L01_001E18D0[i] = 4;
                D_L01_001E18D8[i] = 0x40;
                do {
                func_00382580(&dir, D_L01_001DD154, D_L01_001DD154);
                D_L01_00278E20[i].p[0] = q;
                sign = 1.0f;
                } while (0);
                for (j = 1; j < 5; j++) {
                    vec_sub_ab(&t, &D_L01_00278E20[i].p[j - 1], &D_L01_001E29C0);
                    func_0038D890(&dir, &dir, &t, func_003824E0(0.17453292f, 0.7853982f) * sign);
                    sign = -sign;
                    vec_add_ab(&D_L01_00278E20[i].p[j], &D_L01_00278E20[i].p[j - 1], &dir);
                }
            } else {
                s16 *alpha = D_L01_001E18D8;
                s32 j;

                for (j = 1; j < 5; j++) {
                    vec_sub_ab(&d[j], &D_L01_00278E20[i].p[j], &D_L01_00278E20[i].p[j - 1]);
                    dp[j].x += func_L01_00443A18(0.0f, 0.1f);
                    dp[j].y += func_L01_00443A18(0.0f, 0.1f);
                    dp[j].z += func_L01_00443A18(0.0f, 0.1f);
                }
                D_L01_00278E20[i].p[0] = q;
                for (j = 1; j < 5; j++) {
                    vec_add_ab(&D_L01_00278E20[i].p[j], &D_L01_00278E20[i].p[j - 1], &d[j]);
                }
                if (D_L01_001E18D0[i] > 0) {
                    alpha[i] = 0x20;
                } else {
                    alpha[i] = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_003402E8 */
