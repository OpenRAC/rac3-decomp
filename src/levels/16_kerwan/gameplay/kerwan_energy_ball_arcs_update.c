#include "common.h"

/* localdecomp:start func_L16_003E7350 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xC];
    f32 f0C;
    vu0_v4 pos;
    s32 c20;
    s32 c24;
    s32 c28;
    s32 c2C;
    u8 pad30[0xB0 - 0x30];
} E_003E7C00;

extern E_003E7C00 D_002A3830[];

typedef struct {
    f32 f0;
    u8 pad4[0x14];
    f32 size;
    s32 first;
    u8 pad20[0x10];
    vu0_v4 drift;
} St_003E7C00;

extern s32 D_L16_001DF560;
__asm__(".extern D_L16_001DF560, 4");
extern s32 D_L16_001DF5A0;
__asm__(".extern D_L16_001DF5A0, 4");
extern f32 D_L16_001DF4F4; __asm__(".extern D_L16_001DF4F4, 4");
extern s32 D_L16_001DF4F8; __asm__(".extern D_L16_001DF4F8, 4");
extern s32 D_L16_001DF4FC; __asm__(".extern D_L16_001DF4FC, 4");
extern s32 D_L16_001DF500; __asm__(".extern D_L16_001DF500, 4");
extern s32 D_L16_001DF504; __asm__(".extern D_L16_001DF504, 4");
extern s32 D_L16_001DF508; __asm__(".extern D_L16_001DF508, 4");
extern f32 D_L16_001DF510; __asm__(".extern D_L16_001DF510, 4");
extern f32 D_L16_001DF514; __asm__(".extern D_L16_001DF514, 4");
extern f32 D_L16_001DF518; __asm__(".extern D_L16_001DF518, 4");
extern f32 D_L16_001DF51C; __asm__(".extern D_L16_001DF51C, 4");
extern f32 D_L16_001DF520; __asm__(".extern D_L16_001DF520, 4");
extern s32 D_L16_001DF524; __asm__(".extern D_L16_001DF524, 4");
extern f32 D_L16_001DF528; __asm__(".extern D_L16_001DF528, 4");
extern f32 D_L16_001DF52C; __asm__(".extern D_L16_001DF52C, 4");
extern f32 D_L16_001DF530; __asm__(".extern D_L16_001DF530, 4");
extern f32 D_L16_001DF534; __asm__(".extern D_L16_001DF534, 4");
extern f32 D_L16_001DF538; __asm__(".extern D_L16_001DF538, 4");
extern vu0_v4 D_001E98E0;

extern void func_L01_0040C7A0(void *, void *);
extern void func_L01_0040C8A0(void *, void *);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_003C4098(void *, void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern u8 *func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Sets a horizontal vector from a yaw and a radius, with z cleared. */
static __inline__ void polar_003E7350(vu0_v4 *out, f32 yaw, f32 radius) {
    out->x = func_0038D098(yaw) * radius;
    out->y = func_0038D0B0(yaw) * radius;
    out->z = 0.0f;
}

/* Updates the energy ball's 32 lightning arcs. In the shockwave state they form a ring of the
   ball's radius; otherwise they move with the ball and, when they expire or stretch too far,
   restrike from its surface, sometimes hitting nearby geometry with sparks. */
void func_L16_003E7350(u8 *ball, void *delta, s32 init) {
    St_003E7C00 *pvars = *(St_003E7C00 **)(ball + 0x68);
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 spark_velocity;
    vu0_v4 spark_end;
    s32 i, n, j, k, m, try_surface, respawn, fl;
    vu0_v4 *pp;
    vu0_v4 *src;
    f32 angle_a, angle_b, max_len_sq, dz;

    if (ball[0x20] == 2) {
        if (init) {
            for (i = 0; i < 32; i = n) {
                n = i + 1;
                func_L01_0040C7A0(&D_002A3830[pvars->first + i], &D_L16_001DF560);
                D_002A3830[pvars->first + i].f0C = func_0038DB48((f32)i * 3.1415927f * 2.0f * 0.03125f);
                D_002A3830[pvars->first + i].pos.w = func_0038DB48((f32)n * 3.1415927f * 2.0f * 0.03125f);
            }
        }
        for (j = 0; j < 32; j++) {
            angle_a = D_002A3830[pvars->first + j].f0C;
            angle_b = D_002A3830[pvars->first + j].pos.w;
            from.x = func_0038D098(angle_a) * pvars->size;
            from.y = func_0038D0B0(angle_a) * pvars->size;
            from.z = 0.0f;
            vec_add_ab(&D_002A3830[pvars->first + j], ball + 0x10, &from);
            from.x = func_0038D098(angle_b) * pvars->size;
            from.y = func_0038D0B0(angle_b) * pvars->size;
            from.z = 0.0f;
            vec_add_ab(&D_002A3830[pvars->first + j].pos, ball + 0x10, &from);
            D_002A3830[pvars->first + j].f0C = angle_a;
            D_002A3830[pvars->first + j].pos.w = angle_b;
        }
    } else {
        max_len_sq = D_L16_001DF4F4 * pvars->size;
        max_len_sq = max_len_sq * max_len_sq;
        for (i = 0; i < 32; i++) {
            respawn = 0;
            if (D_002A3830[pvars->first + i].f0C <= 0.0f) {
                vec_add_ab(&D_002A3830[pvars->first + i], &D_002A3830[pvars->first + i], delta);
                vec_add_ba(&D_002A3830[pvars->first + i].pos, &D_002A3830[pvars->first + i].pos, (u8 *)pvars + 0x30);
                if (max_len_sq < func_L01_0040E570(&D_002A3830[pvars->first + i], &D_002A3830[pvars->first + i].pos))
                    respawn = 1;
            } else {
                vec_add_ab(&D_002A3830[pvars->first + i], &D_002A3830[pvars->first + i], delta);
                vec_add_ba(&D_002A3830[pvars->first + i].pos, &D_002A3830[pvars->first + i].pos, delta);
                D_002A3830[pvars->first + i].f0C -= 1.0f;
                if (D_002A3830[pvars->first + i].f0C <= 0.0f)
                    respawn = 1;
            }
            if (init || respawn) {
                angle_b = func_00382538();
                angle_a = func_00382538();
                func_00382760(&from, pvars->size * 0.5f * pvars->f0, angle_b, angle_a);
                vec_add_ab(&from, &from, ball + 0x10);
                func_00382760(&to, D_L16_001DF4F4 * pvars->size * pvars->f0, angle_b, angle_a);
                vec_add_ab(&to, &to, &from);
                try_surface = func_00382468(D_L16_001DF508) == 0;
                if (try_surface && func_003D3CB0(&from, &to, 0, 0, 0)) {
                    *(vu0_v4 *)&D_002A3830[pvars->first + i] = from;
                    src = &D_001E98E0;
                    pp = &D_002A3830[pvars->first + i].pos;
                    *pp = *src;
                    D_002A3830[pvars->first + i].f0C = 0.0f;
                    func_L01_0040C7A0(&D_002A3830[pvars->first + i], &D_L16_001DF560);
                    for (k = 0; k < D_L16_001DF524; k++) {

                        angle_a = func_00382538();
                        angle_b = func_003824E0(D_L16_001DF528, D_L16_001DF52C);
                        polar_003E7350(&spark_velocity, angle_a, angle_b);
                        spark_velocity.z = func_003824E0(D_L16_001DF530, D_L16_001DF534);
                        spark_velocity.w = D_L16_001DF538;
                        dz = 0.086f;
                        spark_end = spark_velocity;
                        spark_end.z -= dz;
                        func_L01_00463378(&D_002A3830[pvars->first + i].pos, &spark_velocity, &spark_end,
                                          func_0038DBD8(0x80081620, 0x80102540, func_003824E0(0.0f, 1.0f)),
                                          func_0038DBD8(0x60081620, 0x60102540, func_003824E0(0.0f, 1.0f)),
                                          8, 0x1d, 6, 0x1003c);
                    }
                } else {
                    *(vu0_v4 *)&D_002A3830[pvars->first + i] = from;
                    func_003C4098(&D_002A3830[pvars->first + i].pos, &from, &to, func_003824E0(D_L16_001DF510, D_L16_001DF514) + (try_surface ? D_L16_001DF518 : 0.0f));
                    D_002A3830[pvars->first + i].f0C = func_003824E0(D_L16_001DF51C, D_L16_001DF520);
                    func_L01_0040C7A0(&D_002A3830[pvars->first + i], &D_L16_001DF5A0);
                }
                for (m = 0; m < 32; m++) {
                    if (pvars->size < 0.5f) {
                        D_002A3830[pvars->first + i].c20 = D_L16_001DF500;
                        D_002A3830[pvars->first + i].c24 = D_L16_001DF500;
                        D_002A3830[pvars->first + i].c24 &= 0xFFFFFF;
                        D_002A3830[pvars->first + i].c28 = D_L16_001DF504;
                        D_002A3830[pvars->first + i].c2C = D_L16_001DF504;
                        D_002A3830[pvars->first + i].c2C &= 0xFFFFFF;
                    } else {
                        D_002A3830[pvars->first + i].c20 = D_L16_001DF4F8;
                        D_002A3830[pvars->first + i].c24 = D_L16_001DF4F8;
                        D_002A3830[pvars->first + i].c24 &= 0xFFFFFF;
                        D_002A3830[pvars->first + i].c28 = D_L16_001DF4FC;
                        D_002A3830[pvars->first + i].c2C = D_L16_001DF4FC;
                        D_002A3830[pvars->first + i].c2C &= 0xFFFFFF;
                    }
                }
            }
        }
    }
    for (j = 0; j < 32; j++) {
        if (ball[0x20] == 2 || D_002A3830[pvars->first + j].f0C <= 0.0f)
            func_L01_0040C8A0(&D_002A3830[pvars->first + j], &D_L16_001DF560);
        else
            func_L01_0040C8A0(&D_002A3830[pvars->first + j], &D_L16_001DF5A0);
    }
}
/* localdecomp:end func_L16_003E7350 */

/* localdecomp:start func_L16_003E7C00 */
#include "vu0.h"

extern s32 D_L16_001DFC40;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 D_L16_001DF560;
__asm__(".extern D_L16_001DF560, 4");
extern s32 D_L16_001DF5A0;
__asm__(".extern D_L16_001DF5A0, 4");
extern s32 D_L16_001DF5F8;
__asm__(".extern D_L16_001DF5F8, 4");
extern s32 D_L16_001DF5F4;
__asm__(".extern D_L16_001DF5F4, 4");
extern f32 D_L16_001DF550;
__asm__(".extern D_L16_001DF550, 4");
extern s32 D_L16_001DF54C;
__asm__(".extern D_L16_001DF54C, 4");
extern f32 D_L16_001DF554;
__asm__(".extern D_L16_001DF554, 4");
extern f32 D_L16_001DF544;
__asm__(".extern D_L16_001DF544, 4");
extern f32 D_L16_001DF548;
__asm__(".extern D_L16_001DF548, 4");
extern s32 D_L16_001DF53C;
__asm__(".extern D_L16_001DF53C, 4");
extern s32 D_L16_001DF540;
__asm__(".extern D_L16_001DF540, 4");
extern void func_L01_0040C948(void *, void *);
extern long func_00389598(s32);
extern void func_0038D328(void *, void *);
extern void func_003D2DA0(void *, void *, s32);
extern void func_0038D2A0(void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} S_003E7C00;




/* Draw callback of the energy ball: the arcs and, in the shockwave state, three rotating quads;
   otherwise glows at the arc ends and a central glow. */
void func_L16_003E7C00(u8 *ball)
{
    St_003E7C00 *pvars;
    S_003E7C00 quad;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    E_003E7C00 *arc;
    s32 i;
    s32 j;
    s32 c;
    f32 f;

    pvars = *(St_003E7C00 **)(ball + 0x68);
    if (pvars == 0)
        return;
    if (ball[0x20] == 2) {
        for (i = 0; i < 32; i++)
            func_L01_0040C948(&D_002A3830[pvars->first + i], &D_L16_001DF560);
        quad.x78 = func_00389598(D_L16_001DF5F8);
        c = D_L16_001DF5F4;
        c = (c & 0xFFFFFF) | (ball[0x23] << 24);
        quad.x80 = 0xFF9000000260L;
        quad.x70 = 4;
        quad.x88 = ((long)0x80 << 32) | 0x48;
        quad.x50 = 0.0f;
        quad.x54 = 0.0f;
        quad.x58 = 0.0f;
        quad.x5C = 1.0f;
        quad.x60 = 1.0f;
        quad.x64 = 0.0f;
        quad.x68 = 1.0f;
        quad.x6C = 1.0f;
        quad.c4C = c;
        quad.c48 = c;
        quad.c44 = c;
        quad.c40 = c;
        qzero(&quad.m[0]);
        quad.m[0].x = -pvars->size;
        quad.m[0].y = -pvars->size;
        quad.m[0].w = 1.0f;
        qzero(&quad.m[1]);
        quad.m[1].x = pvars->size;
        quad.m[1].y = -pvars->size;
        quad.m[1].w = 1.0f;
        qzero(&quad.m[2]);
        quad.m[2].x = -pvars->size;
        quad.m[2].y = pvars->size;
        quad.m[2].w = 1.0f;
        qzero(&quad.m[3]);
        quad.m[3].x = pvars->size;
        quad.m[3].y = pvars->size;
        quad.m[3].w = 1.0f;

        qzero(&angles);
        angles.z = (f32)(D_L16_001DFC40 % 240) / 120.0f * 3.1415927f - 3.1415927f;
        func_0038D328(matrix, &angles);
        *(vu0_q *)&matrix[3] = *(vu0_q *)(ball + 0x10);
        func_003D2DA0(&quad, matrix, 1);

        qzero(&angles);
        angles.z = -((f32)(D_L16_001DFC40 % 240) / 120.0f * 3.1415927f - 3.1415927f);
        func_0038D328(matrix, &angles);
        *(vu0_q *)&matrix[3] = *(vu0_q *)(ball + 0x10);
        func_003D2DA0(&quad, matrix, 1);

        func_0038D2A0(matrix);
        *(vu0_q *)&matrix[3] = *(vu0_q *)(ball + 0x10);
        func_003D2DA0(&quad, matrix, 1);
    } else {
        for (j = 0; j < 32; j++) {
            arc = &D_002A3830[pvars->first + j];
            if (0.0f < arc->f0C) {
                func_L01_0040C948(arc, &D_L16_001DF5A0);
            } else {
                func_L01_0040C948(arc, &D_L16_001DF560);
                func_003D9508(&D_002A3830[pvars->first + j].pos, D_L16_001DF54C, func_0038DBD8(D_002A3830[pvars->first + j].c20, D_002A3830[pvars->first + j].c28, func_003824E0(0.0f, 1.0f)) | 0x60000000, 1, D_L16_001DF550 * func_003824E0(0.75f, 1.25f), D_L16_001DF554, func_003824E0(-3.1415927f, 3.1415927f));
            }
            func_003D9508(&D_002A3830[pvars->first + j], D_L16_001DF54C, func_0038DBD8(D_002A3830[pvars->first + j].c20, D_002A3830[pvars->first + j].c28, func_003824E0(0.0f, 1.0f)) | 0x60000000, 1, D_L16_001DF550 * func_003824E0(0.75f, 1.25f), D_L16_001DF554, func_003824E0(-3.1415927f, 3.1415927f));
        }
        f = func_003824E0(D_L16_001DF544, D_L16_001DF548);
        func_003D9508(ball + 0x10, D_L16_001DF53C, D_L16_001DF540, 1, pvars->size * pvars->f0 + f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L16_003E7C00 */
