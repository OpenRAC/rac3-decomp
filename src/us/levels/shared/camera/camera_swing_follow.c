#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003EC1A0 (src/levels/shared/L01_003EB9C8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003EA2F0 */
extern u8 camera_transform_us[];
extern u16 *moby_groups_us[];
extern u8 *moby_array_base_veldin_us;
extern s32 level_current_veldin;
extern f32 func_003BEBF8(void *, f32, f32);
extern f32 func_0037E9B0(f32, f32, f32 *, f32, f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388730(void *, void *);
extern f32 func_00388770(void *);
extern f32 func_00388A28(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003883C8(void *);

void camera_swing_follow_us(u8 *o)
{
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    u8 *p;
    u8 *q;
    u8 *ent;
    u8 *e;
    f32 *ang;
    f32 *pa;
    u8 *tgt;
    u8 *t0;
    u8 *best;
    u8 *mob;
    u16 *l;
    f32 d;
    f32 lim;
    f32 dist;
    f32 h;
    f32 bd;
    f32 dot;
    f32 x;

    p = *(u8 **)(o + 0x70);
    ent = camera_transform_us + *(s32 *)(o + 0x94) * 0x460;
    q = p + 0x40;
    e = ent + 0x150;
    pa = (f32 *)(p + 0xA0);
    ang = (f32 *)(p + 0xB8);
    t0 = *(u8 **)(e + 0x138);
    if (t0 != 0 && *(s32 *)(e + 0x100) == 0x2B) {
        d = *(f32 *)(t0 + 0x18) - *(f32 *)(e + 0x48);
        lim = *(f32 *)(e + 0x140);
        if (lim < d) {
            d = *(f32 *)(e + 0x140);
        } else if (d < 0.0f) {
            d = 0.0f;
        }
        d /= *(f32 *)(e + 0x140);
        h = d + d;
        dist = d + 3.65f;
    } else {
        dist = 4.64f;
        h = 2.0f;
    }
    func_003BEBF8(*(u8 **)(*(u8 **)(ent + 0x50) + 0x70) + 0xA0, dist, 0.13333334f);
    func_003BEBF8(*(u8 **)(*(u8 **)(ent + 0x50) + 0x70) + 0xB0, h, 0.0666666701f);
    func_003BEBF8(*(u8 **)(*(u8 **)(ent + 0x50) + 0x70) + 0x8C, h - 0.5f, 0.13333334f);
    if (*(s32 *)(e + 0x100) == 0x2B) {
        if ((level_current_veldin != 0xE && level_current_veldin != 7 && level_current_veldin != 9)
            || ((tgt = *(u8 **)(e + 0x138)) != 0 && tgt[0x21] == 0xFF)) {
            *ang = func_0037E9B0(*ang, *(f32 *)(e + 0x58), ang + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            best = 0;
            bd = 1000.0f;
            l = moby_groups_us[tgt[0x21]];
            if (l != 0) {
                do {
                    mob = moby_array_base_veldin_us + ((*l & 0x7FFF) << 8);
                    if (mob != tgt) {
                        if (*(s16 *)(mob + 0xAA) == 0x323 || *(s16 *)(mob + 0xAA) == 0x2F6 || *(s16 *)(mob + 0xAA) == 0x19C4) {
                            vec_sub_ab(&v10, mob + 0x10, tgt + 0x10);
                            func_00388830(&v20, &v10, 1.0f);
                            v30.x = func_00388960(*(f32 *)(e + 0x58));
                            v30.y = func_00388978(*(f32 *)(e + 0x58));
                            v30.z = 0.0f;
                            dot = func_00388730(&v20, &v30);
                            if (0.0f < dot) {
                                x = func_00388770(&v10) - dot * 10.0f;
                                if (x < bd) {
                                    best = mob;
                                    bd = x;
                                }
                            }
                        }
                    }
                } while (*(s16 *)l++ >= 0);
            }
            if (best != 0) {
                vec_sub_ab(&v10, best + 0x10, tgt + 0x10);
                *ang = func_0037E9B0(*ang, func_00388A28(v10.x, v10.y), ang + 1, 0.00125f, 0.175f, 0.0f);
            } else if (*(s32 *)(q + 0x40) == 1) {
                *ang = func_0037E9B0(*ang, *(f32 *)(*(u8 **)(q + 0x44) + 0xF8), ang + 1, 0.00125f, 0.175f, 0.0f);
            } else {
                *ang = func_0037E9B0(*ang, *(f32 *)(e + 0x58), ang + 1, 0.00125f, 0.175f, 0.0f);
            }
        }
    } else if (*(s32 *)(e + 0x100) == 0x24) {
        if (*(s32 *)(q + 0x40) == 1) {
            *ang = func_0037E9B0(*ang, *(f32 *)(*(u8 **)(q + 0x44) + 0xF8), ang + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            *ang = func_0037E9B0(*ang, *(f32 *)(e + 0x58), ang + 1, 0.00125f, 0.175f, 0.0f);
        }
    }
    *(f32 *)(q + 0x30) = func_00388960(*ang);
    *(f32 *)(q + 0x34) = func_00388978(*ang);
    *(s32 *)(q + 0x38) = 0;
    *(f32 *)(q + 0x3C) = *(f32 *)(q + 0x38);
    func_00388830(&v0, q + 0x30, -*pa);
    v0.z = v0.z + pa[4];
    vec_add_ba(&v0, &v0, e + 0x40);
    if (func_003883C8(p + 0x1E) != 0) {
        *(vu0_q *)(o + 0x30) = *(vu0_q *)&v0;
    } else {
        *(vu0_q *)(o + 0x30) = *(vu0_q *)&v0;
    }
}
/* localdecomp:end func_L01_003EA2F0 */
