#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L39_0058D6C0 */
#include "vu0.h"
extern vu0_v4 view_camera_mp_us;
extern void fx_quad_setup_us(void *, s32, s32, long);
extern f32 rand_range_mp_us(f32, f32);
extern s32 mp_rand_us();
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);
extern void fx_quad_draw_us(void *, s32, s32);

/* Draws a ribbon along a path of points, turned to face the camera, in two layers: a bright core
   and a fainter one 1.5 times as wide. It narrows by a quarter per segment and fades out at the
   last point. The texture runs from u_base in steps of u_step, flipped at random. */
void ribbon_l39_trail_draw_mp_us(vu0_v4 *start, vu0_v4 *pts, u32 color, s32 n, f32 u0, f32 du) {
    vu0_v4 prevv;
    vu0_v4 *prev = &prevv;
    RibbonTrailQuadMp a;
    RibbonTrailQuadMp b;
    vu0_v4 m[4];
    vu0_v4 wa;
    vu0_v4 wb;
    s32 i;
    f32 lo, hi;
    f32 ua, ub;

    *prev = *start;
    fx_quad_setup_us(&a, 0x17, 1, 0x80);
    fx_quad_setup_us(&b, 0x17, 1, 0x80);
    *(vu0_q *)&wa = 0;
    *(vu0_q *)&wb = 0;
    a.c[0] = a.c[1] = color | 0x7F000000;
    b.c[0] = b.c[1] = color | 0x3F000000;
    wa.w = 1.0f;
    wb.w = 1.0f;
    wa.z = rand_range_mp_us(0.2f, 0.45f);
    wb.z = wa.z * 1.5f;
    if ((mp_rand_us() & 1) == 0) {
        lo = u0 + 0.0f;
        hi = du + u0;
        a.uv[0] = lo; a.uv[1] = 0.0f;
        a.uv[2] = lo; a.uv[3] = 1.0f;
        a.uv[4] = hi; a.uv[5] = 0.0f;
        a.uv[6] = hi; a.uv[7] = 1.0f;
        b.uv[0] = lo; b.uv[1] = 0.0f;
        b.uv[2] = lo; b.uv[3] = 1.0f;
        b.uv[4] = hi; b.uv[5] = 0.0f;
        b.uv[6] = hi; b.uv[7] = 1.0f;
    } else {
        lo = u0 + 0.0f;
        hi = du + u0;
        a.uv[0] = lo; a.uv[1] = 1.0f;
        a.uv[2] = lo; a.uv[3] = 0.0f;
        a.uv[4] = hi; a.uv[5] = 1.0f;
        a.uv[6] = hi; a.uv[7] = 0.0f;
        b.uv[0] = lo; b.uv[1] = 1.0f;
        b.uv[2] = lo; b.uv[3] = 0.0f;
        b.uv[4] = hi; b.uv[5] = 1.0f;
        b.uv[6] = hi; b.uv[7] = 0.0f;
    }
    vec_sub_ba(&m[0], &pts[0], prev);
    vec_set_length_us(&m[0], &m[0], 1.0f);
    vec_sub_ba(&m[1], &view_camera_mp_us, prev);
    vec3_cross_us(&m[2], &m[1], &m[0]);
    vec_set_length_us(&m[2], &m[2], 1.0f);
    vec3_cross_us(&m[1], &m[0], &m[2]);
    m[3] = *prev;
    a.v[0] = wa;
    b.v[0] = wb;
    vec_scale_us(&a.v[1], &a.v[0], -1.0f);
    vec_scale_us(&b.v[1], &b.v[0], -1.0f);
    vec4_transform_us(&a.v[0], &a.v[0], m);
    vec4_transform_us(&a.v[1], &a.v[1], m);
    vec4_transform_us(&b.v[0], &b.v[0], m);
    vec4_transform_us(&b.v[1], &b.v[1], m);
    for (i = 0; i < n - 1; i++) {
        vec_sub_ba(&m[0], &pts[i + 1], &pts[i]);
        vec_set_length_us(&m[0], &m[0], 1.0f);
        vec_sub_ab(&m[1], &view_camera_mp_us, &pts[i]);
        vec3_cross_us(&m[2], &m[1], &m[0]);
        vec_set_length_us(&m[2], &m[2], 1.0f);
        vec3_cross_us(&m[1], &m[0], &m[2]);
        wa.z *= 0.75f;
        wb.z = wa.z * 1.5f;
        m[3] = pts[i];
        a.v[2] = wa;
        b.v[2] = wb;
        vec_scale_us(&a.v[3], &a.v[2], -1.0f);
        vec_scale_us(&b.v[3], &b.v[2], -1.0f);
        vec4_transform_us(&a.v[2], &a.v[2], m);
        vec4_transform_us(&a.v[3], &a.v[3], m);
        vec4_transform_us(&b.v[2], &b.v[2], m);
        vec4_transform_us(&b.v[3], &b.v[3], m);
        a.c[2] = a.c[3] = color | 0x7F000000;
        b.c[2] = b.c[3] = color | 0x3F000000;
        ua = du * (f32)(i + 1);
        ub = ua + du;
        if (ua >= 1.0f) {
            ua -= 1.0f;
            ub -= 1.0f;
        }
        ua += u0;
        ub += u0;
        a.uv[0] = ua;
        a.uv[2] = ua;
        a.uv[4] = ub;
        a.uv[6] = ub;
        b.uv[0] = ua;
        b.uv[2] = ua;
        b.uv[4] = ub;
        b.uv[6] = ub;
        fx_quad_draw_us(&a, 0, 0);
        fx_quad_draw_us(&b, 0, 0);
        a.v[0] = a.v[2];
        a.v[1] = a.v[3];
        b.v[0] = b.v[2];
        b.v[1] = b.v[3];
    }
    m[3] = pts[n - 1];
    wa.z *= 0.75f;
    wb.z = wa.z * 1.5f;
    a.v[2] = wa;
    b.v[2] = wb;
    vec_scale_us(&a.v[3], &a.v[2], -1.0f);
    vec_scale_us(&b.v[3], &b.v[2], -1.0f);
    vec4_transform_us(&a.v[2], &a.v[2], m);
    vec4_transform_us(&a.v[3], &a.v[3], m);
    vec4_transform_us(&b.v[2], &b.v[2], m);
    vec4_transform_us(&b.v[3], &b.v[3], m);
    a.c[2] = a.c[3] = color;
    b.c[2] = b.c[3] = color;
    ub = du * (f32)(i + 1);
    ua = ub + du;
    if (ub >= 1.0f) {
        ub -= 1.0f;
        ua -= 1.0f;
    }
    ub += u0;
    ua += u0;
    a.uv[0] = ub;
    a.uv[2] = ub;
    a.uv[4] = ua;
    a.uv[6] = ua;
    b.uv[0] = ub;
    b.uv[2] = ub;
    b.uv[4] = ua;
    b.uv[6] = ua;
    fx_quad_draw_us(&a, 0, 0);
    fx_quad_draw_us(&b, 0, 0);
}
/* localdecomp:end func_L39_0058D6C0 */
