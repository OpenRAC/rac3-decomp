#include "common.h"
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
} S_34A460b;
typedef struct {
    u8 pad0[0x68];
    S_34A460b *p68;
} S_34A460;

/* localdecomp:start func_L04_00355740 */
#include "vu0.h"

typedef struct { f32 u, v; } UV_355740;
typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    UV_355740 uv[4];
    long x70, x78, x80, x88;
} Q_355740;

extern void func_L01_0040D198(u8 *);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern vu0_v4 D_L04_001E27C0;

/* Draws an energy bolt's streak: a scrolling quad behind the head, two colored quads with the
   given colors, a narrower one trailing and a glow billboard. The streak is at most 4 units
   long. The first parameter is not used. */
void func_L04_00355740(void *unused, u32 color_head, u32 color_tail, u8 *moby) {
    Q_355740 quad;
    vu0_v4 back;
    vu0_v4 from_camera;
    vu0_v4 tail;
    vu0_v4 far_end;
    vu0_v4 side;
    u8 *pvars;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    func_L01_0040D198((u8 *)&quad);
    func_003D93B0(&quad, 0x2F, 0, 0x80);
    quad.col[1] = -1;
    quad.col[3] = 0x40FFFFFF;
    quad.col[2] = 0x40FFFFFF;
    quad.col[0] = -1;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= *(f32 *)(pvars + 0x28);
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    *(f32 *)(pvars + 0x28) += 0.1f;
    if (4.0f <= *(f32 *)(pvars + 0x28)) {
        *(f32 *)(pvars + 0x28) -= 4.0f;
    }
    func_0038CF68(&back, pvars, -0.17f);
    vec_add_ba(&back, moby + 0x10, &back);
    vec_sub_ab(&from_camera, moby + 0x10, &D_L04_001E27C0);
    if (pvars[0x34] != 0 && *(f32 *)(pvars + 0x38) < 4.0f) {
        func_0038CF68(&tail, pvars, -*(f32 *)(pvars + 0x38));
    } else {
        func_0038CF68(&tail, pvars, -4.0f);
    }
    vec_add_ba(&far_end, &back, &tail);
    func_0038CE90(&side, &from_camera, &tail);
    func_0038CF68(&side, &side, 0.1f);
    vec_add_ba(&quad.v[0], moby + 0x10, &side);
    vec_sub_ab(&quad.v[1], moby + 0x10, &side);
    vec_add_ba(&quad.v[2], &far_end, &side);
    vec_sub_ab(&quad.v[3], &far_end, &side);
    func_003D2DA0(&quad, 0, 0);
    quad.col[0] = quad.col[2];
    quad.col[1] = quad.col[3];
    quad.col[3] = 0x801010;
    quad.col[2] = 0x801010;
    *(vu0_q *)&quad.v[0] = *(vu0_q *)&quad.v[2];
    *(vu0_q *)&quad.v[1] = *(vu0_q *)&quad.v[3];
    vec_add_ba(&quad.v[2], &quad.v[2], &tail);
    vec_add_ab(&quad.v[3], &quad.v[3], &tail);
    func_003D2DA0(&quad, 0, 0);
    func_003D93B0(&quad, 0x29, 1, 0x80);
    quad.col[1] = color_head;
    quad.col[0] = color_head;
    quad.col[3] = color_tail;
    quad.col[2] = color_tail;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    func_0038CF68(&side, &side, 0.2f);
    vec_add_ab(&quad.v[0], moby + 0x10, &side);
    vec_sub_ab(&quad.v[1], moby + 0x10, &side);
    vec_add_ab(&far_end, moby + 0x10, &tail);
    vec_add_ba(&far_end, &far_end, &tail);
    vec_add_ab(&quad.v[2], &far_end, &side);
    vec_sub_ab(&quad.v[3], &far_end, &side);
    func_003D2DA0(&quad, 0, 0);
    quad.col[1] = color_head;
    quad.col[3] = color_tail;
    quad.col[0] = color_head;
    quad.col[2] = color_tail;
    func_0038CF68(&side, &side, 0.4f);
    func_0038CF68(&back, pvars, -0.1f);
    {
        vu0_q x, y, r;
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(back));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(back) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(r) : "m"(side));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(back));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(y) : "j"(y), "j"(r));
        __asm__("sqc2 %1, %0" : "=m"(quad.v[0]) : "j"(y));
    }
    vec_sub_ba(&quad.v[1], &back, &side);
    vec_add_ab(&far_end, &back, &tail);
    vec_add_ba(&far_end, &far_end, &tail);
    vec_add_ab(&quad.v[2], &far_end, &side);
    vec_sub_ab(&quad.v[3], &far_end, &side);
    func_003D2DA0(&quad, 0, 0);
    func_003D9508(moby + 0x10, 0x13, 0x60804020, 1, 0.3f, 0.08f, func_00382538());
}
/* localdecomp:end func_L04_00355740 */

/* localdecomp:start func_L04_00355BF8 */


extern s32 func_0038CB00(s32 *a0);
extern void func_L01_00404A10_00355BF8(void (*a0)(u8 *), S_34A460 *a1);
extern void func_L04_00355C60(u8 *o);
extern void func_003C2880(S_34A460 *a0);

/* Update of an explosion moby: counts its two timers down and queues the draw callback, and
   removes the moby when the first timer has run out. */
void func_L04_00355BF8(S_34A460 *moby) {
    S_34A460b *timers = moby->p68;
    if (func_0038CB00(&timers->w0) == 0) {
        func_0038CB00(&timers->w4);
        func_L01_00404A10_00355BF8(func_L04_00355C60, moby);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_00355BF8 */

/* localdecomp:start func_L04_00355C60 */
typedef struct {
    s16 h0, h2, h4;
    u8 pad6[2];
    f32 f8;
    f32 fC;
    u8 pad10[8];
    s32 w18;
    s32 w1C;
} S_355C60;
extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern void func_L04_00355DE0(void *, s32, f32, f32, f32, f32, f32, s32);
extern s16 D_L04_001CFEC0[];

/* Draw callback of an explosion: a full-screen white flash in its first two frames, and a screen
   distortion quad that grows during the first ten frames (and again for a few frames near the
   end of its life). */
void func_L04_00355C60(u8 *moby) {
    S_355C60 *pvars = *(S_355C60 **)(moby + 0x68);
    if (pvars->h2 - pvars->h0 < 2 && pvars->h4 != 0 && pvars->w1C != 0) {
        func_003A9440(0x42, 0x48);
        func_0038AF30(0, D_L04_001CFEC0[0xA9], 0, D_L04_001CFEC0[0xA8], (s32)0x80808080);
    }
    if (pvars->w18 != 0) {
        if (pvars->h2 - pvars->h0 < 10) {
            func_L04_00355DE0(moby + 0x10, 0x3B, pvars->f8 + (pvars->fC - pvars->f8) * ((f32)(pvars->h2 - pvars->h0) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(pvars->h0 - 0x2E) < 4) {
            func_L04_00355DE0(moby + 0x10, 0x3B, pvars->f8 + (pvars->fC - pvars->f8) * ((f32)(pvars->h0 - 0x2D) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}
/* localdecomp:end func_L04_00355C60 */

/* localdecomp:start func_L04_00355DE0 */
typedef struct { f32 u, v; } UV_355DE0;
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    UV_355DE0 uv[4];
    long x70, x78, x80, x88;
} Q_355DE0;
typedef struct { vu0_v4 pos; u8 p10[0x1C0]; vu0_v4 up; u8 p1E0[0x460 - 0x1E0]; } Cam_355DE0;

extern s32 D_L04_001D52F0;
extern Cam_355DE0 D_L04_001E2840[];
extern vu0_v4 D_L04_001D7AD0[4];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);
extern void func_00389478(void *, f32 *, f32 *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);

/* Draws a camera-facing quad whose texture coordinates are taken from where its corners (pulled
   in by 20% when shrink is set) land on screen, so it distorts what is behind it, then draws it
   again with the given texture. jitter randomly shifts the coordinates; unused is ignored. */
void func_L04_00355DE0(void *pos, s32 tex, f32 size, f32 lift, f32 roll, f32 unused, f32 jitter, s32 shrink) {
    Q_355DE0 q;
    vu0_v4 to_camera;
    vu0_v4 side_axis;
    vu0_v4 up_axis;
    vu0_v4 center;
    vu0_v4 offset;
    vu0_v4 spin;
    vu0_v4 corner;
    vu0_v4 w;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    Cam_355DE0 *cam;

    func_003D93B0(&q, tex, 1, 0x80);
    q.x88 = 0x800000004A;
    q.col[3] = 0x80808080;
    q.col[2] = 0x80808080;
    q.col[1] = 0x80808080;
    q.col[0] = 0x80808080;
    q.uv[0].u = 0.0f;
    q.uv[0].v = 0.0f;
    q.uv[1].u = 0.0f;
    q.uv[1].v = 1.0f;
    q.uv[2].u = 1.0f;
    q.uv[2].v = 0.0f;
    q.uv[3].u = 1.0f;
    q.uv[3].v = 1.0f;
    center = *(vu0_v4 *)pos;
    vec_sub_ba(&to_camera, &D_L04_001E2840[D_L04_001D52F0], &center);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    cam = &D_L04_001E2840[D_L04_001D52F0];
    func_0038CE90(&side_axis, &to_camera, &cam->up);
    func_0038CF68(&side_axis, &side_axis, 1.0f);
    func_0038CE90(&up_axis, &side_axis, &to_camera);
    if (roll != 0.0f) {
        *(vu0_q *)&offset = 0;
        offset.x = roll;
        func_0038D308(&spin, &offset);
        func_0038D5F0(&to_camera, &to_camera, &spin);
    }
    func_0038CE20(&offset, &to_camera, lift);
    vec_add_ab(&center, &center, &offset);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&q.v[i], &D_L04_001D7AD0[i], size);
        func_0038D028(&q.v[i], &q.v[i], &to_camera);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&q, 0, 0);
    if (shrink != 0) {
        spin = q.v[0];
        for (k = 1; k < 4; k++) {
            vec_add_ba(&spin, &spin, &q.v[k]);
        }
        func_0038CE20(&spin, &spin, 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ba(&corner, &q.v[j], &spin);
            func_0038CE20(&corner, &corner, 0.8f);
            vec_add_ab(&corner, &spin, &corner);
            func_00389478(&corner, &q.uv[j].u, &q.uv[j].v);
            if (func_00382468(1) == 0) {
                q.uv[j].u += func_003824E0(-jitter, jitter);
                q.uv[j].v += func_003824E0(-jitter, jitter);
            }
            if (1.0f < q.uv[j].u) {
                q.uv[j].u = 1.0f;
            } else if (q.uv[j].u < 0.0f) {
                q.uv[j].u = 0.0f;
            }
            if (1.0f < q.uv[j].v) {
                q.uv[j].v = 1.0f;
            } else if (q.uv[j].v < 0.0f) {
                q.uv[j].v = 0.0f;
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            func_00389478(&q.v[n], &q.uv[n].u, &q.uv[n].v);
            if (func_00382468(1) == 0) {
                q.uv[n].u += func_003824E0(-jitter, jitter);
                q.uv[n].v += func_003824E0(-jitter, jitter);
            }
            if (1.0f < q.uv[n].u) {
                q.uv[n].u = 1.0f;
            } else if (q.uv[n].u < 0.0f) {
                q.uv[n].u = 0.0f;
            }
            if (1.0f < q.uv[n].v) {
                q.uv[n].v = 1.0f;
            } else if (q.uv[n].v < 0.0f) {
                q.uv[n].v = 0.0f;
            }
        }
    }
    func_003D93B0(&q, -1, 1, 0x80);
    q.x88 = 0x8000000054;
    func_003A9440(0x47, 0x33001);
    func_003D2DA0(&q, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L04_00355DE0 */
