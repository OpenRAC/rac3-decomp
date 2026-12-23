#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0058E888 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0058E888;
typedef struct { V_0058E888 v[4]; u32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } RibbonTrailQuadMp;
extern V_0058E888 view_camera_mp;
extern void fx_quad_setup(void *, s32, s32, long);
extern f32 rand_range_mp(f32, f32);
extern s32 mp_rand();
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draws a ribbon along a path of points, turned to face the camera, in two layers: a bright core
   and a fainter one 1.5 times as wide. It narrows by a quarter per segment and fades out at the
   last point. The texture runs from u_base in steps of u_step, flipped at random. */
void ribbon_l39_trail_draw_mp(V_0058E888 *start, V_0058E888 *points, u32 color, s32 point_count, f32 u_base, f32 u_step) {
    V_0058E888 previous_storage;
    V_0058E888 *previous = &previous_storage;
    RibbonTrailQuadMp core;
    RibbonTrailQuadMp glow;
    V_0058E888 basis[4];
    V_0058E888 core_edge;
    V_0058E888 glow_edge;
    s32 i;
    f32 lo, hi;
    f32 ua, ub;

    *previous = *start;
    fx_quad_setup(&core, 0x17, 1, 0x80);
    fx_quad_setup(&glow, 0x17, 1, 0x80);
    *(vu0_q *)&core_edge = 0;
    *(vu0_q *)&glow_edge = 0;
    core.c[0] = core.c[1] = color | 0x7F000000;
    glow.c[0] = glow.c[1] = color | 0x3F000000;
    core_edge.w = 1.0f;
    glow_edge.w = 1.0f;
    core_edge.z = rand_range_mp(0.2f, 0.45f);
    glow_edge.z = core_edge.z * 1.5f;
    if ((mp_rand() & 1) == 0) {
        lo = u_base + 0.0f;
        hi = u_step + u_base;
        core.uv[0] = lo; core.uv[1] = 0.0f;
        core.uv[2] = lo; core.uv[3] = 1.0f;
        core.uv[4] = hi; core.uv[5] = 0.0f;
        core.uv[6] = hi; core.uv[7] = 1.0f;
        glow.uv[0] = lo; glow.uv[1] = 0.0f;
        glow.uv[2] = lo; glow.uv[3] = 1.0f;
        glow.uv[4] = hi; glow.uv[5] = 0.0f;
        glow.uv[6] = hi; glow.uv[7] = 1.0f;
    } else {
        lo = u_base + 0.0f;
        hi = u_step + u_base;
        core.uv[0] = lo; core.uv[1] = 1.0f;
        core.uv[2] = lo; core.uv[3] = 0.0f;
        core.uv[4] = hi; core.uv[5] = 1.0f;
        core.uv[6] = hi; core.uv[7] = 0.0f;
        glow.uv[0] = lo; glow.uv[1] = 1.0f;
        glow.uv[2] = lo; glow.uv[3] = 0.0f;
        glow.uv[4] = hi; glow.uv[5] = 1.0f;
        glow.uv[6] = hi; glow.uv[7] = 0.0f;
    }
    vec_sub_ba(&basis[0], &points[0], previous);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &view_camera_mp, previous);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    basis[3] = *previous;
    core.v[0] = core_edge;
    glow.v[0] = glow_edge;
    vec_scale(&core.v[1], &core.v[0], -1.0f);
    vec_scale(&glow.v[1], &glow.v[0], -1.0f);
    vec4_transform(&core.v[0], &core.v[0], basis);
    vec4_transform(&core.v[1], &core.v[1], basis);
    vec4_transform(&glow.v[0], &glow.v[0], basis);
    vec4_transform(&glow.v[1], &glow.v[1], basis);
    for (i = 0; i < point_count - 1; i++) {
        vec_sub_ba(&basis[0], &points[i + 1], &points[i]);
        vec_set_length(&basis[0], &basis[0], 1.0f);
        vec_sub_ab(&basis[1], &view_camera_mp, &points[i]);
        vec3_cross(&basis[2], &basis[1], &basis[0]);
        vec_set_length(&basis[2], &basis[2], 1.0f);
        vec3_cross(&basis[1], &basis[0], &basis[2]);
        core_edge.z *= 0.75f;
        glow_edge.z = core_edge.z * 1.5f;
        basis[3] = points[i];
        core.v[2] = core_edge;
        glow.v[2] = glow_edge;
        vec_scale(&core.v[3], &core.v[2], -1.0f);
        vec_scale(&glow.v[3], &glow.v[2], -1.0f);
        vec4_transform(&core.v[2], &core.v[2], basis);
        vec4_transform(&core.v[3], &core.v[3], basis);
        vec4_transform(&glow.v[2], &glow.v[2], basis);
        vec4_transform(&glow.v[3], &glow.v[3], basis);
        core.c[2] = core.c[3] = color | 0x7F000000;
        glow.c[2] = glow.c[3] = color | 0x3F000000;
        ua = u_step * (f32)(i + 1);
        ub = ua + u_step;
        if (ua >= 1.0f) {
            ua -= 1.0f;
            ub -= 1.0f;
        }
        ua += u_base;
        ub += u_base;
        core.uv[0] = ua;
        core.uv[2] = ua;
        core.uv[4] = ub;
        core.uv[6] = ub;
        glow.uv[0] = ua;
        glow.uv[2] = ua;
        glow.uv[4] = ub;
        glow.uv[6] = ub;
        fx_quad_draw(&core, 0, 0);
        fx_quad_draw(&glow, 0, 0);
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        glow.v[0] = glow.v[2];
        glow.v[1] = glow.v[3];
    }
    basis[3] = points[point_count - 1];
    core_edge.z *= 0.75f;
    glow_edge.z = core_edge.z * 1.5f;
    core.v[2] = core_edge;
    glow.v[2] = glow_edge;
    vec_scale(&core.v[3], &core.v[2], -1.0f);
    vec_scale(&glow.v[3], &glow.v[2], -1.0f);
    vec4_transform(&core.v[2], &core.v[2], basis);
    vec4_transform(&core.v[3], &core.v[3], basis);
    vec4_transform(&glow.v[2], &glow.v[2], basis);
    vec4_transform(&glow.v[3], &glow.v[3], basis);
    core.c[2] = core.c[3] = color;
    glow.c[2] = glow.c[3] = color;
    ub = u_step * (f32)(i + 1);
    ua = ub + u_step;
    if (ub >= 1.0f) {
        ub -= 1.0f;
        ua -= 1.0f;
    }
    ub += u_base;
    ua += u_base;
    core.uv[0] = ub;
    core.uv[2] = ub;
    core.uv[4] = ua;
    core.uv[6] = ua;
    glow.uv[0] = ub;
    glow.uv[2] = ub;
    glow.uv[4] = ua;
    glow.uv[6] = ua;
    fx_quad_draw(&core, 0, 0);
    fx_quad_draw(&glow, 0, 0);
}
/* localdecomp:end func_L39_0058E888 */

LINKER_REMNANT("asm/levels", func_L39_0058EEB8);
