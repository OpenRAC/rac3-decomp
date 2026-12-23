#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L30_00341218 */
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} __attribute__((aligned(16))) Packet_00341218;

extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);
extern long fx_tex0(s32);
extern vu0_v4 camera_position;
extern void packet_set_gs_register(s32, unsigned long);

/* Draws a camera-facing ribbon through n points in two layers: a continuous core strip of
   half-width width0 and color0, then one quad per segment of half-width width1 and color1,
   lengthened at both ends by overlap times the segment. alpha0 and alpha1 are the layers'
   alphas; the ends use the colors without them. */
void ribbon_draw(void *points, s32 alpha0, s32 alpha1, f32 width0, f32 width1, f32 overlap, s32 count, s32 colour0, s32 colour1) {
    Packet_00341218 q1;
    Packet_00341218 q2;
    vu0_v4 perp;
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 c;
    vu0_v4 s;
    vu0_v4 *pts = points;
    s32 col0;
    s32 col1;
    f32 len;
    f32 m0;
    f32 m1;
    f32 l0;
    f32 l1;
    s32 i;

    q1.x78 = fx_tex0(0x14);
    col0 = colour0 | (alpha0 << 24);
    q1.x88 = 0x8000000048L;
    q1.x80 = 0xFF9000000260L;
    q1.x70 = 0;
    q1.col[0] = q1.col[1] = q1.col[2] = q1.col[3] = col0;
    q2.x78 = fx_tex0(0x10);
    q2.x88 = q1.x88;
    q2.x80 = q1.x80;
    q2.x70 = q1.x70;
    col1 = colour1 | (alpha1 << 24);
    q2.col[0] = q2.col[1] = q2.col[2] = q2.col[3] = col1;
    q2.uv[0] = 0.0f;
    q2.uv[1] = 0.0f;
    q2.uv[2] = 0.0f;
    q2.uv[3] = 1.0f;
    q2.uv[4] = 1.0f;
    q2.uv[5] = 0.0f;
    q2.uv[6] = 1.0f;
    q2.uv[7] = 1.0f;
    q1.uv[0] = 0.0f;
    q1.uv[1] = 0.0f;
    q1.uv[2] = 0.0f;
    q1.uv[3] = 1.0f;
    q1.uv[4] = 1.0f;
    q1.uv[5] = 0.0f;
    q1.uv[6] = 1.0f;
    q1.uv[7] = 1.0f;

    vec_sub_ab(&a, &pts[0], &camera_position);
    vec_sub_ab(&b, &pts[1], &pts[0]);
    vec3_cross(&perp, &b, &a);
    m0 = vec_length(&perp);
    if (m0 != 0.0f) {
        m0 = 1.0f / m0;
    }
    vec_scale(&perp, &perp, width0 * m0);
    vec_add_ba(&q1.m[0], &pts[0], &perp);
    vec_sub_ab(&q1.m[1], &pts[0], &perp);

    for (i = 1; i < count - 1; i++) {
        vec_sub_ab(&a, &pts[i], &camera_position);
        vec_sub_ab(&b, &pts[i + 1], &pts[i]);
        vec3_cross(&perp, &b, &a);
        m1 = vec_length(&perp);
        if (m1 != 0.0f) {
            m1 = 1.0f / m1;
        }
        vec_scale(&perp, &perp, width0 * m1);
        vec_add_ba(&q1.m[2], &pts[i], &perp);
        vec_sub_ab(&q1.m[3], &pts[i], &perp);
        if (i == 1) {
            q1.col[0] = q1.col[1] = colour0;
        } else if (i == 2) {
            q1.col[0] = q1.col[1] = col0;
        }
        fx_quad_draw(&q1, 0, 0);
        q1.m[0] = q1.m[2];
        q1.m[1] = q1.m[3];
    }

    for (i = 0; i < count - 1; i++) {
        vec_sub_ab(&t, &pts[i], &camera_position);
        vec_sub_ab(&u, &pts[i + 1], &camera_position);
        l0 = vec_length(&t);
        l1 = vec_length(&u);
        if (l1 < l0) {
            if (l1 == 0.0f) {
                u = t;
            } else {
                vec_scale(&u, &u, l0 / l1);
            }
        } else {
            if (l0 == 0.0f) {
                t = u;
            } else {
                vec_scale(&t, &t, l1 / l0);
            }
        }
        vec_add_ba(&v, &camera_position, &t);
        vec_add_ab(&w, &camera_position, &u);
        vec_sub_ba(&b, &w, &v);
        vec_scale(&s, &b, overlap);
        vec_sub_ab(&v, &v, &s);
        vec_add_ab(&w, &w, &s);
        vec_sub_ab(&c, &camera_position, &v);
        vec3_cross(&perp, &c, &b);
        len = vec_length(&perp);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        vec_scale(&r, &perp, width1 * len);
        vec_add_ba(&q2.m[0], &v, &r);
        vec_sub_ab(&q2.m[1], &v, &r);
        vec_add_ba(&q2.m[2], &w, &r);
        vec_sub_ab(&q2.m[3], &w, &r);
        if (i == 0) {
            q2.col[0] = q2.col[1] = colour1;
        } else if (i == 1) {
            q2.col[0] = q2.col[1] = col1;
        }
        fx_quad_draw(&q2, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00341218 */
