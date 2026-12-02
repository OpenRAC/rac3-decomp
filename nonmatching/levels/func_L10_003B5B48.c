/* PAL near miss (r54, wave 14) for the cut line '-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as -mvu0-use-vf0-vf2'
 * (0x003B5B48-0x003B64C8) with divs '1 0 2': 567 diff, the retail control flow rewritten with vu0.h vec_sub_ab/vec_add_ba/
 * vec_add_ab for retail's VU0 steps and the +-9999.0f bounds; still misaligned from the prologue (retail keeps &D_L10_001E5F00
 * in a register and its high half in t2, the bound stores' order) and not worked further.
 * w7a (2026-11-30), same line and divs: D_L10_001E5F00 as a struct with the state at 0x34 (retail's addiu base +
 * 0x34(base), the prologue now matches), the bounds as mx.z = mx.y = mx.x (retail's store order), the 0x1834 byte
 * on the left of ==, `c.x > mx.x` for the max tests, a second pointer q for the second marker loop: 463 diff,
 * difflib-aligned 170 of 608 (was 567 / 213). Left: the centre/size block's registers, the clamp store of 1.0f
 * (retail lui/swc1 -0x13A8, not gp-relative like the two stores before it), then the dust loop.
 * w11g (2026-12-02), same cut line, divs row '0 0 2' (not '1 0 2': gen_divs_nops counts the first div.s's nop, but
 * that nop is ps2as's own mtc1-hazard nop, emitted with any row; '1 0 2' gives two nops there): 338 diff, difflib 97
 * changed lines (was 463 / 170+). Fixes: no `.extern D_L10_001DEC58, 4` (size unknown to Ps2EeAs: the two stores in
 * delay slots go through $gp, the clamp store through lui $at, as retail); D_L10_001E1500/1510 section(".sdata")
 * (asm operands printed bare -> lqc2/sqc2 %lo($at), la as adjacent lui/addiu); D_L10_0021EB98 as `u8 *[]`, [0x61][3]
 * (retail addiu base + lw 0x184, as func_L01_00321A80); dust loop as D[i].field (no pointer p: retail recomputes
 * &D[i] per arm with madd); spawn's vel-rotation floats, the life arm's two widths and each lt as their own scoped
 * locals (f21/f20, f20/f21, lt/res share s0); the 0044FB80 int result `sc` apart from lt; 00475C60 prototype with
 * the trailing 0 last (sibling L10_00407268.c's), `w *= f; h *= f;`.
 * LEFT (one cause): retail has TWO copies of &D[i] in the spark loop's preheader (s7 for `t = D[i].pos`'s lq, s4 for
 * vec_sub_ab's b: mult s4 / mult a0, addu s7 / addu s4); ours CSE merges them (cse.c: the param's mult is replaced by
 * t's), so one callee reg is free and loop-hoisted la D_L10_002A1F20 gets fp (48 in s7). Retail: 48 in fp, la D
 * spilled and rematerialized (lui/addiu at each use, three madds in the life arm's vec_add_ab). Proof: writing the
 * t copy after vec_sub_ab (wrong semantics, test only) gives retail's fp=48 layout and 308 diff. Tried for the two
 * copies: t via *(vu0_v4 *)&D[i], vec_sub b as &D[i], inner loop as for(k=n;k>0;k--)/k!=0/while(n-- > 0)/k<=n;
 * a separate vel symbol D_L10_002A1F30 (no change to the hoisting). Remaining diffs are all this cascade (outer
 * preheader regs, spawn arm's first-call order, spawn vec_add lqc2 order, spark preheader, life-arm madds). */
#include "common.h"

/* localdecomp:start func_L10_003B5B48 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;     /* 0x00 */
    vu0_v4 vel;     /* 0x10 */
    s32 life;       /* 0x20 */
    s32 delay;      /* 0x24 */
    s32 pad28[2];
} Dust_003B5B48;

typedef struct {
    f32 x, y, z;
    u8 padC[0x10];
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
} Mark_003B5B48;

extern f32 D_L10_001DEC58;
typedef struct { u8 pad[0x34]; s32 state; } Sc_3B5B48;
extern Sc_3B5B48 D_L10_001E5F00;
extern Mark_003B5B48 *D_L10_001E0154;
extern Mark_003B5B48 *D_L10_001E0158;
extern u8 D_L10_0023A300[];
extern u8 *D_L10_0021EB98[];
extern Dust_003B5B48 D_L10_002A1F20[4];
extern vu0_v4 D_L10_001E1500 __attribute__((section(".sdata")));
extern vu0_v4 D_L10_001E1510 __attribute__((section(".sdata")));

void func_L10_003B5B48(void *arg) {
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0044FB80(void *, void *, f32, f32, f32);
    extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, f32, s32, s32, s32, s32, f32, f32, s32);
    extern void func_003C4C18(void *, f32);
    extern s32 func_L01_004AAC98(s32, s32, void *, s32);
    s32 st;
    s32 i;

    st = D_L10_001E5F00.state;
    if (st == 1) {
        vu0_v4 mn;
        vu0_v4 mx;
        vu0_v4 c;
        vu0_v4 center;
        vu0_v4 size;
        Mark_003B5B48 *r;
        s32 cnt;

        cnt = 0;
        for (r = D_L10_001E0154; r < D_L10_001E0158; r++) {
            r->b1C = 0xFF;
            if (D_L10_0023A300[0x1834] == r->b1D) {
                cnt++;
            }
        }
        mx.z = mx.y = mx.x = -9999.0f;
        mn.z = mn.y = mn.x = 9999.0f;
        if (cnt != 0) {
            Mark_003B5B48 *q;
            for (q = D_L10_001E0154; q < D_L10_001E0158; q++) {
                if (D_L10_0023A300[0x1834] == q->b1D) {
                    c.x = q->x;
                    c.y = q->y;
                    c.z = q->z;
                    if (c.x > mx.x) mx.x = c.x;
                    if (c.y > mx.y) mx.y = c.y;
                    if (c.z > mx.z) mx.z = c.z;
                    if (c.x < mn.x) mn.x = c.x;
                    if (c.y < mn.y) mn.y = c.y;
                    if (c.z < mn.z) mn.z = c.z;
                }
            }
        }
        center = mx;
        size = mx;
        center.x = mn.x;
        vec_sub_ab(&D_L10_001E1510, &size, &center);
        center.y = (mx.y + mn.y) * 0.5f;
        center.z = (mx.z + mn.z) * 0.5f;
        D_L10_001E1500 = center;
        for (i = 0; i < 4; i++) {
            D_L10_002A1F20[i].life = 0;
            D_L10_002A1F20[i].delay = 0;
        }
    } else if ((u32)(st - 0x149) < 5) {
        D_L10_001DEC58 = (f32)(st - 0x149) / 5.0f;
    } else if ((u32)(st - 0x14E) < 10) {
        D_L10_001DEC58 = (f32)(0x157 - st) / 10.0f;
        if (1.0f < D_L10_001DEC58) {
            D_L10_001DEC58 = 1.0f;
        }
    }
    if (D_L10_001E5F00.state < 0x3B) {
        return;
    }
    for (i = 0; i < 4; i++) {
        vu0_v4 t;
        vu0_v4 d;
        u8 *res;
        f32 a;
        f32 b;

        if (D_L10_002A1F20[i].life == 0 && D_L10_002A1F20[i].delay == 0) {
            s32 n;
            s32 k;
            f32 g;
            f32 sp;
            f32 an;

            D_L10_002A1F20[i].life = func_00382498(20, 25);
            D_L10_002A1F20[i].delay = func_00382498(10, 5);
            func_0038CE20(&t, &D_L10_001E1510, func_003824E0(0.0f, 1.8f));
            vec_add_ba(&D_L10_002A1F20[i].pos, &D_L10_001E1500, &t);
            qzero(&D_L10_002A1F20[i].vel);
            sp = func_003824E0(25.0f, 30.0f);
            an = func_003824E0(-3.1415927f, 3.1415927f);
            func_L01_0044FB80(&D_L10_002A1F20[i].vel, &D_L10_002A1F20[i].vel, sp, an, func_003824E0(-3.1415927f, 3.1415927f));
            D_L10_002A1F20[i].vel.x = 0.0f;
            vec_add_ab(&D_L10_002A1F20[i].pos, &D_L10_002A1F20[i].vel, &D_L10_002A1F20[i].pos);
            func_0038CF68(&D_L10_002A1F20[i].vel, &D_L10_002A1F20[i].vel, func_003824E0(4.0f, 6.0f));
            n = func_00382498(20, 30);
            g = func_003824E0(0.0f, 0.25f);
            for (k = 0; k < n; k++) {
                f32 s;
                f32 h;
                s32 lt;

                lt = (func_00382498(90, 120) * 5 + 2) / 6;
                a = func_003824E0(15.0f, 18.0f);
                b = a + a;
                t = D_L10_002A1F20[i].pos;
                s = func_003824E0(10.0f, 14.0f);
                h = func_003824E0(-3.1415927f, 3.1415927f);
                func_L01_0044FB80(&t, &t, s, h, func_003824E0(-3.1415927f, 3.1415927f));
                vec_sub_ab(&d, &t, &D_L10_002A1F20[i].pos);
                func_0038CF68(&d, &d, g);
                d.z += func_003824E0(0.0f, 0.2f);
                res = func_L01_00475C60(&t, &d, lt, func_00382498(-1, 1), 0x7F407FFF, 0x1020FF,
                                        a * 210000.0f, b * 210000.0f, 0.0f, 0);
                if (res != 0) {
                    res[9] = 0xF2;
                    res[2] = D_L10_0021EB98[0x61][3];
                    if (func_00382468(2) == 0) {
                        res[3] = 0x44;
                    }
                }
                if (func_00382468(2) == 0) {
                    s32 life2;
                    s32 sc;

                    func_0038CF68(&d, &d, func_003824E0(1.5f, 3.0f));
                    sc = func_L01_00443A18(2.0f, 5.0f);
                    life2 = (func_00382498(40, 65) * 5 + 2) / 6;
                    res = func_L01_004713C8(&t, &d, life2, func_003824E0(2.0f, 5.0f) * 210000.0f, 0x7F407FFF, sc,
                                            0x7F, 0x7F, 0.0f, 0.0f, 1);
                    if (res != 0) {
                        res[9] = 0xF2;
                        if (func_00382468(2) == 0) {
                            res[3] = 0x44;
                        }
                    }
                }
            }
            func_L01_004AAC98(0, 0, arg, 0x1F7B);
        } else if (D_L10_002A1F20[i].life > 0) {
            D_L10_002A1F20[i].life--;
            if (D_L10_002A1F20[i].life >= 11) {
                f32 f;
                f32 w;
                f32 h;
                s32 lt;

                t = D_L10_002A1F20[i].pos;
                qzero(&d);
                func_003C4C18(&d, 0.15f);
                d.z += func_003824E0(0.0f, 0.2f);
                lt = (func_00382498(50, 70) * 5 + 2) / 6;
                w = func_003824E0(16.0f, 20.0f);
                h = w + w;
                f = (f32)D_L10_002A1F20[i].life / 20.0f * 0.8f + 0.2f;
                w *= f;
                h *= f;
                res = func_L01_00475C60(&t, &d, lt, func_00382498(-1, 1), 0x7F407FFF, 0x1020FF,
                                        w * 210000.0f, h * 210000.0f, 0.0f, 0);
                if (res != 0) {
                    res[9] = 0xF2;
                    res[2] = D_L10_0021EB98[0x61][3];
                    if (func_00382468(2) == 0) {
                        res[3] = 0x44;
                    }
                }
                vec_add_ab(&D_L10_002A1F20[i].pos, &D_L10_002A1F20[i].vel, &D_L10_002A1F20[i].pos);
            }
        } else {
            D_L10_002A1F20[i].delay--;
        }
    }
}
/* localdecomp:end func_L10_003B5B48 */
