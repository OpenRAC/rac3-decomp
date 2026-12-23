#include "common.h"

/* localdecomp:start func_L03_00395808 */
#include "vu0.h"
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    s32 i20;
    s32 i24;
    f32 f28;
    s32 i2C;
    f32 f30;
    f32 f34;
    u8 pad38[0x48 - 0x38];
    f32 f48;
    f32 f4C;
    u8 pad50[0x54 - 0x50];
    f32 f54;
    f32 f58;
    s32 i5C;
    u8 b60;
    u8 pad61;
    u8 b62;
    u8 b63;
    u8 b64;
    u8 pad65[0x70 - 0x65];
    s32 i70;
} S_00395808;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 b20; u8 pad21[0x47]; S_00395808 *p68; u8 pad6C[0xF0 - 0x6C]; f32 fF0; f32 fF4; f32 fF8; } A_00395808;
typedef struct { u8 pad0[0x48]; f32 f48; } P_00395808;
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern u8 D_001A30B0[];
extern s16 D_001A4DBC[];
extern u8 D_L03_001E9220[];
extern s32 *D_L03_0021D8C0[];
__asm__(".extern D_L03_0021D8C0, 16");
extern void func_L03_00395BF0(void *);
extern void func_L03_00395CA8(void *);
extern void func_L03_003965E8(void *);
extern void func_L03_00396320(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L03_00433C70(void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_00404808(void *, void *);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern void func_L03_004657D0(s32, s32, void *, void *, s32, f32);
extern void func_0038CE20(void *, void *, f32);

/* Update of a moving beam emitter: aims at its target moby and fires or draws its beam, then
   moves itself along a spline or towards a cuboid, either looping or easing back and forth. */
void func_L03_00395808(void *moby_arg) {
    A_00395808 *moby = moby_arg;
    S_00395808 *pvars = moby->p68;
    vu0_v4 offset;
    int linked;
    f32 progress;
    func_L03_00395BF0(moby);
    if (moby->b20 != 1) return;
    if (pvars->i20 != -1) {
        u8 *target;
        int idx = pvars->i70;
        u8 *e;
        if (idx == -1 || (e = D_001A30B0 + (idx << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
            pvars->i70 = func_003A52A0(0, 4, moby);
        }
        target = D_L03_001DF99C + (pvars->i20 << 8);
        if (target != 0) {
            vec_sub_ba(&offset, target + 0x10, &moby->pos);
            moby->fF8 = func_0038D160(*(f32 *)(target + 0x10) - moby->pos.x, *(f32 *)(target + 0x14) - moby->pos.y);
            moby->fF4 = -func_0038D160(func_0038CF38(&moby->pos, target + 0x10), *(f32 *)(target + 0x18) - moby->pos.z);
            if (pvars->b63 == 0) {
                if (pvars->b62 != 0) {
                    pvars->f30 = func_0038DAB8(pvars->f30, pvars->f34 * 0.017453292f * 0.020000001f);
                    pvars->f58 = pvars->f58 + 0.11f;
                    if (pvars->f58 >= 1.0f) pvars->f58 = pvars->f58 - 1.0f;
                    if (func_L03_00433C70(moby, &moby->pos, target + 0x10, 1, pvars->f54, 1.0f, 0, 1, 0) != 0 && D_001A4DBC[0] == 0) {
                        func_L03_00396320(D_L03_001E9220);
                    }
                    func_L01_00404808(func_L03_00395CA8, moby);
                }
            } else if (pvars->b63 == 1) {
                pvars->f58 = pvars->f58 + 0.1f;
                if (pvars->f58 >= 1.0f) pvars->f58 = pvars->f58 - 1.0f;
                if (pvars->b62 != 0) func_L01_00404808(func_L03_003965E8, moby);
            }
        }
    }
    linked = 0;
    if (pvars->i24 != -1) {
        u8 *m = D_L03_001DF99C + (pvars->i24 << 8);
        if (m != 0 && *(s16 *)(m + 0xAA) == 0x18C0) {
            linked = 1;
            pvars->f48 = (*(P_00395808 **)(m + 0x68))->f48 + pvars->f28;
        }
    }
    if (linked == 0) pvars->f48 = pvars->f48 + pvars->f4C * 1.2f;
    if (pvars->b60 != 0) {
        if (pvars->f48 > 1.0f) pvars->f48 = pvars->f48 - 1.0f;
        progress = pvars->f48;
    } else {
        if (pvars->f48 > 2.0f) pvars->f48 = pvars->f48 - 2.0f;
        progress = (1.0f - func_0038D098(func_0038DB48(pvars->f48 * 3.1415927f))) * 0.5f;
    }
    if (pvars->i5C != -1) {
        if (pvars->b64 != 0) progress = 1.0f - progress;
        func_L03_004657D0(pvars->i5C, pvars->b60, &moby->pos, &moby->fF0, 1, progress * (f32)*D_L03_0021D8C0[pvars->i5C]);
    } else if (pvars->i2C != -1) {
        func_0038CE20(&offset, &pvars->v10, progress);
        vec_add_ab(&moby->pos, &pvars->v0, &offset);
    }
}
/* localdecomp:end func_L03_00395808 */

/* localdecomp:start func_L03_00395BF0 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 v10; u8 pad20[0x48]; u8 *p68; } A_00395BF0;
typedef struct { vu0_v4 v0; vu0_v4 v10; u8 pad20[0xC]; s32 i2C; u8 pad30[8]; f32 f38; u8 pad3C[4]; s32 i40; f32 f44; u8 pad48[4]; f32 f4C; s32 i50; u8 pad54[4]; s32 f58; } P_00395BF0;
typedef struct { u8 b[0x80]; } E_00395BF0;
extern E_00395BF0 *D_L03_001DFA80;
extern void func_L01_004450F0(void *, s32, s32);
/* On the first frame stores the start position, the offset to the end cuboid, the twist per
   segment and the movement speed. */
void func_L03_00395BF0(void *moby_arg) {
    A_00395BF0 *moby = moby_arg;
    P_00395BF0 *pvars;
    if (*(u8 *)((u8 *)moby_arg + 0x20) == 0) {
        pvars = (P_00395BF0 *)moby->p68;
        pvars->f58 = 0;
        pvars->v0 = *(vu0_v4 *)&moby->v10;
        if (pvars->i2C != -1) {
            vec_sub_ba(&pvars->v10, D_L03_001DFA80[pvars->i2C].b + 0x30, &moby->v10);
        }
        pvars->f44 = pvars->f38 / (f32)pvars->i40 * 0.017453292f;
        pvars->f4C = 1.0f / (f32)pvars->i50;
        func_L01_004450F0(moby_arg, 1, -1);
    }
}
/* localdecomp:end func_L03_00395BF0 */

/* localdecomp:start func_L03_00395CA8 */
typedef struct { u8 pad0[0x30]; f32 f30; u8 pad34[8]; s32 i3C; } P_00395CA8;
extern void func_L03_00396190(void *, f32);
extern void func_L03_00395D60(void *, f32);
/* Draws the beam: a straight core and pvars+0x3C twisted strands spaced evenly around it. */
void func_L03_00395CA8(void *moby) {
    P_00395CA8 *pvars;
    s32 i;
    f32 angle;
    f32 angle_step;
    pvars = *(P_00395CA8 **)((u8 *)moby + 0x68);
    i = 0;
    func_L03_00396190(moby, 0.15f);
    angle_step = 6.2831855f / (f32)pvars->i3C;
    angle = pvars->f30;
    for (; i < pvars->i3C; i++) {
        func_L03_00395D60(moby, angle);
        angle = func_0038DAB8(angle, angle_step);
    }
}
/* localdecomp:end func_L03_00395CA8 */

/* localdecomp:start func_L03_00395D60 */
/* localdecomp:start func_L03_00395D60 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    s32 color[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} Q_00395D60;
typedef struct { u8 pad0[0x20]; s32 i20; u8 pad24[0x40 - 0x24]; s32 i40; f32 f44; } S_00395D60;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_00395D60 *p68; u8 pad6C[0xC0 - 0x6C]; u8 mtx[0x40]; } A_00395D60;
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern u8 D_L03_001E2840[];
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);

/* Draws one twisted strand from the moby to its target as a chain of textured quads, starting at
   the given angle: a white layer and a wider green one. */
void func_L03_00395D60(void *moby_arg, f32 angle) {
    A_00395D60 *moby = moby_arg;
    S_00395D60 *pvars = moby->p68;
    u8 *target = D_L03_001DF99C + (pvars->i20 << 8);
    if (target != 0) {
        f32 ang = angle;
        vu0_v4 edges[4];
        vu0_v4 to_target;
        vu0_v4 point;
        vu0_v4 twist;
        vu0_v4 side;
        vu0_v4 wobble;
        Q_00395D60 quad;
        f32 t_step = 1.0f / (f32)pvars->i40;
        f32 t = 0.0f;
        f32 scroll = func_003824E0(0.0f, 1.0f);
        f32 glow_scroll = func_003824E0(0.0f, 1.0f);
        int i;
        vec_sub_ab(&to_target, target + 0x10, &moby->pos);
        for (i = 0; i <= pvars->i40; i++) {
            int k;
            if (t == 0.0f) {
                point = moby->pos;
            } else if (t == 1.0f) {
                point = *(vu0_v4 *)(target + 0x10);
            } else {
                func_0038CE20(&point, &to_target, t);
                vec_add_ba(&point, &moby->pos, &point);
            }
            {
                f32 sy = func_0038D098(ang);
                f32 cz = func_0038D0B0(ang);
                *(vu0_q *)&twist = 0;
                twist.y = sy * 0.3f;
                twist.z = cz * 0.3f;
            }
            func_0038D000(&twist, &twist, moby->mtx);
            func_0038CE90(&side, &to_target, D_L03_001E2840);
            func_0038CF68(&side, &side, 0.1f);
            vec_add_ab(&point, &point, &twist);
            vec_add_ba(&edges[0], &point, &side);
            vec_sub_ab(&edges[1], &point, &side);
            func_0038CF68(&wobble, &side, func_003824E0(-0.1f, 0.1f));
            vec_add_ba(&edges[0], &edges[0], &wobble);
            vec_add_ab(&edges[1], &edges[1], &wobble);
            if (i != 0) {
                f32 u;
                quad.x78 = func_00389598(0x17);
                quad.x80 = 0xFF9000000260L;
                quad.x88 = 0x8000000048L;
                quad.v[0] = edges[2];
                quad.v[1] = edges[3];
                quad.v[2] = edges[0];
                quad.v[3] = edges[1];
                quad.x70 = 0;
                quad.color[3] = 0x7FFFFFFF;
                quad.color[2] = 0x7FFFFFFF;
                quad.color[1] = 0x7FFFFFFF;
                quad.color[0] = 0x7FFFFFFF;
                quad.uv[0][0] = scroll;
                quad.uv[1][0] = scroll;
                quad.uv[0][1] = 0.0f;
                quad.uv[1][1] = 1.0f;
                quad.uv[2][0] = scroll + 1.0f;
                quad.uv[3][0] = scroll + 1.0f;
                quad.uv[2][1] = 0.0f;
                quad.uv[3][1] = 1.0f;
                func_003D2DA0(&quad, 0, 0);
                func_0038CE20(&side, &side, 4.0f);
                vec_add_ba(&quad.v[0], &quad.v[0], &side);
                vec_sub_ba(&quad.v[1], &quad.v[1], &side);
                vec_add_ab(&quad.v[2], &quad.v[2], &side);
                vec_sub_ab(&quad.v[3], &quad.v[3], &side);
                u = glow_scroll + 0.3f;
                quad.uv[1][0] = glow_scroll;
                quad.uv[0][0] = glow_scroll;
                quad.color[3] = 0x4010FF10;
                quad.color[2] = 0x4010FF10;
                quad.color[1] = 0x4010FF10;
                quad.color[0] = 0x4010FF10;
                quad.uv[2][0] = u;
                quad.uv[3][0] = u;
                glow_scroll = u;
                if (u >= 1.0f) glow_scroll = u - 1.0f;
                func_003D2DA0(&quad, 0, 0);
            }
            ang = func_0038DAB8(ang, pvars->f44);
            t += t_step;
            for (k = 2; k < 4; k++) edges[k] = edges[k - 2];
        }
    }
}
/* localdecomp:end func_L03_00395D60 */
/* localdecomp:end func_L03_00395D60 */

/* localdecomp:start func_L03_00396190 */
typedef struct {
    vu0_v4 v[4];
    s32 color[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} Q_00396190;
typedef struct { u8 pad0[0x20]; s32 i20; u8 pad24[0x58 - 0x24]; f32 f58; u8 pad5C[0x61 - 0x5C]; u8 b61; } S_00396190;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_00396190 *p68; } A_00396190;
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern u8 D_L03_001E2840[];
extern f32 D_001DE2E0_sda;
__asm__(".extern D_001DE2E0_sda, 4");
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, s32, s32);

/* Draws a straight scrolling beam quad of half-width r from the moby to its target. */
void func_L03_00396190(void *moby_arg, f32 half_width) {
    A_00396190 *moby = moby_arg;
    S_00396190 *pvars = moby->p68;
    u8 *target = D_L03_001DF99C + (pvars->i20 << 8);
    vu0_v4 to_target;
    vu0_v4 side;
    Q_00396190 quad;
    vu0_q c;
    if (target != 0) {
        vec_sub_ba(&to_target, target + 0x10, &moby->pos);
        func_0038CE90(&side, &to_target, D_L03_001E2840);
        func_0038CF68(&side, &side, half_width);
        quad.x78 = func_00389598(pvars->b61 + 0x64);
        quad.x80 = 0xFF9000000260L;
        quad.x88 = 0x6000000062L;
        quad.x70 = 0;
        quad.color[3] = 0x60408040;
        quad.color[2] = 0x60408040;
        quad.color[1] = 0x60408040;
        quad.color[0] = 0x60408040;
        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(moby->pos));
        vec_add_ab(&quad.v[0], &moby->pos, &side);
        {
            vu0_q qd, qr;
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(side));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(c), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(quad.v[1]) : "j"(qr));
        }
        vec_add_ba(&quad.v[2], target + 0x10, &side);
        vec_sub_ab(&quad.v[3], target + 0x10, &side);
        quad.uv[0][0] = -D_001DE2E0_sda + pvars->f58;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = -D_001DE2E0_sda + pvars->f58;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = pvars->f58 + D_001DE2E0_sda;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = pvars->f58 + D_001DE2E0_sda;
        quad.uv[3][1] = 1.0f;
        func_003D2DA0(&quad, 0, 0);
    }
}
/* localdecomp:end func_L03_00396190 */

/* localdecomp:start func_L03_00396320 */
typedef struct { u8 pad0[2]; u8 b2; u8 pad1[5]; u8 b8; } S_00396320;
typedef struct { u8 pad[0x164]; u8 *p; } G_00396320;
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
__asm__(".extern D_L03_001D66B0, 16");
extern u8 D_L03_001D66B0;
extern G_00396320 D_L03_0021F298;
static __inline__ f32 size_00396320(f32 x)
{
    return x * 210000.0f;
}
/* Spawns the particles where the beam hits: two flashes and twenty pairs of sparks. */
void func_L03_00396320(void *position) {
    f32 velocity[4];
    f32 t;
    s32 frame = 0;
    s32 i;
    S_00396320 *particle;
    particle = (S_00396320 *)func_L01_0046FB40(position, &D_L03_001D66B0, 15, 0xFFFFFF, 1, 127, 127, size_00396320(4.0f), size_00396320(2.0f), 0.0f, 0);
    if (particle) {
        particle->b2 = *D_L03_0021F298.p;
        frame = particle->b8 + 0x20;
    }
    particle = (S_00396320 *)func_L01_0046FB40(position, &D_L03_001D66B0, 15, 0x40FF40, 1, 64, 32, size_00396320(6.0f), size_00396320(6.0f), 0.0f, 0);
    if (particle) {
        particle->b2 = *D_L03_0021F298.p;
        particle->b8 = frame;
    }
    for (i = 0; i < 20; i++) {
        s32 n;
        f32 a, b, u;
        u = (func_003824E0(-1.0f, 1.0f) + 4.0f) * 0.020000001f;
        a = func_00382538();
        b = func_00382538();
        func_00382760(velocity, u, a, b);
        n = func_00382498(-10, 10) + 30;
        t = func_003824E0(-0.4f, 0.4f) + 0.8f;
        particle = (S_00396320 *)func_L01_0046FB40(position, velocity, n, 0x40FF40, func_00382468(2) ? -1 : 1, 64, 32, size_00396320(t), size_00396320(t), 0.00392f, 0);
        if (particle) {
            particle->b2 = *D_L03_0021F298.p;
            frame = particle->b8 + 0x20;
        }
        particle = (S_00396320 *)func_L01_0046FB40(position, velocity, n, 0xF7F7F7, func_00382468(2) ? -1 : 1, 48, 48, size_00396320(t * 0.6f), size_00396320(t * 0.6f), 0.00392f, 0);
        if (particle) {
            particle->b2 = *D_L03_0021F298.p;
            particle->b8 = frame;
        }
    }
}
/* localdecomp:end func_L03_00396320 */

/* localdecomp:start func_L03_003965E8 */
#include "vu0.h"
typedef struct { u8 pad0[0x20]; s32 i20; u8 pad24[0x58 - 0x24]; f32 f58; } S_003965E8;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_003965E8 *p68; } A_003965E8;
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(f32 *v, f32 r);
extern void func_L01_00409658(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);

/* Draws the other beam style: a jagged eight-point strip from the moby to its target. */
void func_L03_003965E8(void *moby_arg) {
    A_003965E8 *moby = moby_arg;
    S_003965E8 *pvars = moby->p68;
    vu0_v4 point;
    vu0_v4 step;
    f32 points[24][4];
    int i;
    vec_sub_ba(&step, D_L03_001DF99C + (pvars->i20 << 8) + 0x10, &moby->pos);
    func_0038CE20(&step, &step, 0.14285715f);
    point = moby->pos;
    for (i = 0; i < 8; i++) {
        *(vu0_v4 *)points[i] = point;
        if (i != 0 && i != 7) {
            func_003C4C18(points[i], 0.5f);
        }
        points[i][3] = 0.15f;
        vec_add_ab(&point, &point, &step);
    }
    func_L01_00409658(points, 0.15f, 8.0f, pvars->f58, 0x17, 0x17, 9, -1, 0x60600000, 0);
}
/* localdecomp:end func_L03_003965E8 */
