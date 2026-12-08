/* p13 (2026-12-07): MATCH (237/237) under the line '-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division
 * @ps2as' with the fade stored as a wrap, `*(u8 *)(a0 + 8) = (s32)func_003C4088(...) % 256;` (the family's lever:
 * the folded % 256 leaves a combine (use) insn that takes the sched slot, so mov.s $f12 lands one cycle later,
 * as retail). The draft now carries localdecomp markers (without them tools/match.py --src splices only the
 * function, vu0.h is lost and vec_add_ab becomes `jal 0`).
 * The file: func_L32_003B6618 matches under the two-flag line as it is; func_L32_003B6A58 needs one hint there,
 * `__asm__(".extern D_L32_001DEE70, 4");` (its $gp load under Ps2EeAs), then it matches too. So the whole file
 * can take the line, no cut. Not done here: the flag line is the user's decision. */
/* w5c/r_vid (2026-12-02): 2; an 8-aligned cut 0x3B66A0-0x3B6A58 is possible. In retail mov.s issues one cycle later than SN cc1's unit model allows (same in L30_003518F0, L33_0034EE00, L33_003523C0); do{}while(0) around the inner call gives retail's call words but moves add.s before lq (2); no matched precedent of this join block exists in any level */
/* w2 (2026-12-02): 2 diff under `-mvu0-use-vf0-vf2 ... @ps2as` (needs a cut). sched2: retail's order (mov.s $f12,$f20 in the delay slot) needs the mov.s not ready at t=4, but by retail's own order it would be; the cause is an extra dependence on the $f12 copy in retail's RTL, not ranking. */
/* r2a (2026-11-30, nobetter): the func_L30_003518F0 forms (the first short read before the copy-back sq, the copy-back inside the first argument, a TImode copy-back) give 2 there (not rerun here; the same 2 words as here). */
/* w2a (2026-11-30), tried without gain: 0.0f literals instead of fz, the first func_L03_0034B148 result as a temp, both shorts in locals after the copy-back, fz/fs/copy-back reordered: the same 2; *(s16 *)(a1 + 8) read into a local before the copy-back sq: 3 (lh $a1 moves above the sq, the sq takes the slot). */
/* Fix pass (2026-11-28, Claude Opus): the sched2 dump (cc1 -dS -fsched-verbose-5) of the join block: the 0.0f
 * mtc1 (insn 427, [memory flop]) issues at t=2 with cost 2, so the mov.s $f12,$f20 (433, alu) is ready at t=4 and
 * issues beside lh $a0 (429); lh $a1 (431) depends on the o->pos sq (410, t=3, cost 2) and issues at t=5, so reorg
 * puts it in the delay slot. With GCC's unit model (one memory unit, two issues per cycle) retail's order needs the
 * mov.s not to be ready at t=4, i.e. an RTL difference before sched2 (another dependence of the $f12 copy), not a
 * ranking tie. Diagnostic flags (-fno-schedule-insns2, -fno-regmove, -fno-force-mem, -fargument-noalias,
 * -fstrict-aliasing, -fno-sched-interblock, -fno-sched-spec ...) do not give it either. */
/* Wave 14c c52 (2026-11-28): this j-form draft (vu0.h vec_add_ab) is 2 diff under the existing line
 * '-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as' (L32_003B7190.c), tools/check.py
 * --flags '-mvu0-use-vf0-vf2 @ps2as' (wc52/func_L32_003B66A0/base-32.log); cut 0x003B66A0-0x003B6A58 or the whole
 * file L32_003B6618.c (func_L32_003B6618 matches under the line per wr67). Left: first func_L03_0034B148 call of
 * the tail, retail lh a1 then mov.s $f12,$f20 in the delay slot, here mov.s at the cycle after the sq copy-back
 * (sched2 ready at t=4 beside lh a0; retail leaves it to t=5). Same 2 words in func_L33_0034EE00 and in
 * func_L31_00349E10's join (li.s slot). A 600 s permuter run under the line (stopped early) found nothing below the base. */
/* func_L32_003B66A0: 2 diff (was 216) with `-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as` on its file (not committed; the vec_add_ab helper needs the flag) and `check.py --as ps2as --flags=-mvu0-use-vf0-vf2`. Round 11 fixes: (1) the record's second pointer loaded into a local before the null test (retail fills the beqz delay slot with it, no beql); (2) 0.74f (0x3f3d70a4), not 0.73f; (3) the base of D_L32_001E9980 through a pointer local (one lui/addiu, offsets 0x18 and 0x24); (4) the tail's zero and sum as their own locals (fz, fs) instead of reusing f20 and f21, which fixes the float saved-register numbering (priority = refs / live length, a merged variable lives too long); (5) vA[1] stored after vA[2]; (6) the z block as one ternary `vC[2] = (c) ? z - d : z + d` (the if/else gives `sub.s $f0`, retail has `$f2`). Left: in the first func_L03_0034B148 call of the tail, retail has lh a0, lh a1, jal, mov.s $f12,$f20 (delay slot); here lh a0, mov.s, jal, lh a1 (two words swapped). Tried: the prototype with the float first, the zero/sum/vC-copy statement order (5 orders), s32 locals for the two shorts (worse). */
/* func_L32_003B66A0: 216 diff with --as ps2as (217 with the file's flags; the file needs @ps2as for lui/ori/mtc1 float constants, NEEDS-FLAGS --as ps2as). Structure and call order match; float locals f20-f24 get different registers (retail: f20 angle, f21 zero, f22 rnd, f23 DAB8 result, f24 one) and the early null tests compile to beql instead of beqz. Tried declaration order of locals (no effect). */
#include "common.h"

/* localdecomp:start func_L32_003B66A0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 D_L32_001DEF44; __asm__(".extern D_L32_001DEF44, 4");
extern f32 D_L32_001DEF4C; __asm__(".extern D_L32_001DEF4C, 4");
extern f32 D_L32_001DEF48; __asm__(".extern D_L32_001DEF48, 4");
extern f32 D_L32_001DEF1C; __asm__(".extern D_L32_001DEF1C, 4");
extern f32 D_L32_001DEF64; __asm__(".extern D_L32_001DEF64, 4");
extern f32 D_L32_001DEF60; __asm__(".extern D_L32_001DEF60, 4");
extern f32 D_L32_001DEF58; __asm__(".extern D_L32_001DEF58, 4");
extern f32 D_L32_001DEF68; __asm__(".extern D_L32_001DEF68, 4");
extern s32 D_L32_001DEF30; __asm__(".extern D_L32_001DEF30, 4");
extern s32 D_L32_001DEF2C; __asm__(".extern D_L32_001DEF2C, 4");
extern s32 D_L32_001DEF28; __asm__(".extern D_L32_001DEF28, 4");
extern s32 D_L32_001DEF24; __asm__(".extern D_L32_001DEF24, 4");
extern f32 D_L32_001DEF20; __asm__(".extern D_L32_001DEF20, 4");
extern f32 D_L32_001DEF50; __asm__(".extern D_L32_001DEF50, 4");
extern f32 D_L32_001DEF18; __asm__(".extern D_L32_001DEF18, 4");
extern u8 D_L32_001E9980[];
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

void func_L32_003B66A0(u8 *a0, u8 *a1) {
    u8 *p;
    u8 *q;
    f32 f20, f21, f22, f23, f24, f25, f26, f27;
    f32 fs, fz;
    u16 v;
    f32 vC[4];
    f32 vA[4];
    f32 vB[4];
    if (a1 != 0) {
        p = *(u8 **)a1;
        q = *(u8 **)(a1 + 4);
        if (p != 0) if (q != 0) {
            v = *(u16 *)(a1 + 0xE);
            f25 = (f32)(v & 0xFF);
            f26 = D_L32_001DEF44 * (f32)*(s16 *)(a1 + 8) * (f32)(v >> 8) * 0.00390625f;
            f27 = func_003C4088(D_L32_001DEF4C, D_L32_001DEF48, (f32)*(u8 *)(a1 + 0xC) * 0.00390625f);
            if (*(u16 *)(a1 + 0xA) & 1) {
                f21 = 0.0f;
                f24 = 1.0f;
                f23 = func_0038DAB8(func_0038DB48(func_003824E0(-D_L32_001DEF1C, D_L32_001DEF1C)), 3.1415927f);
                f22 = func_003824E0(D_L32_001DEF64, D_L32_001DEF60);
                f20 = func_0038DB48(func_003824E0(f21, 6.2831855f));
                func_003C2F58(p, 0, a0 + 0x10);
                vA[0] = func_0038D098(f20) * D_L32_001DEF58;
                vA[2] = func_0038D0B0(f20) * D_L32_001DEF58;
                vA[1] = f21;
                vec_add_ab(a0 + 0x10, a0 + 0x10, vA);
                *(f32 *)(a0 + 0x14) += D_L32_001DEF68;
                vB[0] = func_0038D098(f23) * f22;
                vB[2] = func_0038D0B0(f23) * f22;
                *(f32 *)(a1 + 0x10) = vB[0];
                vB[1] = f21;
                *(f32 *)(a1 + 0x14) = vB[2];
                *(s32 *)(a1 + 0x18) = func_0038DBD8(func_003824E0(f21, f24), D_L32_001DEF30, D_L32_001DEF2C);
                *(s32 *)(a1 + 0x1C) = func_0038DBD8(func_003824E0(f21, f24), D_L32_001DEF28, D_L32_001DEF24);
            }
            *(f32 *)(a1 + 0x14) += D_L32_001DEF20;
            *(u128_t *)vC = *(u128_t *)(a0 + 0x10);
            vC[0] += *(f32 *)(a1 + 0x10);
            vC[2] += *(f32 *)(a1 + 0x14);
            if (func_003D3CB0(a0 + 0x10, vC, 1, p, 0) != 0) {
                u8 *g = D_L32_001E9980;
                if (*(s32 *)(g + 0x18) != 0) {
                    f32 z = vC[2];
                    f32 d = *(f32 *)(a1 + 0x10) * 0.74f;
                    vC[0] = *(f32 *)(a0 + 0x10) + d;
                    vC[2] = (*(f32 *)(a0 + 0x14) <= *(f32 *)(g + 0x24)) ? z - d : z + d;
                }
            }
            *(u128_t *)(a0 + 0x10) = *(u128_t *)vC;
            fs = f25 + f26;
            fz = 0.0f;
            *(f32 *)(a0 + 0xC) = func_003C4088(D_L32_001DEF50, f27, func_L03_0034B148(*(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), fz));
            *(s32 *)(a0 + 4) = func_0038DBD8(func_L03_0034B148(*(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), fz), *(s32 *)(a1 + 0x18), *(s32 *)(a1 + 0x1C));
            *(s32 *)(a0 + 4) = (*(s32 *)(a0 + 4) & 0xFFFFFF) + ((s32)(func_L03_0034B148(*(s16 *)(a1 + 8) - *(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), D_L32_001DEF18) * 128.0f) << 24);
            *(u8 *)(a0 + 8) = (s32)func_003C4088(f25, fs, func_L03_0034B148(*(s16 *)(a0 + 0xA), *(s16 *)(a1 + 8), fz)) % 256;
        }
    }
}
/* localdecomp:end func_L32_003B66A0 */
