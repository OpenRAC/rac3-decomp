#include "common.h"

/* localdecomp:start func_L39_0064D4A8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0064D4A8;

typedef struct {
    u8 p0[0xC];
    f32 fC;
    u8 p10[0x34 - 0x10];
    s32 w34;
} M_0064D4A8;

typedef struct {
    u8 p0[0x10];
    V_0064D4A8 pos;
    u8 p20[0x68 - 0x20];
    M_0064D4A8 *w68;
    u8 p6C[0xF8 - 0x6C];
    f32 fF8;
} T_0064D4A8;

typedef struct {
    u8 p0[0x42];
    u8 b42;
    u8 b43;
} A_0064D4A8;

typedef struct {
    u8 p0[0xA0];
    V_0064D4A8 pos;
    V_0064D4A8 rot;
    V_0064D4A8 rotv;
    u8 pD0[0x120 - 0xD0];
    V_0064D4A8 vel;
    V_0064D4A8 v130;
    V_0064D4A8 v140;
    u8 p150[0x2AC - 0x150];
    f32 f2AC;
    u8 p2B0[0x2DE - 0x2B0];
    s16 h2DE;
    u8 p2E0[0x2F0 - 0x2E0];
    s32 w2F0;
    u8 p2F4[0x610 - 0x2F4];
    f32 f610;
    u8 p614[4];
    s32 w618;
    u8 p61C[0xFD0 - 0x61C];
    f32 fFD0;
    u8 pFD4[0x15E4 - 0xFD4];
    T_0064D4A8 *w15E4;
    u8 p15E8[4];
    s16 h15EC;
    u8 p15EE[2];
    f32 f15F0;
    f32 f15F4;
    f32 f15F8;
    f32 f15FC;
    f32 f1600;
    f32 f1604;
    f32 f1608;
    s16 h160C;
    s16 h160E;
    u8 p1610[4];
    f32 f1614;
    f32 f1618;
    f32 f161C;
    u8 p1620[0x2468 - 0x1620];
    f32 f2468;
    u8 p246C[0x2524 - 0x246C];
    A_0064D4A8 *w2524;
} S_0064D4A8;

extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00448728(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D328(void *, void *);
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L39_00632D78(void *, s32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CF38(void *, void *);
extern void func_L39_00632A20(void *, void *, void *, f32);
extern f32 func_L39_00632678(u8 *, f32 *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_L39_00632818(void *, void *);
extern void func_L39_0062B740(void *, f32, f32, f32, f32);

/* State handler for swinging from a target moby: turns and tilts the hero towards it, lets the
   stick pump the swing, keeps him on the rope length, which springs towards its set value, and
   picks the swing animation at each turn of the arc. */
void func_L39_0064D4A8(S_0064D4A8 *hero)
{
    V_0064D4A8 to_anchor;
    V_0064D4A8 aim_angles;
    f32 rot[16] __attribute__((aligned(16)));
    f32 inv[16] __attribute__((aligned(16)));
    V_0064D4A8 e;
    V_0064D4A8 v;
    V_0064D4A8 d;
    V_0064D4A8 w;
    f32 length_change;
    f32 previous_length;
    f32 speed;
    f32 previous_vz;
    f32 a;
    f32 k;

    f32 s;
    f32 half_period;
    s32 below_anchor;
    s32 forward;

    if (hero->w618 & 2) {
        if (hero->w2524->b43 == 0x2C) {
            func_L39_0062B4A8(hero, 0x2D, 10, 0, 10.0f);
            hero->f610 = 0.300000012f;
        }
    }
    previous_vz = hero->vel.z;
    if (hero->w15E4 == 0 || hero->w15E4->w68 == 0) {
        return;
    }
    if (hero->w15E4->w68->w34 != 0) {
        f32 h = hero->w15E4->fF8;
        if (90.0f < func_0038DBA0(h, hero->rot.z)) {
            h = func_0038DAB8(h, 3.14159274f);
        }
        func_L01_00448728(&hero->f15FC, &hero->f1608, h, 0.0288000014f, 0.432000041f, 0.0f, 0);
    }
    hero->fFD0 = hero->f15FC;
    func_L39_00633308(hero, 0, 0.0288000014f, 0.432000041f, 0.0942477882f);

    vec_sub_ba(&to_anchor, &hero->w15E4->pos, &hero->pos);
    func_0038CF68(&to_anchor, &to_anchor, 1.0f);
    if (to_anchor.z < 0.230000004f) {
        to_anchor.z = 0.230000004f;
    }
    qzero(&e);
    e.z = hero->rot.z;
    func_0038D328(rot, &e);
    func_0038D5B0(inv, rot);
    below_anchor = 1;
    func_0038D028(&to_anchor, &to_anchor, inv);
    aim_angles.x = -func_0038D160(sqrt_asm(to_anchor.x * to_anchor.x + to_anchor.z * to_anchor.z), to_anchor.y);
    aim_angles.y = func_0038D160(to_anchor.z, to_anchor.x);
    func_L01_00448728(&hero->rot.y, &hero->rotv.y, aim_angles.y, 0.0576000027f, 0.288000017f, 0.191986233f, 0);
    func_L01_00448728(&hero->rot.x, &hero->rotv.x, aim_angles.x, 0.0576000027f, 0.288000017f, 0.191986233f, 0);
    if (!(hero->pos.z < hero->w15E4->pos.z)) {
        below_anchor = 0;
    }
    if (hero->h15EC != 0) {
        if (below_anchor != 0 && hero->w2F0 >= 0x22) {
            if (0.25f < hero->f2468) {
                f32 k;
                func_L39_00632D78(hero, 0, 1.0f);
                k = hero->f2468 * 0.00420000032f;
                if (0.100000009f < k) {
                    k = 0.100000009f;
                }
                v.x = func_0038D098(hero->fFD0) * k;
                v.y = func_0038D0B0(hero->fFD0) * k;
                v.z = 0.0f;
                vec_add_ab(&hero->vel, &hero->vel, &v);
            }
        }
        if (hero->h15EC != 0) {
            if (func_0038CF38(&hero->pos, &hero->w15E4->pos) < hero->f15F0 * 1.57000005f || 1.5f < hero->f2AC) {
                func_L39_00632A20(hero, &hero->vel, &hero->v140, 0.0160000008f);
                if (hero->h160E != 0) {
                    if (0.0f < func_L39_00632678((u8 *)hero, (f32 *)&hero->vel)) {
                        vec_sub_ab(&v, &hero->pos, &hero->w15E4->pos);
                        func_L39_00632A20(hero, &hero->vel, &hero->vel, 0.0228000004f);
                    }
                }
            }
            {
                f32 g = func_0038CEA8(&hero->vel) * 0.000300000014f;
                func_0038CE20(&v, &hero->vel, -1.0f);
                func_0038CF68(&v, &v, g);
                vec_add_ab(&hero->vel, &hero->vel, &v);
            }
        }
    }
    if (hero->w15E4 != 0) {
        M_0064D4A8 *m = hero->w15E4->w68;
        if (m != 0) {
            speed = func_0038CEA8(&hero->vel);
            if (m->fC < speed) {
                func_003C4138(&speed, m->fC, 0.00600000005f);
                func_0038CF68(&hero->vel, &hero->vel, speed);
            }
        }
    }
    k = 0.150000006f;
    a = func_0038DAB8(hero->rot.z, -1.57079637f);
    w.x = func_0038D098(a) * k;
    w.y = func_0038D0B0(a) * k;
    w.z = 0.0f;
    vec_add_ba(&w, &w, &hero->pos);
    vec_add_ab(&v, &w, &hero->vel);
    vec_sub_ab(&d, &v, &hero->w15E4->pos);
    func_0038CF68(&d, &d, hero->f15F4);
    vec_add_ba(&v, &hero->w15E4->pos, &d);
    vec_sub_ab(&hero->vel, &v, &w);
    previous_length = hero->f15F4;
    func_L01_004482A0(&hero->f15F4, &hero->f15F8, hero->f15F0, hero->f1614, hero->f1618, hero->f161C);
    length_change = hero->f15F4 - previous_length;
    if (hero->f15F4 < func_0038CEA8(&d)) {
        func_0038CF68(&d, &d, length_change);
        vec_add_ab(&hero->pos, &hero->pos, &d);
    }
    if (hero->h160E != 0 && below_anchor != 0) {
        k = 0.280000031f;
        s = func_0038CED8(&hero->vel);
        if (s < k) {
            f32 z = 0.0f;
            func_L01_004482A0(&s, &hero->f1604, k, 0.0676800013f, 0.432000041f, z);
            v.x = func_0038D098(hero->f15FC) * hero->f1604;
            v.y = func_0038D0B0(hero->f15FC) * hero->f1604;
            v.z = z;
            vec_add_ba(&hero->vel, &hero->vel, &v);
        }
    }
    if (hero->h15EC == 0 || hero->h2DE == 0) {
        return;
    }
    if (!(previous_vz < 0.0f && 0.0f < hero->vel.z) && hero->h160C == 0) {
        return;
    }
    half_period = sqrt_asm(hero->f15F0 / hero->f1600) * 3.14159274f;
    hero->h160E = 0;
    if (hero->h160C != 0) {
        forward = hero->h160C == 1;
    } else {
        v = hero->v140;
        forward = 0.0f < func_L39_00632818(hero, &v);
    }
    if (forward) {
        if (hero->w2524->b43 != 0x2D) {
            func_L39_0062B4A8(hero, 0x2D, 6, 0, 14.0f);
            hero->h160C = 1;
        } else if (hero->w2524->b42 == hero->w2524->b43) {
            func_L39_0062B740(hero, 42.0f, half_period, 0.5f, -1.0f);
            hero->h160C = 0;
        }
    } else {
        if (hero->w2524->b43 != 0x2D) {
            func_L39_0062B4A8(hero, 0x2D, 0x15, 0, 7.0f);
            hero->h160C = 2;
        } else if (hero->w2524->b42 == hero->w2524->b43) {
            func_L39_0062B740(hero, 12.0f, half_period, 0.5f, -1.0f);
            hero->h160C = 0;
        }
    }
}
/* localdecomp:end func_L39_0064D4A8 */

/* localdecomp:start func_L39_0064DCF0 */
#include "vu0.h"

typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_0064DCF0;

typedef struct {
    u8 p0[0x18];
    s32 w18;
    u8 p1C[0x2C - 0x1C];
} T_0064DCF0;

typedef struct {
    u8 p0[0x2C];
    s32 w2C;
    u8 p30[0x40 - 0x30];
    f32 f40;
    u8 p44[4];
    s32 w48;
} Ob_0064DCF0;

typedef struct {
    u8 p0[0xC];
    f32 fC;
    u8 p10[8];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 p1C[0x30 - 0x1C];
} Hit_0064DCF0;

typedef struct {
    u8 p0[0x20];
    u8 v20[0x80];
    u8 vA0[0x80];
    u8 v120[0x28];
    f32 f148;
    u8 p14C[0x2AC - 0x14C];
    f32 f2AC;
    u8 p2B0[0x2DE - 0x2B0];
    s16 h2DE;
    u8 p2E0[0x10];
    s32 w2F0;
    u8 p2F4[0x319 - 0x2F4];
    u8 b319;
    u8 p31A[0x32E - 0x31A];
    s16 h32E;
    u8 p330[0x370 - 0x330];
    unsigned long d370;
    u8 p378;
    u8 b379;
    u8 p37A[0x469 - 0x37A];
    u8 b469;
    u8 p46A[0x61C - 0x46A];
    s32 w61C;
    u8 p620[8];
    f32 f628;
    u8 p62C[0xFB0 - 0x62C];
    f32 fFB0;
    f32 fFB4;
    u8 pFB8[0xFC0 - 0xFB8];
    vu0_q qFC0;
    f32 fFD0;
    u8 pFD4[0x1040 - 0xFD4];
    vu0_q q1040;
    u8 p1050[0x1064 - 0x1050];
    u8 *w1064;
    s32 w1068;
    f32 f106C;
    u8 p1070[0x107C - 0x1070];
    s16 h107C;
    u8 p107E[0x1080 - 0x107E];
    f32 f1080;
    u8 p1084[0x1A40 - 0x1084];
    u8 b1A40;
    u8 p1A41[0x2524 - 0x1A41];
    void *w2524;
    u8 p2528[8];
    Ob_0064DCF0 *w2530;
    s32 w2534;
} S_0064DCF0;

extern T_0064DCF0 D_L39_0047A8A8_0064DCF0[];
extern u8 D_L39_00483A00[];
extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;

extern f32 func_L39_006325D8(void *, void *);
extern void func_L39_00633620(void *, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_00632298(void *, void *, void *, f32);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern void func_L39_0062FCF0(void *, f32, f32, f32);
extern void func_L01_00511158(void *, void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_L39_00632C48(void *, f32);
extern s32 func_L01_003F1F20(s32, s32);
extern f32 func_L39_00632678(u8 *, f32 *);
extern void func_L39_00632558(void *, void *, void *, f32);
extern void func_L39_00632A20(void *, void *, void *, f32);

/* State handler for hero state 0x14, a leaping melee attack: lunges towards the target or along
   the facing, damages what is in front, shakes the pad and, with the upgraded weapon, starts an
   extra effect at frame 25.7. Then drives the rise and the fall by the state timer. */
void func_L39_0064DCF0(S_0064DCF0 *hero)
{
    s32 full_speed;
    f32 target_distance;
    f32 rise_speed;
    s32 state_time;
    f32 max_fall;
    s32 rise_frames;
    s32 fall_start;

    if (hero->w61C != 0 || hero->f628 < (f32)D_L39_0047A8A8_0064DCF0[hero->h107C].w18) {
        hero->b469 = 2;
    }
    hero->fFB0 = 0.0f;
    full_speed = 0;
    if ((hero->d370 & 0xFFFF0000000000) != 0 || hero->b379 != 0 || 4.0f < hero->f2AC) {
        full_speed = 1;
    }
    if (hero->w1064 != 0) {
        {
            u8 tmp[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));

            vec_sub_ab(tmp, hero->w1064 + 0x10, hero->vA0);
            target_distance = func_L39_006325D8(hero, tmp);
            if ((2.0f < target_distance && target_distance < 5.0f) || full_speed) {
                hero->fFB0 = 0.09f;
            }
            func_L39_00633620(hero, 0.0100000007f, 0.0100000007f);
            func_0038CF68(v, hero->v20, hero->fFB4);
            func_L39_00632298(hero, hero->v120, hero->v120, 0.0f);
            vec_add_ab(hero->v120, hero->v120, v);
        }
    } else {
        if (full_speed && hero->w2F0 < 0x3A) {
            hero->fFB0 = 0.09f;
        }
        func_L39_00633620(hero, 0.006f, 0.006f);
        func_L39_00632298(hero, hero->v120, hero->v120, hero->fFB4);
    }
    if (hero->w1068 != 0 || hero->w1064 != 0) {
        hero->fFD0 = hero->f106C;
        hero->qFC0 = hero->q1040;
        func_L39_00633308(hero, 0, 0.0720000044f, 0.288000017f, 0.3385939f);
    } else if (hero->f628 < 25.0f) {
        func_L39_0062FCF0(hero, 8.0f, 1.04719758f, 1.04719758f);
    }
    rise_speed = 0.15400001406669617f;
    if (2.25f < hero->f2AC) {
        rise_speed = 0.07700000703334808f;
    } else if (1.8f < hero->f2AC) {
        rise_speed = 0.10780000686645508f;
    }
    if (hero->w61C == 0 && 23.5f < hero->f628 && hero->f148 < 0.0f && hero->h2DE != 0) {
        {
            u8 pos[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));
            Hit_0064DCF0 hit;

            *(vu0_q *)pos = *(vu0_q *)hero->vA0;
            func_L01_00511158(hero, pos, pos, -0.5f);
            func_0038CF68(v, hero->v20, 2.0f);
            func_L01_00446760(&hit, hero->w2524, 0x10000, 2.0f, v);
            hit.fC = 5627.9248f;
            hit.b19 = 1;
            hit.h1A = 0x47;
            hit.b18 = 0;
            func_003D4D00(pos, 0x10, hero->w2524, &hit, 0.4f);
        }
    }
    if (func_L39_00632C48(hero, 25.7f) != 0) {
        u16 bits;

        func_L01_003F1F20(0x19, hero->w2534);
        hero->h32E = 0x2A;
        {
            u8 *q = &hero->b1A40;

            if (*q == 0) {
                bits = 0;
            } else {
                Buf_0064DCF0 buf;
                u32 a;
                u32 b;
                s32 n;
                s32 kk;
                s32 m;
                s32 i;
                u8 *dd;

                n = *q;
                kk = ((u32)q - n) & 7;
                m = n + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    *dd++ = D_L39_00483A00[((kk + i) & 7) * 209 + m];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                bits = buf.h[2];
            }
        }
        if ((s16)bits < 0) {
            hero->w2530->f40 = 0.1f;
            hero->w2530->w48 = 0x19;
            hero->w2530->w2C = 0;
            {
                u8 *q = &hero->b319;
                s16 v = 0x1D;
                u8 *hk = q;
                Buf_0064DCF0 buf;
                u32 key;
                s32 kk;
                s32 m;
                s32 i;
                s32 t;
                u8 *dd;

                if (*q == 0) {
                    *q = ++D_L39_004997E0[0];
                } else {
                    t = *q;
                    *q = D_L39_004997E1[0];
                    D_L39_004997E1[0] = t;
                }
                key = ((u32 *)D_L39_004997E0)[((u32)hk * D_L39_0024B9C8) % 510];
                kk = ((u32)q - *q) & 7;
                buf.h[2] = v;
                buf.w[0] = (u32)q ^ key;
                buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                m = *q + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    D_L39_004997E0[m + ((kk + i) & 7) * 255] = *dd++;
                }
            }
        }
    }
    state_time = hero->w2F0;
    rise_frames = 7;
    fall_start = 12;
    if (state_time < rise_frames) {
        f32 f;

        f = func_L39_00632678((u8 *)hero, (f32 *)hero->v120);
        func_003C4138(&f, rise_speed, 0.0600000024f);
        func_L39_00632558(hero, hero->v120, hero->v120, f);
    } else if (state_time > fall_start) {
        func_L39_00632A20(hero, hero->v120, hero->v120, 0.052f);
        if (func_L39_00632678((u8 *)hero, (f32 *)hero->v120) < 0.0f) {
            hero->f1080 = 1.0f;
        }
        max_fall = -0.740000069f;
        if (func_L39_00632678((u8 *)hero, (f32 *)hero->v120) < max_fall) {
            func_L39_00632558(hero, hero->v120, hero->v120, max_fall);
        }
    }
}
/* localdecomp:end func_L39_0064DCF0 */
