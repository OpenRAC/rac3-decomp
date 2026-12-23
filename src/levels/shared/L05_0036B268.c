#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_0036B268 */
typedef int u128_0036B268 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0036B268;
typedef struct { V_0036B268 v0; u8 pad10[0x20]; } C_0036B268;
typedef struct { s32 w0; s32 w4; s32 w8; } P_0036B268;
typedef struct { u8 pad00[1]; u8 b1; u8 pad02[0x6A]; f32 f6C; u8 pad70[0x80]; } R_0036B268;
typedef struct { u8 pad00[0x25C0]; u8 *w25C0; } H_0036B268;

extern H_0036B268 D_001A4BE0;
extern u8 D_001425C0[];
extern R_0036B268 D_L05_002C7FC0[];
extern u8 *D_L05_001EE740[];
extern u128_0036B268 D_L05_001EA6E0;
extern u8 D_L05_0028DE00_0036B268[];
extern void func_L05_0036B870(u8 *);
extern s32 func_0038CAD0(void *);
extern void func_L05_0036B5E0(u8 *);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern u8 *func_00382348(void *);
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L05_0036BC98(u8 *, u8 *, s32);
extern void func_L01_0034C9F0(void *, s32, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L05_0036BF28();
extern void func_L01_00404A10_0036B268(void *, void *);
extern void func_003C2880(void *);

/* Update for a short-lived electric burst: each frame it damages the mobys within 10 units and
   sends lightning arcs to those it can hurt and to one random spot. When its timer runs out it
   frees its arcs and removes itself. */
void func_L05_0036B268(u8 *moby) {
    P_0036B268 *pvars;
    V_0036B268 arc_end;
    V_0036B268 height_offset;
    V_0036B268 push;
    C_0036B268 damage_info;
    s32 hit_count;
    s32 i;
    u8 **hit_list;
    f32 angle;
    f32 damage;

    pvars = *(P_0036B268 **)(moby + 0x68);
    if (func_0038CAD0(pvars) == 0) {
        func_L05_0036B5E0(moby);
        hit_count = func_003D4D00(moby + 0x10, 1, moby, 0, 10.0f);
        if (hit_count != 0 && D_L05_002C7FC0[D_001425C0[0x3F]].b1 != 0 && hit_count > 0) {
            hit_list = D_L05_001EE740;
            for (i = hit_count; i != 0; i--, hit_list++) {
                u8 *t = func_00382348(*hit_list);
                if (t == 0) {
                    continue;
                }
                if ((*(u16 *)(*hit_list + 0x34) & 0x4000) == 0) {
                    continue;
                }
                if (*hit_list == D_001A4BE0.w25C0) {
                    continue;
                }
                func_L01_004C7D98(moby + 0x10, &height_offset);
                func_0038CF68(&height_offset, &height_offset, *(f32 *)(t + 0x10));
                vec_add_ba(&arc_end, *hit_list + 0x10, &height_offset);
                func_L05_0036BC98(moby, (u8 *)&arc_end, 4);
                if (pvars->w0 == 0x1D) {
                    if (D_L05_002C7FC0[D_001425C0[0x3F]].b1 >= 2) {
                        func_L01_0034C9F0(*hit_list, 0x3F, pvars->w4);
                    }
                }
                vec_sub_ba(&push, *hit_list + 0x10, moby + 0x10);
                func_0038CF68(&push, &push, 1.5f);
                func_0038CF68(&damage_info, &damage_info, 2.0f);
                {
                    R_0036B268 *r = &D_L05_002C7FC0[D_001425C0[0x3F]];
                    damage = r->f6C * 0.001f;
                }
                if (pvars->w8 != 0) {
                    func_L01_00446760(&damage_info, moby, 0x110000, damage, &push);
                } else {
                    func_L01_00446760(&damage_info, moby, 0x210000, damage, &push);
                }
                damage_info.v0 = push;
                *(s32 *)((u8 *)&damage_info + 0x20) = 1;
                damage_info.v0.w = 5627.925f;
                *((u8 *)&damage_info + 0x18) = 5;
                *((u8 *)&damage_info + 0x19) = 3;
                *(u16 *)((u8 *)&damage_info + 0x1A) = *(u16 *)(*hit_list + 0xAA);
                func_L01_00446978(*hit_list, &damage_info);
            }
        }
        angle = func_00382538();
        func_00382760(&arc_end, 7.0f, angle, func_00382538());
        vec_add_ab(&arc_end, &arc_end, moby + 0x10);
        if (func_003D3CB0(moby + 0x10, &arc_end, 0, moby, 0) != 0) {
            *(u128_0036B268 *)&arc_end = D_L05_001EA6E0;
        }
        func_L05_0036BC98(moby, (u8 *)&arc_end, 4);
        func_L05_0036BF28(moby);
        func_L01_00404A10_0036B268(func_L05_0036B870, moby);
    } else {
        s32 j;
        for (j = 15; j >= 0; j--) {
            u8 *e = D_L05_0028DE00_0036B268 + j * 0xB0;
            *(s32 *)(e + 0x9C) = 0;
        }
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L05_0036B268 */

/* localdecomp:start func_L05_0036B5E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0036B5E0;
typedef struct { u8 pad0[8]; s32 w8; } S_0036B5E0;

extern u8 *D_L05_00220758[];
extern void func_003C5180(void *, void *, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
extern void func_00382580(void *, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004735F0(void *, void *, s32, f32);

/* Emits the burst's per-frame effects: three rising puffs and a ray. pvars+8 selects the
   alternate color and sprite. */
void func_L05_0036B5E0(u8 *moby) {
    S_0036B5E0 *pvars;
    V4_0036B5E0 unused_out;
    V4_0036B5E0 vel;
    V4_0036B5E0 pos;
    s32 i;
    s32 colour;
    f32 elevation;
    f32 azimuth;
    f32 size;
    u8 *particle;

    pvars = *(S_0036B5E0 **)(moby + 0x68);
    func_003C5180(moby + 0x10, &unused_out, 1);
    for (i = 2; i >= 0; i--) {
        colour = 0x4F808080;
        elevation = func_003824E0(-0.9599311f, -1.3962634f);
        azimuth = func_00382538();
        func_00382760(&vel, func_003824E0(0.0f, 0.5f) * 0.020000001f, azimuth, elevation);
        size = func_003824E0(0.65f, 0.85f) * 210000.0f;
        pos.x = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.3f);
        pos.y = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.3f);
        pos.z = *(f32 *)(moby + 0x18) + func_L01_00443A18(0.0f, 0.3f);
        if (pvars->w8 != 0) {
            colour = 0x4F202080;
        }
        particle = func_L01_004708C8(&pos, &vel, colour, 0x08101010, size, func_00382498(17, 29), 1, 0.5f, 1, -1, 1);
        if (particle != 0) {
            if (pvars->w8 != 0) {
                particle[2] = D_L05_00220758[0x16C / 4][0];
            } else {
                particle[2] = D_L05_00220758[0x16C / 4][1];
            }
        }
    }
    func_00382580(&vel, 0.0f, 0.025f);
    vec_add_ba(&vel, &vel, moby + 0x10);
    vec_sub_ba(&pos, moby + 0x10, &vel);
    func_0038CF68(&pos, &pos, -0.015000001f);
    func_L01_004735F0(&vel, &pos, 0x11, 5.0f);
}
/* localdecomp:end func_L05_0036B5E0 */

/* localdecomp:start func_L05_0036B870 */
extern u8 D_L05_0028DE00_0036B870[];
extern s32 D_L05_001E16E0_0036B870;
extern f32 D_L05_001E16E4_0036B870;
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern void func_L05_0036BAD0_0036B870(void *a0, u8 *s);

/* Draw callback for the burst: draws its arcs, flares at the ends of those fully extended, and a
   central flash that grows and fades. */
void func_L05_0036B870(u8 *moby) {
    s32 i;
    u8 *arc;

    for (i = 0; i < 16; i++) {
        arc = D_L05_0028DE00_0036B870 + i * 0xB0;
        if (*(u8 **)(arc + 0x9C) != moby) {
            continue;
        }
        func_L05_0036BAD0_0036B870(moby, arc);
        if (*(s32 *)(arc + 0xA0) != 0) {
            continue;
        }
        func_003D9508(arc + 0x30, 0x39, 0x3F7F0000, 1, func_003824E0(0.125f, 0.25f) * 5.0f, 1.25f, func_00382538());
        func_003D9508(arc + 0x30, 0x39, 0x5F7F7F7F, 1, func_003824E0(0.0625f, 0.125f) * 5.0f, 1.24f, func_00382538());
        func_003D9508(arc + 0x30, 0xB, 0x103F0000, 1, func_003824E0(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
    }
    func_003D9508(moby + 0x10, 0x1A, ((D_L05_001E16E0_0036B870 + 0x14) << 24) | 0xFF0032, 1, D_L05_001E16E4_0036B870, 0.5f, 0.0f);
    func_003D9508(moby + 0x10, 0x3D, (D_L05_001E16E0_0036B870 << 24) | 0xFF0032, 1, D_L05_001E16E4_0036B870, 0.5f, 0.0f);
    func_003D9508(moby + 0x10, 0x3D, (D_L05_001E16E0_0036B870 << 24) | 0xFF0032, 1, D_L05_001E16E4_0036B870 + D_L05_001E16E4_0036B870, 0.5f, 0.0f);
    D_L05_001E16E4_0036B870 = D_L05_001E16E4_0036B870 + 0.3f;
    D_L05_001E16E0_0036B870 -= 6;
    if (D_L05_001E16E0_0036B870 < 0) {
        D_L05_001E16E0_0036B870 = 0;
    }
}
/* localdecomp:end func_L05_0036B870 */

/* localdecomp:start func_L05_0036BAD0 */
extern void func_L01_00445208(void *, void *, void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L05_0036C2F0(void *, s32, void *, s32);

/* Draws one arc: 17 jittered points on a cubic curve from the arc's start to its current end, as
   a ribbon that is brighter while more than 7 frames of life remain. */
void func_L05_0036BAD0(void *moby, u8 *arc) {
    vu0_v4 points[17];
    vu0_v4 control_1;
    vu0_v4 control_2;
    vu0_v4 jitter;
    vu0_q qc;
    s32 i;

    for (i = 0; i < 16; i++) {
        *(vu0_q *)&control_1 = *(vu0_q *)arc;
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)(arc + 0x30)));
        *(vu0_q *)&control_2 = *(vu0_q *)(arc + 0x10);
        vec_add_ba(&control_1, &control_1, arc + 0x20);
        {
            vu0_q qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(control_2));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(control_2) : "j"(qr));
        }
        func_L01_00445208(&points[i], arc + 0x20, arc + 0x30, &control_1, &control_2, (f32)i / 15.0f);
        *(s32 *)&jitter.w = 0;
        jitter.x = func_003824E0(-1.0f, 1.0f);
        jitter.y = func_003824E0(-1.0f, 1.0f);
        jitter.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68(&jitter, &jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (*(s32 *)(arc + 0x98) >= 8) {
        func_L05_0036C2F0(moby, func_00382498(0x40, 0x80), points, 0x11);
    } else {
        func_L05_0036C2F0(moby, func_00382498(0, 0x40), points, 0x11);
    }
}
/* localdecomp:end func_L05_0036BAD0 */

/* localdecomp:start func_L05_0036BC98 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q0;
    u128_t q10;
    f32 x20, y24, z28, p2C;
    u128_t q30;
    u128_t q40;
    f32 f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94;
    s32 w98;
    s32 w9C;
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 pAC;
} P_0036BC98;

extern P_0036BC98 D_L05_0028DE00[];
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);

/* Claims a free slot of the 16-entry arc table for owner: an arc from the owner's position to
   *pos that takes arg frames to extend, with random wobble settings. Does nothing if all are in
   use. */
void func_L05_0036BC98(u8 *owner, u8 *pos, s32 frames) {
    s32 i;
    P_0036BC98 *arc;
    P_0036BC98 *arcs = D_L05_0028DE00;

    for (i = 0; i < 16; i++) {
        arc = &arcs[i];
        if (arc->w9C == 0) {
            arc->w9C = (s32)owner;
            *(u128_t *)&arc->x20 = *(u128_t *)(owner + 0x10);
            arc->q40 = *(u128_t *)pos;
            arc->x20 += func_003824E0(-0.1f, 0.1f);
            arc->y24 += func_003824E0(-0.1f, 0.1f);
            arc->z28 += func_003824E0(-0.1f, 0.1f);
            arc->f50 = func_003824E0(-3.1415927f, 3.1415927f);
            arc->f54 = func_003824E0(-3.1415927f, 3.1415927f);
            arc->f58 = func_003824E0(-3.1415927f, 3.1415927f);
            arc->f74 = func_003824E0(-3.1415927f, 3.1415927f);
            arc->f78 = func_003824E0(-3.1415927f, 3.1415927f);
            arc->f7C = func_003824E0(-3.1415927f, 3.1415927f);
            arc->f5C = func_L01_00443A18(0.001f, 0.005f);
            arc->f60 = func_L01_00443A18(0.001f, 0.005f);
            arc->f64 = func_L01_00443A18(0.001f, 0.005f);
            arc->f80 = func_L01_00443A18(0.001f, 0.005f);
            arc->f84 = func_L01_00443A18(0.001f, 0.005f);
            arc->f88 = func_L01_00443A18(0.001f, 0.005f);
            arc->f68 = func_003824E0(3.25f, 4.75f);
            arc->f6C = func_003824E0(3.25f, 4.75f);
            arc->f70 = func_003824E0(3.25f, 4.75f);
            arc->f8C = func_003824E0(3.25f, 4.75f);
            arc->f90 = func_003824E0(3.25f, 4.75f);
            arc->f94 = func_003824E0(3.25f, 4.75f);
            arc->w98 = 17;
            qzero(&arc->q0);
            arc->wA4 = arc->wA0 = frames;
            qzero(&arc->q10);
            arc->wA8 = 0;
            return;
        }
    }
}
/* localdecomp:end func_L05_0036BC98 */

/* localdecomp:start func_L05_0036BF28 */
#include "vu0.h"

typedef struct {
    f32 rot[3];
    f32 pad0C;
    f32 rot2[3];
    f32 pad1C;
    vu0_q pos;
    vu0_q out;
    vu0_q target;
    f32 ang[3];
    f32 spd[3];
    f32 amp[3];
    f32 ang2[3];
    f32 spd2[3];
    f32 amp2[3];
    s32 life;
    void *owner;
    s32 time;
    s32 total;
    s32 flag;
    u8 padAC[4];
} E_36BF28_0036BF28;
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} O_36BF28_0036BF28;
extern E_36BF28_0036BF28 D_L05_0028DE00_0036BF28[16];
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern s32 func_0038CAD0(void *);

/* Advances the arcs belonging to moby o: keeps them attached to it, wobbles their control
   points, grows each toward its target and frees it after its life runs out. */
void func_L05_0036BF28(O_36BF28_0036BF28 *moby) {
    vu0_q to_target;
    E_36BF28_0036BF28 *arc;
    E_36BF28_0036BF28 *arcs;
    s32 i;

    arcs = D_L05_0028DE00_0036BF28;
    for (i = 0; i < 16; i++) {
        arc = &arcs[i];
        if (arc->owner != moby) {
            continue;
        }
        ((f32 *)&arc->pos)[0] += func_003824E0(-0.1f, 0.1f);
        ((f32 *)&arc->pos)[1] += func_003824E0(-0.1f, 0.1f);
        ((f32 *)&arc->pos)[2] += func_003824E0(-0.1f, 0.1f);
        vec_sub_ba(&to_target, &arc->target, &arc->pos);
        arc->pos = moby->pos;
        vec_add_ba(&arc->target, &arc->pos, &to_target);
        if (arc->time != 0) {
            arc->ang[0] = func_0038DAB8(arc->ang[0], arc->spd[0] * 100.0f);
            arc->ang[1] = func_0038DAB8(arc->ang[1], arc->spd[1] * 100.0f);
            arc->ang[2] = func_0038DAB8(arc->ang[2], arc->spd[2] * 100.0f);
            arc->ang2[0] = func_0038DAB8(arc->ang2[0], arc->spd2[0] * 100.0f);
            arc->ang2[1] = func_0038DAB8(arc->ang2[1], arc->spd2[1] * 100.0f);
            arc->ang2[2] = func_0038DAB8(arc->ang2[2], arc->spd2[2] * 100.0f);
        } else {
            arc->ang[0] = func_0038DAB8(arc->ang[0], arc->spd[0] * 50.0f);
            arc->ang[1] = func_0038DAB8(arc->ang[1], arc->spd[1] * 50.0f);
            arc->ang[2] = func_0038DAB8(arc->ang[2], arc->spd[2] * 50.0f);
            arc->ang2[0] = func_0038DAB8(arc->ang2[0], arc->spd2[0] * 50.0f);
            arc->ang2[1] = func_0038DAB8(arc->ang2[1], arc->spd2[1] * 50.0f);
            arc->ang2[2] = func_0038DAB8(arc->ang2[2], arc->spd2[2] * 50.0f);
        }
        arc->rot[0] = func_0038D098(arc->ang[0]) * arc->amp[0];
        arc->rot[1] = func_0038D0B0(arc->ang[1]) * arc->amp[1];
        arc->rot[2] = -func_0038D0B0(arc->ang[2]) * arc->amp[2];
        arc->rot2[0] = func_0038D098(arc->ang2[0]) * arc->amp2[0];
        arc->rot2[1] = func_0038D0B0(arc->ang2[1]) * arc->amp2[1];
        arc->rot2[2] = -func_0038D0B0(arc->ang2[2]) * arc->amp2[2];
        func_0038CDF8(&arc->out, &arc->pos, &arc->target, 1.0f - (f32)arc->time / (f32)arc->total);
        if (func_0038CAD0(&arc->time) != 0) {
            if (arc->flag == 0) {
                arc->flag = 1;
            }
            if (func_0038CAD0(&arc->life) != 0) {
                arc->owner = 0;
            }
        }
    }
}
/* localdecomp:end func_L05_0036BF28 */
