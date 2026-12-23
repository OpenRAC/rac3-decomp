#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/variants/levels/shared/render/arc_l05_ribbon_draw.h"
#include "vu0.h"

/* localdecomp:start func_L05_0036C2F0 */
typedef struct {
    vu0_v4 p[4];
    s32 c[4];
    f32 uv[4][2];
    unsigned long t70;
    unsigned long t78;
    unsigned long t80;
    unsigned long t88;
} ArcRibbonQuad;

extern s32 rand_int(s32, s32);
extern long fx_tex0(s32);
extern void curve_extrapolate_last(vu0_v4 *, s32);
extern void fx_quad_init(ArcRibbonQuad *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
extern vu0_v4 view_position;

/* Draws a lightning ribbon through n points in two layers, a narrow one and a wide one tinted a
   random color. a1 is the blend strength; a0 is unused. */
void arc_l05_ribbon_draw(s32 a0, s32 blend, vu0_v4 *points, s32 count) {
    ArcRibbonQuad core;
    ArcRibbonQuad glow;
    vu0_v4 basis[4];
    vu0_v4 core_half;
    vu0_v4 glow_half;
    s32 colour;
    s32 r;
    s32 i;
    f32 u0;
    f32 u1;

    r = rand_int(0, 0xFF);
    colour = 0x80000000 | (r << 16) | (rand_int(0, 0xFF) << 8);
    core.t78 = fx_tex0(0x2B);
    core.t88 = ((unsigned long)blend << 32) | 0x68;
    core.t80 = 0xFF9000000260;
    core.c[1] = 0x7FFFFFFF;
    core.c[0] = 0x7FFFFFFF;
    core.t70 = 0;
    glow.t78 = fx_tex0(0x2B);
    glow.t70 = 0;
    glow.t80 = 0xFF9000000260;
    glow.t88 = ((unsigned long)(blend / 3) << 32) | 0x68;
    core.c[1] = colour;
    glow.c[0] = colour;
    *(vu0_q *)&core_half = 0;
    *(vu0_q *)&glow_half = 0;
    core_half.z = 0.04f;
    core_half.w = 1.0f;
    glow_half.z = 0.16f;
    glow_half.w = 1.0f;
    curve_extrapolate_last(points, count);
    fx_quad_init(&core);
    fx_quad_init(&glow);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 0.33f;
    glow.uv[3][1] = 1.0f;
    vec_sub_ab(&basis[0], &points[1], &points[0]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ab(&basis[1], &view_position, &points[0]);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    basis[3] = points[0];
    core.p[0] = core_half;
    vec_scale(&core.p[1], &core.p[0], -1.0f);
    vec4_transform(&core.p[0], &core.p[0], basis);
    vec4_transform(&core.p[1], &core.p[1], basis);
    glow.p[0] = glow_half;
    vec_scale(&glow.p[1], &glow.p[0], -1.0f);
    vec4_transform(&glow.p[0], &glow.p[0], basis);
    vec4_transform(&glow.p[1], &glow.p[1], basis);
    for (i = 1; i < count - 1; i++) {
        core.p[2] = core_half;
        vec_scale(&core.p[3], &core.p[2], -1.0f);
        glow.p[2] = glow_half;
        vec_scale(&glow.p[3], &glow.p[2], -1.0f);
        vec_sub_ab(&basis[0], &points[i + 1], &points[i]);
        vec_set_length(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &view_position, &points[i]);
        vec3_cross(&basis[2], &basis[1], &basis[0]);
        vec_set_length(&basis[2], &basis[2], 1.0f);
        vec3_cross(&basis[1], &basis[0], &basis[2]);
        basis[3] = points[i];
        vec4_transform(&core.p[2], &core.p[2], basis);
        vec4_transform(&core.p[3], &core.p[3], basis);
        vec4_transform(&glow.p[2], &glow.p[2], basis);
        vec4_transform(&glow.p[3], &glow.p[3], basis);
        core.c[3] = 0x7F7F7F7F;
        core.c[2] = 0x7F7F7F7F;
        glow.c[3] = colour;
        glow.c[2] = colour;
        fx_quad_draw(&core, 0, 0);
        fx_quad_draw(&glow, 0, 0);
        u0 = i * 0.33f;
        u1 = u0 + 0.33f;
        if (1.0f <= u0) {
            u0 -= 1.0f;
            u1 -= 1.0f;
        }
        glow.uv[0][0] = u0;
        glow.uv[1][0] = u0;
        glow.uv[2][0] = u1;
        glow.uv[3][0] = u1;
        core.p[0] = core.p[2];
        core.p[1] = core.p[3];
        glow.p[0] = glow.p[2];
        glow.p[1] = glow.p[3];
    }
}
/* localdecomp:end func_L05_0036C2F0 */
