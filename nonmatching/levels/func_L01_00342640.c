/* w16o (2026-12-03): 43 -> 38 raw (check.py level 01, cut line; 62 -> 58 aligned +/- lines; 38 raw at levels 02/20/36 too). The ifffiiiiii prototype is no longer what the count depends on: the matched callee definition order (vu0_v4 *, s32 x6, f32 x3) gives 41, and the matched caller func_L20_003D8248 order (void *, s32 x3, f32 x3, s32 x3; its long colours give 76) gives 38 (fixes the t2 = 1 slot). Left: (1) head store: retail has its own i*0xA0 product (separate hoisted 0xA0) and copies the D[i] address (move a1,a2) for the .w store. Dumps: cse1 breaks EBBs at LOOP_END but cse2 does not (loop1 body + head = one EBB); the separate 0xA0 is hoisted in loop pass 1 only when its life is long (a second product in the head); the copy survives cse only if the .w pseudo lives past the EBB, and survives combine only if the copy and the swc1 are in different blocks or the .w pseudo has another use. No plain C found. Tried: row pointer p (before/after the sq, also reused in the k loop, also used by loop 1 or loop 2), scoped head pointer, D[i][0].w, D[i]->w, D[i][j-10].w: all 184 (one shared product). D[next-1][0].w: 139 raw / 34 aligned (+2 insns: gcse PRE hoists next-1 above loop 1, so cse2 never learns it equals i). (2) alpha mul.s registers: retail product tied to (f32)A in f1, scale in f0; every operand order / cast / split gives f0/f1 swapped (local-alloc priority of the tied A chain beats the scale load). */
/* s2 (2026-11-30): 59 -> 53 aligned differences (difflib over check.py's two columns) from declarations alone: func_L01_00409658 with parameter order ifffiiiiii. Found by a sweep over each extern's .sdata attribute, .extern size line, callee return type (a value call sets $v0/$f0, which changes the scheduler's dependent counts) and callee parameter order. */
/* w4b (2026-11-30): 140 -> 38 (same line, --flags=-fsched-interblock). The .w store of D[i][0] written as `((f32 *)D_L01_00279480[i])[3] = 0.04f;` (the same with `*(f32 *)((u8 *)D[i] + 0xC)`): the multiplies and the whole first loop now line up. Left: gcc folds D + 0xC into a constant that loop.c hoists into $s0 (retail keeps the high half in $s0 and copies the row address, move a1,a2), and the alpha mul.s operands. Tried: a row pointer p (184), struct copy of origin (184/140), (u32)i (184), ((f32 *)D[next - 1])[3] (162), (*(vu0_v4 *)D[i]).w (184), the alpha product with its operands swapped (no change). */
/* c53 cut pass (wave 14c, 2026-11-28), from r74's near. Needs the existing line of L01_003405B8.c,
 * '-O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 @ps2as' (the file's line without
 * -fno-sched-interblock: retail's k loop hoists the call's argument loads, k++ and the pointer steps above
 * the beqz that skips the call), on a cut 0x00342640-0x00342938 (both ends 8-aligned, neighbours stay).
 * Under that line (tools/check.py --flags=-fsched-interblock) this C is 140 raw / 19 aligned rows (r74's
 * near: 184 / 52). Change against r74: the .w store of D[i][0] indexes the row by next - 1. Its own
 * multiply survives cse1, so the 160 constant of the D[i] store is used twice in loop's first pass and is
 * hoisted on its own (retail's t5, apart from the inner loops' giv constant t3); with that the whole
 * prologue and register assignment match retail. Left: retail's cse2 merges the .w multiply into the
 * D[i] one and keeps a copy (move a1,a2) for the .w store; here gcse hoists next - 1 above the first
 * inner loop and cse2 sees it equal to i only there, so the .w address keeps its own multiply (a3 copy of
 * i, mult t0,a3,t5, addu a1,t0,t6: +2 instructions). A diagnostic index i + j - 10 (j == 10 after the
 * loop, known to cse2 only) merges the multiplies but drops the copy, so the original's form is still
 * unknown. Also left: the alpha mul.s operand order (f0/f1). */
#include "common.h"

/* localdecomp:start func_L01_00342640 */
#include "vu0.h"
extern vu0_v4 D_L01_00279480[][10];
extern s16 D_L01_001E1990[] __attribute__((section(".sdata")));
extern s16 D_L01_001E19A0[] __attribute__((section(".sdata")));
extern s16 D_L01_001E19B0[] __attribute__((section(".sdata")));
extern f32 D_L01_001DD290;
__asm__(".extern D_L01_001DD290, 4");
extern f32 D_L01_001E19D4;
extern u8 D_001425C0[];
extern S_00341C10 D_L01_002C5600[];
void func_L01_00342640(u8 *self) {
    extern void func_L01_00409658(void *, s32, s32, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 origin;
    vu0_v4 delta[10];
    s32 i, j, k, level, kind, next;
    u32 alpha, color;
    vu0_v4 *p;

    *(vu0_q *)&origin = *(vu0_q *)(*(u8 **)(self + 0x68) + 0x30);
    i = 0;
    do {
        next = i + 1;
        if (D_L01_001E1990[i]) {
            for (j = 1; j < 10; j++)
                vec_sub_ab(&delta[j], &D_L01_00279480[i][j], &D_L01_00279480[i][j - 1]);
            *(vu0_q *)D_L01_00279480[i] = *(vu0_q *)&origin;
            ((f32 *)D_L01_00279480[i])[3] = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_add_ab(&D_L01_00279480[i][j], &D_L01_00279480[i][j - 1], &delta[j]);
                D_L01_00279480[i][j].w = 0.04f;
            }
            if (D_L01_001E1990[i] > 0)
                D_L01_001E19A0[i] = (s32)(D_L01_001DD290 * ((f32)D_L01_001E1990[i] / (f32)D_L01_001E19B0[i]));
            else
                D_L01_001E19A0[i] = 0;
        }
        i = next;
    } while (i < 5);
    level = (D_001425C0[0x16] + D_L01_002C5600)->b;
    kind = 23;
    if ((u32)(level - 2) < 2) kind = 15;
    else if (level >= 4) kind = 48;
    for (k = 0; k < 5; k++) {
        if (D_L01_001E1990[k]) {
            alpha = (s32)(D_L01_001E19D4 * D_L01_001E19A0[k]) << 24;
            color = 0x7F7F7F;
            if (level < 4) {
                color = 0x7F4040;
                if (level != 3) {
                    color = 0x606020;
                    if (level != 2) color = level == 1 ? 0x2040DF : 0x205080;
                }
            }
            func_L01_00409658(D_L01_00279480[k], kind, 14, 10, 0.0f, 4.0f, 0.0f, alpha | 0x7F7F7F, alpha | color, 1);
        }
    }
}
/* localdecomp:end func_L01_00342640 */
