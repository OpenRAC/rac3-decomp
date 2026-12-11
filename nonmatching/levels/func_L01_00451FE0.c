/* a4 (k9 retake4 past the limit, 2026-12-10, still 15 on the file's own line): 2 of b5's 15 rows are not the
 * c6 runs but a register_precision codegen error: the stack parameters h and k are read at 0x140/0x148($sp)
 * (retail 0x190/0x198), i.e. cc1 computes the incoming-argument offset from the 8-byte-save frame (10 regs x 8
 * bytes short) while the prologue uses the 0x190 sq frame. Those loads hit the $f22/$f23 save slots, so this
 * route compiles wrong code and cannot reach 0; the cut without -fopt-stack plus the sq_ra_funcs row (13, c6)
 * stays the route. */
/* b5 k9 retake4 (2026-12-10): 15 at all 49 places under the file's OWN line (no cut, no sq_ra row needed).
 * SN cc1's register_precision attribute (rac2 src/levels/shared/L01_00324550-narrowsave.c; rac3 11e2fecb) on
 * the prototype, s0-s7/fp/ra at 128 bits (first list entry is ignored by cc1, so s0 is repeated last), gives
 * retail's sq saves, the 0x190 frame and the $ra slot at 0x120. What is left is exactly the two c6 runs:
 * (1) retail `daddu $20,$0,$0 ... daddu $19,$20,$0` (count = 0, i copied from it): the -da dumps show cse1
 *     folds `i = count` to `(const_int 0)` (REG_EQUAL 0) in every spelling, so sched2 has two free constant
 *     moves and puts sq $20 after sq $17/$18; seven init spellings (for (i = count = 0;..), for (i = count;..),
 *     declaration orders, count = 0 / i = count as statements before or after type = e): all 15.
 * (2) li.s 0.02f into $f24 after `sw $5,0x78` (retail before): sched1 issues the stack-parameter loads of h, k
 *     (luid 15/16, p=2) at t=1/t=2 and the hoisted constant (luid 20, p=2) at t=3 (tools/sched_explain.py).
 * Only this function and func_L01_004C48D0 have sq callee saves among the queue's INCLUDE_ASM functions. */
/* c6 (2026-12-06), still 13 (sq_ra row + -fno-opt-stack). Retail's `move $s4,$zero ... move $s3,$s4` (count zeroed,
 * i copied from it) is the only zero-then-copy between two $s registers in straight-line code across all level
 * functions (whole-catalogue scan of the retail images). In SN cc1 every C path folds it: cse prefers const_int 0
 * (COST 0) over a pseudo (COST 1); gcse cprop propagates count = 0 across blocks; reload_cse_simplify_set/_operands
 * never replace a cheap CONST_INT by a register. Tried in a test bench: for (i = count ...), i = count = 0, do-while,
 * while, a scoped copy, a dead loop / empty if / switch / goto between the two inits: all two constant moves.
 * The second run (0.02f in $f24 before `sw $a1,0x78`) is sched1: the stack-argument loads of h and k take the
 * memory unit at t=1 and t=2 (same priority 2, lower luid than the hoisted constant), so `a = $a1` issues first. */
/* w3c (2026-11-30), 13 (with the sq_ra row and -fno-opt-stack; 29 without the row): count = 0 and i from it in three spellings (for (i = count = 0; ...), count = 0; for (i = count; ...), i = count = 0;): all 13, cse folds each to two constant moves; retail's move s3,s4 (i copied from count after count is set) is not reached. */
/* func_L01_00451FE0 (Claude wave 14 r69, 2026-11-28). Replaces the earlier draft of this function (NTSC-U draft of `func_L01_0044ED60` (Codex wave 3)). */
/* func_L01_00451FE0 (816 B, 49 places): PAL C written from the retail assembly, wave 14 worker r69
 * (2026-11-28). Replaces the NTSC-U draft of func_L01_0044ED60, which names the NTSC-U function and gives
 * no count on PAL. The body matches retail apart from the frame: retail saves $s0-$s7/$fp/$ra with sq in
 * 16-byte slots (frame 0x190), which this file's -fopt-stack line cannot give (54 diff under the file's
 * line, all in the prologue/epilogue and the two stack-argument offsets). Under the existing line
 * "-mvu0-use-vf0-vf2 -O2 -G8 -mno-check-zero-division @ps2as" (tools/check.py --flags=-fno-opt-stack,
 * level 01) the frame is 0x190 and what is left is the $ra/sq slot order (an sq_ra_funcs row) and
 * two prologue scheduling runs: retail sets count first and copies it into i (move $s3, $s4), and
 * loads the 0.02f constant into $f24 before the spill store of the mask (sw $a1, 0x78($sp)); here
 * i = 0 is a constant move and the mask store goes first (the entry loads of the two stack
 * parameters h and k take the memory unit ahead of the constant in sched1).
 * Levers used: u8 local for the particle flags (andi in the prologue, as retail), the spawn callee
 * declared with its two floats before the u8 argument (same EABI registers; puts mov.s $f12 before
 * move $t3 as retail), vec_add_ab for the VU0 add. The function's own prototype is the one
 * func_L01_00452310's block declares. Cut for its own file: 0x00451FE0-0x00452310 (both 8-aligned). */
#include "common.h"

/* localdecomp:start func_L01_00451FE0 */
extern void func_L01_00439880(void *, s32 *, s32 *);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038D000(void *, void *, void *);
extern s32 D_L01_001D673C;
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, f32, f32, u8, s32, s32, s32);
typedef void (*Fn_00451FE0)(s32, s32 *, s32, s32, s32, f32, f32);
extern Fn_00451FE0 *func_L01_0043B548(s32, s32);
extern void func_L01_003D4C08(s32, s32 *, s32, s32, s32, f32);

void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k) __attribute__((register_precision(s0, 128), register_precision(s1, 128), register_precision(s2, 128), register_precision(s3, 128), register_precision(s4, 128), register_precision(s5, 128), register_precision(s6, 128), register_precision(s7, 128), register_precision(fp, 128), register_precision(ra, 128), register_precision(s0, 128)));

void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k) {
    s32 ids[15];
    vu0_v4 vec;
    s32 n0, n1;
    s32 count = 0;
    s32 i;
    f32 ang, scale, r;
    Fn_00451FE0 *cb;
    u8 type = e;

    for (i = 0; i < 15; i++) {
        if (((a >> i) ^ 1) & 1) {
            continue;
        }
        func_L01_00439880(m, &n0, &n1);
        ang = func_00382538();
        scale = func_003824E0(x1, x2) * 0.020000001f;
        vec.x = func_0038D098(ang) * scale;
        vec.y = func_0038D0B0(ang) * scale;
        vec.z = 0.0f;
        vec.z = func_003824E0(x3, x4) * 0.020000001f;
        if (D_L01_001D673C) {
            func_0038D000(&vec, &vec, (u8 *)m + 0xC0);
        }
        vec_add_ab(&vec, &vec, b);
        if (x6 == -1.0f) {
            x6 = func_003824E0(90.0f, 270.0f);
        }
        if (x5 == -1.0f) {
            r = func_003824E0(10.0f, 20.0f);
        } else {
            r = func_003824E0(x5 * 0.7f, x5 * 1.3f);
        }
        x5 = r;
        f = f > 180 ? func_00382498(180, f) : f;
        ids[i] = (s32)func_L01_003F79D8(m, 2, *(s16 *)((u8 *)m + 0xAA), i, (u8 *)m + 0x10, (u8 *)m + 0xF0,
                                        &vec, x6, r, type, f, g, 0x80);
        if (ids[i]) {
            count++;
        }
    }
    if (c) {
        cb = func_L01_0043B548(0x1CD7, 4);
        if (cb) {
            (*cb)(count, ids, d, 7, 5, x0, -100000.0f);
        }
    }
    if (h) {
        func_L01_003D4C08(count, ids, h, k, 30, one);
    }
}
/* localdecomp:end func_L01_00451FE0 */
