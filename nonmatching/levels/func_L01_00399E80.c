/* k11 (2026-12-11, Opus 5.5): MATCH at 44 of 44 places with the file's line: plain C, every quadword copy through
 * a copy helper as rac2's twin lightning_strands_update has qcopy at each of them. A first version also carried
 * three `.extern D_L01_001E2040/2048/2050, 16` size hints the compiler does not need (stating 16 bytes for 8-byte
 * objects); the honesty review removed them, and this file is that version with its comments reworded. Not moved
 * to src/ yet: it needs an independent review. check.py compares the D_L01_* address fields only at level 01; the
 * other 43 places are compared on opcodes and registers until the full build. */
/* k9 b5 retake4 (2026-12-10 evening): still 171 positional (draft unchanged). Measured with -dL/-dlg in context:
 *  - The insn-count window does not help: pass 1 outer loop has 357 real insns; the combined 160 movable (3 copies,
 *    savings 3, life 3) and lo_sum(D) (savings 3, life 5) would need IC > 15T (~990 at T 66) while the +-0.5
 *    (life 16, savings 1) still move (IC <= 16T): impossible for a 296-insn function.
 *  - Removing pass-1 copies (else arm through row everywhere, then arm D[g][i] direct = shape "y4") stops the pass-1
 *    hoist, but pass 2 then hoists the D high / lo_sum / 160 that pass 1's strength reduction put into the
 *    preheaders of the i loop and the three jitter loops (combined savings 6-9): madd again. That shape aligns
 *    best so far: 66 op rows (cmp of the -S output against retail; this draft 111) but 226 positional.
 *  - Retail did run pass 2 (its jitter loops are reversed to bgez count-downs; -fno-rerun-loop-opt keeps bne
 *    up-counts, 178+), so in retail pass 2 the preheader copies were not candidates at all (no desirability
 *    margin can block savings 9 x life 14 at IC 289). Outer loop as for/while/do-while/for(;;g++ at end): same.
 *  - Ours also spills the hoisted D/160 pseudos (global gives them no register: live 438-456) and reload
 *    rematerialises them, so "D rebuilt per use" alone is not the difference; the then-arm madd is (combine
 *    sees the addend set outside the block). Next: find what makes the pass-2 outer loop skip its movables
 *    (loop.c scan_loop "phony" / loop_invalid / may_not_optimize), e.g. by -dL on rac2's matched twin. */
/* k9 b5 (2026-12-10, 254 -> 171): rebuilt from rac2's matched twin lightning_strands_update
 * (rac2 src/levels/shared/L00_004096B0-g8.c:335, the xgame index's 0.70 match: same frame, calls,
 * constants). Kept from it: separate loop counters (g, i, j, k, l, n; the last jitter loop reuses i),
 * p/delta/out/diffs[10] as separate locals, the row store g[i] = out. Changed for rac3: t as the
 * ternary (rac2's if-form gives 272), a row pointer for the then-arm store and the first else loop
 * (171; D[g][i] direct 236, flat rac2 [g * 10 + j][-1] 217-285), the diffs float adds through a
 * pointer taken at entry (retail spills sp+0x30 to 0xD8 at entry). 108 + 25 spelling combinations
 * checked (row spelling D[g] / &D[g][0] / D[0] + g * 10 / byte offset: all identical code).
 * Still differs, and why (RTL dumps, gcc 2.95 loop.c/gcse.c/mips.c read):
 *  - madd: retail has mult + addu for row = D + g * 160 in both arms; ours mtlo/madd. The r5900
 *    mul_acc pattern is allowed only when r5900_madd_profitable_p finds no LOG_LINK setting the
 *    addend in the same block, so retail's D address (lo_sum) was still computed inside the arm at
 *    combine time. Ours is hoisted out of the outer loop: loop pass 1 combines the arms' source-level
 *    160 / lo_sum(D) movables (combine_movables, savings 3) and moves them, and pass 2 moves the
 *    copies pass 1 created in the inner preheaders (high D savings 7-10, 160 savings 8). Any spelling
 *    that keeps D[g] inside the inner loops only shifts the hoist to pass 2.
 *  - Retail does PRE g + 1 into both arms (spilled to 0xD4, reloaded at the latch) exactly as ours
 *    (gcse expression (plus g 1), copies at the end of bb 2 / bb 8); ours gives that pseudo $fp
 *    instead of spilling it (retail's $fp = the then-loop constant 9) and obj lands in $s6, not $s7.
 *  - A goto-built outer loop (invisible to loop.c) gives retail's mult/addu arms and the spilled g + 1
 *    but loses the entry-hoisted +-0.5 (f22/f23) and costs more (289); -fno-gcse and
 *    -fno-rerun-loop-opt are worse. Open question for the next holder: what keeps loop pass 1/2 from
 *    moving the combined 160 / D movables while pass 1 still moves the +-0.5 constants (life 16,
 *    savings 1; threshold here is 46..103 from the dumps).
 * More measurements (same shift, later):
 *  - Loop threshold here, measured with a probe loop (calls + one 2-savings/3-life movable, IC swept):
 *    moved at IC 310, not at 410, so threshold = 1 + n_non_fixed_regs is 52..68. The (life, savings)
 *    that -dL prints are after combine_movables (each matching copy adds its life and savings), and
 *    move_movables wants threshold * savings * life >= insn_count (x2 when halved). So any three
 *    combinable copies of the 160 constant or of lo_sum(D) in the outer loop (pass 1: source-level
 *    copies in the arms; pass 2: the copies pass 1 moved into the inner preheaders) are always
 *    hoisted; retail shows none hoisted (160 reloaded in each arm, D rebuilt per use), so at loop time
 *    retail had at most two short-lived copies per pass and none from pass-1 inner moves.
 *  - Then-arm placement: sched1 pins an insn below the last call only when the pseudo it sets crosses
 *    no call (2.95 sched.c). Retail's mult sets a temp used by the addu right away, so it stays after
 *    jal func_0040E620; ours is a madd (or a mult whose operands are hoisted) and floats to the arm top,
 *    g dies early, sp+0x10 takes $s4 instead of $s6, and obj moves to $s6.
 *  - Shape T2E1F1 + rac2's if-form t (then-arm row pointer, else loops indexing D[g][j] / D[g][k]
 *    directly) aligns best: 93 aligned rows by difflib against retail (this draft: 125), but 258
 *    positional in check.py because the then-arm madd shifts everything. In it the else arm already
 *    has retail's mult/lui/addiu per loop; pass 1 still moves lo_sum(D) (then copy life 1 + the
 *    D[g][0] store copy life 3, savings 2: 8 * thr >= 384), pass 2 moves the pass-1 copies.
 *  - Spelling of the row (D[g], &D[g][0], D[0] + g * 10, (u8 *) byte offset, integer sum) gives the
 *    same RTL (expand order fixed), declaration order of the locals changes nothing, flags
 *    (-fno-gcse, -fno-rerun-loop-opt, -fno-rerun-cse-after-loop, -fno-cse-*, -fno-regmove,
 *    -fno-force-mem, -fno-caller-saves, -fno-expensive-optimizations) only make it worse.
 * Tools used: scratch dump.py (-dL -dG -dl -dg), a regalloc priority table from .lreg/.greg. */
/* k9 a3 (2026-12-10, no closer, still 254): why the mult moves. combine makes target = D + i * 0xA0 one mul_acc insn whose result (target) crosses the j-loop calls, so sched1 may lift it above the four calls (2.95 pins an insn below the last call only when the pseudo it sets crosses no call). Retail's 0xA0 is loaded right after the jal 0x40E620, so its constant pseudo was still inside the block at sched1 and pinned the mult there; ours is hoisted out of the outer i loop by the second loop pass (regno for 160: move-insn, life 8, savings 8, from the 160 copies that pass 1's giv inits in the else-arm create), and only rematerialised by reload. So the fix is whatever keeps loop pass 2 from hoisting 160, not the then-arm text. Tried: t as `t = j * 0.1f; if (j == 9) t = 1.0f;` gives retail's bne $s1, $fp + mul.s delay slot (261 positional, the same 34 aligned); target set in the for init (255, 26 aligned: outer-loop strength reduction of D[i]); target at the arm top or in its own block (261); a row pointer for the else-arm loops (248 positional but 55 aligned, adds madds there). */
/* s5 (2026-11-30): 77 -> 74 aligned differences by switching vec_add / vec_sub helper variants (_ab against _ba, which decides the vf1 / vf2 roles and the lqc2 order), one call at a time, keeping each switch that lowers the aligned count. */
/* s3 (2026-11-30, no closer, 77 aligned): retail has no madd at all (three plain mult by 0xA0, the first one after the vadd, just before the j loop) and spills i + 1 to 0xD4 in the then-arm. The store written in place (D_L01_002A1BF0[i][j] = temp, strength-reduced as in retail's addiu $s0, 0x10) gives the plain mult and the spilled i + 1, but the mult is then emitted before the div at the arm top and i itself is incremented early (99 aligned, seven instructions short); target[j] = temp 76. The t argument as != , as a local with if or if/else: no change on the in-place form. -fno-gcse, -fno-rerun-loop-opt, -fno-force-mem, -fno-sched-interblock on either form: worse or the same. */
/* w5a (2026-11-30): 261 -> 254. The outer loop as a plain for (i = 0; i < 4; i++) (the next variable made no difference: 261 either way, so it is gone), and t passed as j == 9 ? 1.0f : j * 0.1f (254; an if/else 260). Tried: D_L01_002A1BF0[i][j] = temp in place of the target pointer (281). Still left: retail computes i + 1 early in the then-arm and spills it to 0xD4 while i stays in s4 for the mult/addu after the vadd; ours merges target into mtlo/madd before the calls. */
/* func_L01_00399E80 (Claude wave 14 r56, 2026-11-28). Replaces the earlier draft of this function (Codex wave 8 near miss). */
/* func_L01_00399E80: near miss, 261 positional diffs under the file's own line (the Codex wave 8 draft no
 * longer compiles on this master: its func_0038CB00(u8 *) conflicts with the file's
 * `extern s32 func_0038CB00(void *);`, and it redefined the later block's Vec4_0039E0C8 typedef).
 * Changed against that draft: the file's func_0038CB00 prototype; func_0038CF68 through the file's
 * own alias idiom (func_0038CF68_00399E80(void *, void *, f32), as the file's other blocks do);
 * D_L01_001E2040/2048/2050 as small s16[4] tables with a 16-byte .extern hint (retail rebuilds each
 * address with an assembler la, lui/addiu in the same register, inside the loop); the VU0 load
 * orders from retail (vec_sub_ba for end = point - pos and for the deltas, vec_add_ab for
 * end = point + end and the rebuild); natural up-counting loops (gcc reverses them as retail has).
 * Same block structure, frame (0x150), loop alignment and calls as retail; what differs is register
 * allocation: combine merges target = D_L01_002A1BF0[i] into mtlo/madd, which sched1 hoists above
 * the four calls of the then-arm, so i dies early, s4 is reused and next (i + 1) gets $fp; retail
 * keeps mult/addu after the vadd, spills next to 0xD4($sp) and holds 9 in $fp (s6/s7 roles and the
 * 0xD4/0xD8 spill slots follow from that). */
#include "common.h"

/* localdecomp:start func_L01_00399E80 */
#include "vu0.h"
/* Four jagged lightning strands (rac2's lightning_strands_update, rac2 src/levels/shared/L00_004096B0-g8.c):
 * when a strand's timer runs out it gets a new cubic curve from the object to a jittered point (its
 * period scaled by (n * 5 + 2) / 6, as func_L01_0039A320's timer), otherwise its points drift a
 * little; strands 1-3 then copy strand 0's middle points with jitter.
 * Copies: every quadword copy goes through a plain-C helper, as the twin has qcopy at each of them
 * (the same helper as qcopy_00383E48 in src/boot_elf/text/383E48.c). loop.c needs it: the helper's
 * destination is a variable that `&points[g][i]` is computed into in two steps (row offset, then
 * + the array's address), so record_giv cannot prove that giv replaceable and final_giv_value emits
 * its final value after the i loop. That use of the array's lo_sum outside the loop's preheader
 * keeps loop's second pass (scan_loop: used outside its block, set in the if-arm) from hoisting
 * it, and combine keeps retail's mult + addu for the row address; with direct *(vu0_q *) copies it
 * is hoisted and becomes a madd (280 diff). Same construct and effect: func_L01_00342640's head
 * store (docs/wiki/Matching-Patterns.md, "A head store through an inline copy helper gets its own
 * row product").
 * Counters: both else-arm loops count with j, one variable for two loops over the same points (the
 * twin reuses i the same way). global.c's find_reg gives a pseudo that crosses calls only
 * call-saved registers: as one variable the counter crosses the first loop's three calls and is
 * retail's $s3 in the second loop too, which has no call (the twin's calls FastVecAdd there); a
 * separate k crosses none, gets $a3, and the reloads around it move (14 diff).
 * Names: the points array is read as 4 x 10 vectors and func_L01_0039A860 below declares it as
 * bytes, so this block uses its own alias (docs/contributing/LESSONS.md, "Conflicting types"). The
 * timer tables are 8-byte small data that cc1 passes as `la` macros; Ps2EeAs expands those as
 * retail's lui/addiu because cc1 writes its `.extern X, 8` only after the function (an early
 * `.extern D_L01_001E2040, 8` gives $gp: 269 diff), so they get no hint. */
extern s16 D_L01_001E2040[4];
extern s16 D_L01_001E2048[4];
extern s16 D_L01_001E2050[4];
extern vu0_v4 D_L01_002A1BF0_00399E80[][10];
/* The step length and the jitter (rac2's g_lightning_strand_step_length, g_lightning_strand_jitter)
 * are read $gp-relative. cc1 emits unsplit l.s macros and its own `.extern X, 4` only after the
 * function, so the hints before the first use let Ps2EeAs give retail's $gp loads (without them
 * lui $at + lwc1, 128 diff); the file's D_L01_001DE0E0/E4 in func_L01_0039A320 have the same hints. */
extern f32 D_L01_001DE0E8;
__asm__(".extern D_L01_001DE0E8, 4");
extern f32 D_L01_001DE0EC;
__asm__(".extern D_L01_001DE0EC, 4");
extern s32 func_0038CB00(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00445208(void *, void *, void *, void *, void *, f32);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_00399E80(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

void func_L01_00399E80(u8 *obj) {
    /* declared in the function, as func_L01_0039A320 and func_L01_003973F8 declare it: later
     * blocks of this file declare func_0038CF68 with their own vector types */
    extern void func_0038CF68(void *, void *, f32);
    vu0_v4 p, delta, out, diffs[10];
    u8 *vars = *(u8 **)(obj + 0x68);
    s32 g, i, j, l, n;

    for (g = 0; g < 4; g++) {
        if (func_0038CB00(&D_L01_001E2040[g])) {
            D_L01_001E2048[g] = 0;
            D_L01_001E2040[g] = (D_L01_001E2050[g] * 5 + 2) / 6;
            qcopy_00399E80(&p, vars + 0x30);
            p.x += func_003824E0(-0.5f, 0.5f);
            p.y += func_003824E0(-0.5f, 0.5f);
            p.z += func_003824E0(-0.5f, 0.5f);
            vec_sub_ba(&delta, &p, obj + 0x10);
            func_0038CF68(&delta, &delta, D_L01_001DE0E8);
            vec_add_ab(&delta, &p, &delta);
            for (i = 0; i < 10; i++) {
                f32 t = i * 0.1f;
                if (i == 9)
                    t = 1.0f;
                func_L01_00445208(&out, obj + 0x10, &p, vars + 0x40, &delta, t);
                qcopy_00399E80(&D_L01_002A1BF0_00399E80[g][i], &out);
            }
        } else {
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&diffs[j], &D_L01_002A1BF0_00399E80[g][j], &D_L01_002A1BF0_00399E80[g][j - 1]);
                diffs[j].x += func_L01_00443A18(0.0f, 0.05f);
                diffs[j].y += func_L01_00443A18(0.0f, 0.05f);
                diffs[j].z += func_L01_00443A18(0.0f, 0.05f);
            }
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[g][0], obj + 0x10);
            for (j = 1; j < 10; j++)
                vec_add_ab(&D_L01_002A1BF0_00399E80[g][j], &D_L01_002A1BF0_00399E80[g][j - 1], &diffs[j]);
        }
        for (l = 2; l < 9; l++) {
            qcopy_00399E80(&p, &D_L01_002A1BF0_00399E80[0][l]);
            p.x += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            p.y += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            p.z += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[1][l], &p);
        }
        for (n = 2; n < 9; n++) {
            qcopy_00399E80(&p, &D_L01_002A1BF0_00399E80[0][n]);
            p.x += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            p.y += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            p.z += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[2][n], &p);
        }
        for (i = 2; i < 9; i++) {
            qcopy_00399E80(&p, &D_L01_002A1BF0_00399E80[0][i]);
            p.x += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            p.y += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            p.z += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[3][i], &p);
        }
    }
}
/* localdecomp:end func_L01_00399E80 */
