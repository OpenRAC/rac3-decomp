/* func_L01_00364180 (2148 B, 34 places). w12j (2026-12-02): 494 -> 154 diff (check.py, file line, all 34
 * places 154). Changes from the w6c draft:
 * - D_L01_001E1B10 / D_L01_001E1B30 declared section(".sdata") (as sibling func_L01_003649E8 does): the
 *   address becomes one `la` insn, so loop.c leaves it in the last loop (life 1 "not desirable") and the
 *   &D_1E1B30[j] / D_1E1B10[j] givs are not reduced; the initial D[1] test becomes lui + lh 0x1b12. The
 *   last loop is a plain `for (j = 1; j < 10 && D[j] > 0x20; j++)`. Whole tail after the strip loop matched
 *   except the dir vsub registers (vf1/vf2 swapped) and the func_L01_003660B0 arg-move order (sched2).
 * - row j-1 as `(*(D_L01_0028E440 + j - 1))[k]`: pointer_int_sum distributes the -1, giving retail's
 *   D-0x140 base (s6) and one j*0x140 mult (ARRAY_REF [j - 1] keeps a second (j-1)*0x140 mult).
 * - `*(vu0_q *)&m[0] = *(vu0_q *)&D[4]` (sibling-style u128 copy): cse anchors on D+0x40 like retail.
 * - D_7D0/D_7D4 as `X -= 0.008f; if (X < 0.7f)` (retail's $f1 for the value).
 * - clamp colour into val itself (`val = (val << 24) | base;` then both col stores): retail's or into $a0
 *   and the sra after the stores. VARIABLE REUSE - review. col[i*2] before col[i*2+1], col[1] before col[0]
 *   (sched1 last-use store order), uv stores in index order 0..7 then v = vnew (matches retail's order).
 * Left (strip loop, ~25 rows): (1) madd for the row lookup: loop pass 1 of the j loop hoists the
 *   D_2C5600 LO_SUM (life 3, T=63: 189 >= 161 insns), so combine sees a live addend and makes madd; the
 *   matched sibling func_L01_00364C20 (base local) gets mult+addu. (2) 0x20404040 hoisted out of the k loop
 *   in loop pass 2 (life 2 * T 54 = 108 >= 106 insns, borderline); that costs a register, so &D_1B10[j-1]
 *   spills to 0xF0 and the address spill slots shift by one (retail F0..FC = sp+0x90..0xC0, 100 = j+1).
 *   (3) 0.05f: the k loop (pass 1) moves it into the j body (T 51*4 = 204 >= 135); retail has it in the j
 *   preheader ($f23), so unext/0.05 take $f22/$f23 the other way. All three fit retail having a k loop with
 *   ~70 more RTL insns at loop time (or a lower threshold) - source shape not found. (4) k loop address
 *   sums: retail `addu v0,s0,t0; move t0,v0; addu +D; addu +D-0x140` (a copy), ours no copy.
 *   (5) m[1] vsub register pair (vf1/vf2) like the dir vsub. Tried without effect: k loop as do-while,
 *   vnew placement, flat 1-D index forms (worse), pointer form for row j too, row lookup forms (madd stays),
 *   -fno-gcse line (worse), s/rnd as separate statements in the last loop, dot in a local, chain stores. */
#include "common.h"

/* localdecomp:start func_L01_00364180 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    s32 col[4];
    f32 uv[8];
    long w70, w78, w80, w88;
} Pkt_00364180;
typedef struct { u8 b0; u8 b1; u8 pad[0xEE]; } Row_00364180;
extern s32 D_L01_001DD760;
extern s32 D_L01_001DD764;
extern s32 D_L01_001DD768;
extern s32 D_L01_001DD76C;
extern s32 D_L01_001DD770;
extern f32 D_L01_001DD77C;
extern f32 D_L01_001DD780;
extern f32 D_L01_001DD784;
extern f32 D_L01_001DD7AC;
extern f32 D_L01_001DD7B0;
extern s32 D_L01_001DD7B4;
extern f32 D_L01_001DD7B8;
extern f32 D_L01_001DD7BC;
extern f32 D_L01_001DD7C0;
extern f32 D_L01_001DD7C4;
extern f32 D_L01_001DD7C8;
extern f32 D_L01_001DD7CC;
extern f32 D_L01_001DD7D0;
extern f32 D_L01_001DD7D4;
__asm__(".extern D_L01_001DD760, 4");
__asm__(".extern D_L01_001DD764, 4");
__asm__(".extern D_L01_001DD768, 4");
__asm__(".extern D_L01_001DD76C, 4");
__asm__(".extern D_L01_001DD770, 4");
__asm__(".extern D_L01_001DD77C, 4");
__asm__(".extern D_L01_001DD780, 4");
__asm__(".extern D_L01_001DD784, 4");
__asm__(".extern D_L01_001DD7AC, 4");
__asm__(".extern D_L01_001DD7B0, 4");
__asm__(".extern D_L01_001DD7B4, 4");
__asm__(".extern D_L01_001DD7B8, 4");
__asm__(".extern D_L01_001DD7BC, 4");
__asm__(".extern D_L01_001DD7C0, 4");
__asm__(".extern D_L01_001DD7C4, 4");
__asm__(".extern D_L01_001DD7C8, 4");
__asm__(".extern D_L01_001DD7CC, 4");
__asm__(".extern D_L01_001DD7D0, 4");
__asm__(".extern D_L01_001DD7D4, 4");
extern s32 D_L01_001DD7DC;
__asm__(".extern D_L01_001DD7DC, 4");
extern s32 D_L01_001D673C;
extern u8 D_001425C0[];
extern u8 *D_001A71A0[];
extern Row_00364180 D_L01_002C5600_00364180[];
extern s16 D_L01_001E1B10_00364180[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1B30[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E29C0_00364180;
extern vu0_v4 D_L01_001E2DC0;
extern vu0_v4 D_L01_0028E3A0[];
extern vu0_v4 D_L01_0028E440[][20];

void func_L01_00364180(void)
{
    extern s32 func_00389598(s32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D160(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038CED8(void *);
    extern s32 func_0038DC20(void *, f32);
    extern void func_L01_00363E68(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch);
    extern void func_0038D328(void *, void *);
    extern void func_L01_003660B0(void *, void *, s32, s32, f32, f32, f32, f32, f32, f32);
    Pkt_00364180 p;
    vu0_v4 m[4];
    vu0_v4 rot;
    vu0_v4 dir;
    f32 u, unext, uprev, v, vnew, t;
    s32 j, k, k1, i, base, val;

    p.w78 = func_00389598(D_L01_001DD770);
    u = D_L01_001DD77C;
    p.w80 = 0x8000000260L;
    p.w88 = (long)D_L01_001DD760 | ((long)D_L01_001DD764 << 2) | ((long)D_L01_001DD768 << 4) |
            ((long)D_L01_001DD76C << 6) | 0x8000000000L;
    p.w70 = 0;
    t = u + 0.001f;
    D_L01_001DD77C = t;
    if (7.0f < t) {
        D_L01_001DD77C = t - 7.0f;
    }
    u = u + 0.3f;
    for (j = 1; j < 10; j++) {
        v = D_L01_001DD780;
        t = v + D_L01_001DD784;
        D_L01_001DD780 = t;
        if (7.0f < t) {
            D_L01_001DD780 = t - 7.0f;
        }
        val = (D_001425C0[0x87] + D_L01_002C5600_00364180)->b1;
        base = 0x404040;
        if (val >= 2) base = 0x406080;
        unext = u + 0.3f;
        for (k = 0; k < 20; k++) {
            k1 = (k + 1) % 20;
            p.pos[0] = D_L01_0028E440[j][k];
            p.pos[1] = D_L01_0028E440[j][k1];
            p.pos[2] = (*(D_L01_0028E440 + j - 1))[k];
            p.pos[3] = (*(D_L01_0028E440 + j - 1))[k1];
            vec_sub_ba(&m[0], &p.pos[0], &p.pos[1]);
            vec_sub_ba(&m[1], &p.pos[2], &p.pos[1]);
            func_0038CE90(&m[2], &m[1], &m[0]);
            vec_sub_ab(&m[3], &p.pos[1], &D_L01_001E29C0_00364180);
            if (0.0f <= func_0038CE68(&m[2], &m[3])) {
                v = v + 0.05f;
            } else {
                vnew = v + 0.05f;
                uprev = u - 0.3f;
                val = D_L01_001E1B10_00364180[j];
                for (i = 0; i < 2; i++) {
                    if (val < 0) {
                        val = 0;
                    }
                    if (val > 0x20) {
                        val = 0x20;
                    }
                    val = (val << 24) | base;
                    p.col[i * 2] = val;
                    p.col[i * 2 + 1] = val;
                    val = D_L01_001E1B10_00364180[j - 1];
                }
                if (j == 1) {
                    p.col[2] = 0x20404040;
                    p.col[3] = 0x20404040;
                } else if (j == 9) {
                    p.col[1] = 0x404040;
                    p.col[0] = 0x404040;
                }
                p.uv[0] = u;
                p.uv[1] = v;
                p.uv[2] = u;
                p.uv[3] = vnew;
                p.uv[4] = uprev;
                p.uv[5] = v;
                p.uv[6] = uprev;
                p.uv[7] = vnew;
                v = vnew;
                func_003D2DA0(&p, 0, 0);
            }
        }
        u = unext;
    }
    func_003A9440(0x47, 0x5360B);
    t = *(f32 *)&D_L01_001DD7DC + 1.0f;
    *(f32 *)&D_L01_001DD7DC = t;
    if (30.0f < t && D_L01_001D673C == 0) {
        D_L01_001DD7B8 = func_0038DAB8(D_L01_001DD7B8, func_003824E0(-1.5f, -3.0f) * 0.017453292f);
        D_L01_001DD7BC = func_0038DAB8(D_L01_001DD7BC, func_003824E0(-3.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7C0 = func_0038DAB8(D_L01_001DD7C0, func_003824E0(-1.5f, -6.5f) * 0.017453292f);
        D_L01_001DD7C4 = func_0038DAB8(D_L01_001DD7C4, func_003824E0(-3.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7C8 = func_0038DAB8(D_L01_001DD7C8, func_003824E0(-4.5f, -6.0f) * 0.017453292f);
        D_L01_001DD7CC = func_0038DAB8(D_L01_001DD7CC, func_003824E0(-5.0f, -8.0f) * 0.017453292f);
        D_L01_001DD7D0 -= 0.008f;
        if (D_L01_001DD7D0 < 0.7f) {
            D_L01_001DD7D0 = 1.7f;
        }
        D_L01_001DD7D4 -= 0.008f;
        if (D_L01_001DD7D4 < 0.7f) {
            D_L01_001DD7D4 = 1.7f;
        }
        if (0.4f < func_0038CE68(&D_L01_001E2DC0, D_001A71A0[0] + 0xC0)) {
            func_L01_00363E68(&D_L01_0028E3A0[1], 0x36, 0.7f, 0.0f, D_L01_001DD7B8, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[1], 0x36, 0.7f, 0.0f, D_L01_001DD7BC, 0.8f);
        }
        *(vu0_q *)&m[0] = *(vu0_q *)&D_L01_0028E3A0[4];
        m[0].w = 0.5f;
        if (func_0038DC20(&m[0], 96.0f) > 0) {
            func_L01_00363E68(&D_L01_0028E3A0[3], 0x36, 1.0f, 0.0f, D_L01_001DD7C0, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[3], 0x36, 1.0f, 0.0f, D_L01_001DD7C4, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[5], 0x36, 1.4f, 0.0f, D_L01_001DD7C8, 0.8f);
            func_L01_00363E68(&D_L01_0028E3A0[5], 0x36, 1.4f, 0.0f, D_L01_001DD7CC, 0.8f);
        }
    }
    D_L01_001DD7AC = func_0038DAB8(D_L01_001DD7AC, func_003824E0(-1.0f, -2.0f) * 0.017453292f);
    D_L01_001DD7B0 = func_0038DAB8(D_L01_001DD7B0, func_003824E0(-2.0f, -4.0f) * 0.017453292f);
    for (j = 1; j < 10 && D_L01_001E1B10_00364180[j] > 0x20; j++) {
        f32 *angle = &D_L01_001E1B30[j];

        *angle = func_0038DAB8(*angle, func_003824E0(17.0f, 25.0f) * 0.017453292f);
        vec_sub_ba(&dir, &D_L01_0028E3A0[j], &D_L01_0028E3A0[j - 1]);
        func_0038CF68(&dir, &dir, 1.0f);
        rot.x = 0.0f;
        rot.y = func_0038D160(func_0038CED8(&dir), dir.z) + -1.5707964f;
        rot.z = func_0038D160(dir.x, dir.y);
        rot.w = 1.0f;
        func_0038D328(m, &rot);
        func_L01_003660B0(&D_L01_0028E3A0[j], m, D_L01_001DD7B4, 0x20604040, *angle, (f32)j * 0.17f + 0.35f, 15.0f, 35.0f,
                          D_L01_001DD7AC, func_003824E0(40.0f, 150.0f));
    }
}
/* localdecomp:end func_L01_00364180 */
