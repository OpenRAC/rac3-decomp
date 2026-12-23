#include "common.h"

/* declared by functions of L39_00550D48.c, which this file was cut from */
extern s32 func_L39_00551918(u8 *);

/* declared by functions of L39_00551918.c, which this file was cut from */
extern u8 D_L39_003C13E0[];

/* localdecomp:start func_L39_00551A38 */
#include "vu0.h"

typedef struct {
    f32 v[4][4];
    u32 color[4];
    f32 uv[8];
    u8 pad[0x20];
} Quad_00551A38;

extern u8 D_L39_003C13E0[];
extern u8 D_L39_004997E0[];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D2DA0(void *, void *, s32);

typedef struct Pt_00551A38 {
    vu0_v4 pos;
    u8 pad10[0x20];
} Pt_00551A38;

typedef union Buf_00551A38 {
    u8 b[8];
    u32 w[2];
    vu0_v4 v;
} Buf_00551A38;

/* Draws the shot's trail as two camera-facing ribbons, a narrow one and one three times wider,
   with colors graded along the length and alpha fading with the trail's timer. The alpha is
   halved for a local hero whose decoded byte is 0x1D or whose word at +0x1310 is set. */
void func_L39_00551A38(u8 *moby) {
    Quad_00551A38 core_quad;
    Quad_00551A38 glow_quad;
    u8 *shot = *(u8 **)(moby + 0x68);
    Pt_00551A38 *points;
    f32 fade;
    s32 c0, c1, c2, c3;
    s32 alpha;
    s32 i;
    f32 t;
    f32 inv;
    Buf_00551A38 cr;
    vu0_v4 side, to_camera, segment;

    if (*(s16 *)(shot + 0x30) < 2 || *(s16 *)(shot + 0x32) == 0) {
        return;
    }
    points = (Pt_00551A38 *)(D_L39_003C13E0 + shot[0x3A] * 0x12C0);
    func_003D93B0(&core_quad, 0xE, 1, 0x80);
    core_quad.uv[0] = 0.0f;
    core_quad.uv[2] = 0.0f;
    core_quad.uv[4] = 1.0f;
    core_quad.uv[6] = 1.0f;
    core_quad.uv[1] = 0.0f;
    core_quad.uv[3] = 1.0f;
    core_quad.uv[5] = 0.0f;
    core_quad.uv[7] = 1.0f;
    core_quad.uv[0] = core_quad.uv[2] = *(f32 *)(shot + 0x48) + core_quad.uv[0];
    core_quad.uv[4] = core_quad.uv[6] = *(f32 *)(shot + 0x48) + core_quad.uv[4];
    func_003D93B0(&glow_quad, 0xE, 1, 0x80);
    glow_quad.uv[0] = 0.0f;
    glow_quad.uv[2] = 0.0f;
    glow_quad.uv[4] = 1.0f;
    glow_quad.uv[6] = 1.0f;
    glow_quad.uv[1] = 0.0f;
    glow_quad.uv[3] = 1.0f;
    glow_quad.uv[5] = 0.0f;
    glow_quad.uv[7] = 1.0f;
    glow_quad.uv[0] = glow_quad.uv[2] = *(f32 *)(shot + 0x48) + glow_quad.uv[0];
    glow_quad.uv[4] = glow_quad.uv[6] = *(f32 *)(shot + 0x48) + glow_quad.uv[4];
    fade = (f32)*(s16 *)(shot + 0x32) * *(f32 *)(shot + 0x34);
    if ((*(u8 **)(shot + 0x3C))[0x1A14] != 0) {
        u8 *q = *(u8 **)(shot + 0x3C) + 0x19E4;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 j;
            u8 *d = cr.b;
            for (j = 0; j < 40; j += 5) {
                *d++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
            }
            a = cr.w[0] ^ (u32)q;
            cr.w[0] = a;
            cr.w[1] ^= a;
            r = cr.w[1];
        }
        if ((r ^ 0x1D) == 0 || *(s32 *)(*(u8 **)(shot + 0x3C) + 0x1310) != 0) {
            fade *= 0.5f;
        }
    }
    alpha = fade * 0.0f;
    c0 = (alpha << 24) | 0x804000;
    alpha = fade * 255.0f;
    c1 = (alpha << 24) | 0xFFFF00;
    alpha = fade * 0.0f;
    c2 = (alpha << 24) | 0xFF1010;
    alpha = fade * 128.0f;
    c3 = (alpha << 24) | 0x404000;
    core_quad.color[1] = c0;
    core_quad.color[0] = c0;
    glow_quad.color[1] = c2;
    glow_quad.color[0] = c2;

    vec_sub_ab(&to_camera, &points[0], *(u8 **)(shot + 0x3C) + 0x23A0);
    vec_sub_ab(&segment, &points[1], &points[0]);
    func_0038CE90(&cr.v, &segment, &to_camera);
    func_0038CF68(&side, &cr.v, points[0].pos.w);
    vec_add_ba(core_quad.v[0], &points[0], &side);
    vec_sub_ab(core_quad.v[1], &points[0], &side);
    func_0038CE20(&side, &side, 3.0f);
    vec_add_ba(glow_quad.v[0], &points[0], &side);
    vec_sub_ab(glow_quad.v[1], &points[0], &side);
    inv = 1.0f / (f32)*(s16 *)(shot + 0x30);
    for (i = 1; i < *(s16 *)(shot + 0x30); i++) {
        vec_sub_ab(&to_camera, &points[i], *(u8 **)(shot + 0x3C) + 0x23A0);
        vec_sub_ab(&segment, &points[i], &points[i - 1]);
        func_0038CE90(&cr.v, &segment, &to_camera);
        func_0038CF68(&side, &cr.v, points[i].pos.w);
        vec_add_ba(core_quad.v[2], &points[i], &side);
        vec_sub_ab(core_quad.v[3], &points[i], &side);
        func_0038CE20(&side, &side, 3.0f);
        t = (f32)i * inv;
        vec_add_ba(glow_quad.v[2], &points[i], &side);
        vec_sub_ab(glow_quad.v[3], &points[i], &side);
        core_quad.color[2] = core_quad.color[3] = func_0038DBD8(c0, c1, t);
        glow_quad.color[2] = glow_quad.color[3] = func_0038DBD8(c2, c3, t);
        func_003D2DA0(&core_quad, 0, 0);
        func_003D2DA0(&glow_quad, 0, 0);
        *(vu0_q *)core_quad.v[0] = *(vu0_q *)core_quad.v[2];
        *(vu0_q *)core_quad.v[1] = *(vu0_q *)core_quad.v[3];
        *(vu0_q *)glow_quad.v[0] = *(vu0_q *)glow_quad.v[2];
        *(vu0_q *)glow_quad.v[1] = *(vu0_q *)glow_quad.v[3];
        core_quad.color[0] = core_quad.color[1] = core_quad.color[2];
        glow_quad.color[0] = glow_quad.color[1] = glow_quad.color[2];
    }
}
/* localdecomp:end func_L39_00551A38 */
