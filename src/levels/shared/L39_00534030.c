#include "common.h"

/* localdecomp:start func_L39_00534030 */
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} UV_00534030;
typedef struct {
    vu0_v4 p[4];
    s32 c[4];
    UV_00534030 uv[4];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_00534030;
typedef struct {
    vu0_v4 pos;
    u8 pad[0x450];
} C_00534030;
__asm__(".extern D_L39_0024AD50, 4");
extern f32 D_L39_0024AD50;
/* no size hint: retail reaches it through lui (Ps2EeAs expands the unsized small-data load) */
extern s32 D_L39_00241118;
extern C_00534030 D_L39_0024DE80[];
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws one short-lived flare streak on the projectile moby: a textured quad along its velocity
   (random length 4 to 4.5), turned to face the current view's camera (random half-width 0.45 to
   0.7). */
void func_L39_00534030(u8 *moby) {
    vu0_v4 axes[4];
    Q_00534030 quad;
    vu0_v4 offset;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 half_width;
    f32 length;
    s32 i;

    half_width = func_L39_005B4410(0.45f, 0.7f);
    length = func_L39_005B4410(4.0f, 4.5f);
    func_0038CF68(&axes[0], pvars, 1.0f);
    vec_sub_ba(&axes[1], &D_L39_0024DE80[D_L39_00241118].pos, moby + 0x10);
    func_0038CE90(&axes[2], &axes[1], &axes[0]);
    func_0038CF68(&axes[2], &axes[2], half_width);
    func_0038CF68(&axes[0], &axes[0], length);
    axes[0].w = 0.0f;
    axes[1].w = 0.0f;
    axes[2].w = 0.0f;
    func_003D93B0(&quad, 0x3F, 0, 0x80);
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.p[i]);
        quad.p[i].x = i < 2 ? 0.0f : 1.0f;
        quad.p[i].y = 0.0f;
        quad.p[i].z = (i & 1) ? 1.0f : -1.0f;
        quad.p[i].w = 1.0f;
        quad.c[i] = 0x7FFFFFFF;
    }
    func_0038CF68(&offset, pvars, D_L39_0024AD50);
    vec_add_ba(&axes[3], &offset, moby + 0x10);
    axes[3].w = 1.0f;
    func_003D2DA0(&quad, axes, 0);
}
/* localdecomp:end func_L39_00534030 */

/* localdecomp:start func_L39_00534220 */
typedef struct S_00534220 {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[0xC];
    s32 f20;
    f32 f24;
} S_00534220;
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern f32 D_L39_0024AD54 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AD54, 4");
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern s32 func_L39_005BE900(f32, void *, s32);
extern f32 func_L39_005B44C8(void);
extern f32 func_0038CEA8(S_00534220 *);

/* Draw callback for a flying projectile: spins a phase angle by one degree and stacks several
   billboards on the moby, more of them when there is a single local player and the sphere is in
   view. When +0x20 of the pvars is set, adds up the speed each draw and, past D_L39_0024AD54,
   also draws the flare streak. Does nothing for a removed moby. */
void func_L39_00534220(u8 *moby) {
    S_00534220 *pvars;
    u8 *pos;
    f32 sphere[4];

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return;
    }
    pos = moby + 0x10;
    pvars = *(S_00534220 **)(moby + 0x68);
    pvars->f10 = func_0038DAB8(pvars->f10, 0.017453292f);
    *(vu0_q *)sphere = *(vu0_q *)pos;
    sphere[3] = 0.5f;
    if (*D_L39_00241120 == 1 && func_L39_005BE900(12.0f, sphere, 0) != -1) {
        func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, func_0038DAB8(-pvars->f10 * 1.5f, 0.0f));
        func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, pvars->f10 * 0.5f);
        func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, func_0038DAB8(pvars->f10 * 2.5f, 0.0f));
        func_003D9508(pos, 0x31, 0x10007FFF, 1, 0.5f, 0.08f, pvars->f10 * 0.5f);
        func_003D9508(pos, 0x31, 0x10007FFF, 1, 0.5f, 0.08f, pvars->f10 * -0.5f);
        func_003D9508(pos, 0x2F, 0x507F7F7F, 1, 0.2f, 0.08f, func_L39_005B44C8());
        if (pvars->f20 != 0) {
            pvars->f24 += func_0038CEA8(pvars);
            if (D_L39_0024AD54 < pvars->f24) {
                func_L39_00534030(moby);
            }
        }
        return;
    }
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, func_0038DAB8(-pvars->f10 * 1.5f, 0.0f));
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, pvars->f10 * 0.5f);
    if (pvars->f20 != 0) {
        pvars->f24 += func_0038CEA8(pvars);
        if (D_L39_0024AD54 < pvars->f24) {
            func_L39_00534030(moby);
        }
    }
}
/* localdecomp:end func_L39_00534220 */

/* localdecomp:start func_L39_00534530 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00534530;
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern s32 func_0019D510(void);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern s32 func_L39_005B4398(s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *func_L39_005C7B40(void *, void *, u32, s32, s32, s32, s32, s32, f32, s32);
extern u8 D_L39_00296818[];
extern u8 *D_L39_002968EC[];

/* Lays the spark trail of a projectile: spawns 10 sprite particles from the previous position
   (prev_pos) toward the current one (cur_pos), drifting along the firing player's vector at
   +0x250, then one shrinking particle thrown back against the velocity. Does nothing for a
   removed moby. */
void func_L39_00534530(void *moby_ptr, void *cur_pos, void *prev_pos) {
    u8 *moby = moby_ptr;
    V4_00534530 cur = *(V4_00534530 *)cur_pos;
    V4_00534530 prev = *(V4_00534530 *)prev_pos;
    V4_00534530 vel;
    V4_00534530 pos;
    V4_00534530 step;
    V4_00534530 spot;
    u8 *pvars;
    u8 *player;
    f32 speed_length;
    f32 size;
    s32 i;
    u32 colour;
    u8 *e;
    u8 *g;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    size = 63000.004f;
    player = *(u8 **)(pvars + 0x28);
    speed_length = func_0038CEA8((S_00534220 *)pvars);
    pos = prev;
    {
        vu0_q qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(cur));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(prev));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qa));
    }
    func_0038CF68(&step, &step, speed_length / (f32)(s32)(speed_length / 0.1f));
    g = D_L39_00296818;
    for (i = 9; i >= 0; i--) {
        s32 life;
        s32 n;
        s32 alpha;
        u32 c;
        u8 *r;

        life = func_L39_005B4468(1.0f, 3.0f);
        func_0038CE20(&vel, player + 0x250, -(func_L39_005B4410(0.1f, 0.3f) * 0.020000001f));
        n = func_L39_005B43C8(6, 12);
        if (func_0019D510() & 2) {
            alpha = 0x40;
            c = 0x306FFF;
        } else {
            c = 0x2020FF;
            alpha = 0x60;
        }
        r = func_L01_004713C8(&pos, &vel, (n * 5 + 2) / 6, c, life, alpha, 0, size, size * 0.05f, 0.0f, 0);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        }
        if (r != 0) {
            if (func_L39_005B4398(2)) {
                r[2] = (*(u8 **)(g + 0x184))[4];
            } else {
                r[2] = (*(u8 **)(g + 0x184))[5];
            }
            if (alpha == 0x40) {
                r[3] = 0x48;
            } else {
                r[3] = 0x44;
            }
        }
    }
    func_0038CE20(&spot, pvars, -0.040000003f);
    colour = 0x7F80DFFF;
    func_003C4C18(&spot, 0.120000005f);
    spot.z += 0.060000002f;
    if (func_L39_005B4398(2)) {
        colour = 0x7F407FFF;
    }
    e = func_L39_005C7B40(moby + 0x10, &spot, colour, 0xFF, func_L39_005B43C8(8, 17), 0, -1, -1, 94500.0f, 0);
    if (e != 0) {
        *(f32 *)(e + 0x2C) = 0.0024f;
        e[2] = D_L39_002968EC[0][0];
    }
}
/* localdecomp:end func_L39_00534530 */

/* localdecomp:start func_L39_00534880 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00534880;
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern s32 func_0019D510(void);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_L39_005B4398(s32);
extern void func_003C4C18(void *, f32);
extern u8 *func_L39_005C7B40(void *, void *, u32, s32, s32, s32, s32, s32, f32, s32);
extern u8 D_L39_00296818[];
extern u8 *D_L39_002968EC[];

/* The other spark trail of the same projectile, used when its pvars word +0x20 is set (probably
   the upgraded shot): ember particles spaced about 0.1 apart from the previous position
   (prev_pos) to the current one (cur_pos), then one shrinking particle. Does nothing for a
   removed moby. */
void func_L39_00534880(void *moby_ptr, void *cur_pos, void *prev_pos) {
    u8 *moby = moby_ptr;
    V4_00534880 cur = *(V4_00534880 *)cur_pos;
    V4_00534880 prev = *(V4_00534880 *)prev_pos;
    V4_00534880 vel;
    V4_00534880 pos;
    V4_00534880 step;
    V4_00534880 v;
    u8 *pvars;
    u8 *player;
    u8 *g;
    u8 *r;
    u8 *q;
    f32 speed_length;
    f32 speed;
    s32 count;
    s32 i;
    s32 spin;
    s32 life;
    s32 alpha;
    s32 rgb;
    u32 colour;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    player = *(u8 **)(pvars + 0x28);
    speed_length = func_0038CEA8((S_00534220 *)pvars);
    count = (s32)(speed_length / 0.1f);
    pos = prev;
    vec_sub_ab(&step, &cur, &prev);
    func_0038CF68(&step, &step, speed_length / (f32)count);
    for (i = 0; i < count; i++) {
        g = D_L39_00296818;
        spin = (s32)func_L39_005B4468(1.0f, 3.0f);
        speed = func_L39_005B4410(0.1f, 0.3f) * 0.0200000014f;
        func_0038CE20(&vel, player + 0x250, -speed);
        life = func_L39_005B43C8(3, 6);
        if (func_0019D510() & 2) {
            alpha = 0x40;
            rgb = 0x407FFF;
        } else {
            alpha = 0x60;
            rgb = 0x4040FF;
        }
        r = func_L01_0046A610(&pos, &vel, (life * 5 + 2) / 6, alpha, rgb, spin, 42000.0f, 1000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (r != 0) {
            if (func_L39_005B4398(2)) {
                r[2] = (*(u8 **)(g + 0x184))[4];
            } else {
                r[2] = (*(u8 **)(g + 0x184))[5];
            }
            r[3] = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
    func_0038CE20(&v, pvars, -0.0400000028f);
    func_003C4C18(&v, 0.120000005f);
    v.z += 0.0600000024f;
    colour = func_L39_005B4398(2) ? 0x7F407FFF : 0x7F80DFFF;
    q = func_L39_005C7B40(moby + 0x10, &v, colour, 0xFF, func_L39_005B43C8(8, 0x11), 0, -1, -1, 94500.0f, 0);
    if (q != 0) {
        *(f32 *)(q + 0x2C) = 0.0024f;
        q[2] = *D_L39_002968EC[0];
    }
}
/* localdecomp:end func_L39_00534880 */
