#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/shield_trail_strip.h"
#include "vu0.h"

/* Shared counterpart using the existing C for `fx_l20_ribbon_trail_draw`. */
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);
extern void packet_set_gs_register(s32 reg, long value);
extern f32 camera_position[];

/* localdecomp:start func_L01_003430E8 */

typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    f32 uv[4][2];
    u8 p70[0x20];
} TrailQuad;

/* Draws a trail through a ring buffer of points as two camera-facing strips: a narrow core whose
   color fades from c1 to c0 along it, then a wider glow, a quad per piece with its ends
   lengthened, fading from c3 to c2. */
void shield_trail_strip(vu0_v4 *points, s32 point_count, s32 core_texture, s32 glow_texture, s32 c0, s32 c1, s32 c2, s32 c3,
                       s32 start, s32 end, s32 length, f32 core_width, f32 glow_width, f32 end_extension) {
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 vec_length(void *);
    TrailQuad core_quad;
    TrailQuad glow_quad;
    vu0_v4 X;
    vu0_v4 Y;
    vu0_v4 A;
    vu0_v4 B;
    vu0_v4 E;
    vu0_v4 F;
    vu0_v4 S;
    vu0_v4 R;
    vu0_v4 H;
    vu0_v4 T1;
    vu0_v4 T2;
    vu0_v4 G;
    s32 cur;
    s32 prev;
    s32 next;
    s32 color;
    f32 t;
    f32 step;
    f32 previous_distance;
    f32 distance;

    fx_quad_setup(&core_quad, core_texture, 1, 0x80);
    core_quad.col[3] = c1;
    core_quad.col[2] = c1;
    core_quad.col[1] = c1;
    core_quad.col[0] = c1;
    core_quad.uv[0][0] = 0.0f;
    core_quad.uv[0][1] = 0.0f;
    core_quad.uv[1][0] = 0.0f;
    core_quad.uv[1][1] = 1.0f;
    core_quad.uv[2][0] = 1.0f;
    core_quad.uv[2][1] = 0.0f;
    core_quad.uv[3][0] = 1.0f;
    core_quad.uv[3][1] = 1.0f;
    fx_quad_setup(&glow_quad, glow_texture, 1, 0x80);
    glow_quad.col[3] = c3;
    glow_quad.col[2] = c3;
    glow_quad.col[1] = c3;
    glow_quad.col[0] = c3;
    glow_quad.uv[0][0] = 0.0f;
    glow_quad.uv[0][1] = 0.0f;
    glow_quad.uv[1][0] = 0.0f;
    glow_quad.uv[1][1] = 1.0f;
    glow_quad.uv[2][0] = 1.0f;
    glow_quad.uv[2][1] = 0.0f;
    glow_quad.uv[3][0] = 1.0f;
    glow_quad.uv[3][1] = 1.0f;

    next = (start + 1) % point_count;
    vec_sub_ba(&A, &points[start], camera_position);
    vec_sub_ba(&B, &points[next], &points[start]);
    vec3_cross(&X, &B, &A);
    vec_set_length(&X, &X, core_width);
    step = 1.0f / (f32)(length - 1);
    vec_add_ba(&core_quad.v[0], &points[start], &X);
    vec_sub_ba(&core_quad.v[1], &points[start], &X);
    t = step;
    prev = start;
    for (cur = next; cur != end; cur = (cur + 1) % point_count) {
        vec_sub_ab(&A, &points[cur], camera_position);
        vec_sub_ab(&B, &points[cur], &points[prev]);
        vec3_cross(&X, &B, &A);
        vec_set_length(&X, &X, core_width);
        vec_add_ba(&core_quad.v[2], &points[cur], &X);
        vec_sub_ab(&core_quad.v[3], &points[cur], &X);
        color = colour_lerp(c1, c0, t);
        t += step;
        core_quad.col[3] = color;
        core_quad.col[2] = color;
        fx_quad_draw(&core_quad, 0, 0);
        prev = cur;
        core_quad.v[0] = core_quad.v[2];
        core_quad.v[1] = core_quad.v[3];
        core_quad.col[1] = core_quad.col[2];
        core_quad.col[0] = core_quad.col[2];
    }

    vec_sub_ba(&R, &points[start], camera_position);
    t = step;
    previous_distance = vec_length(&R);
    for (cur = next; cur != end; cur = (cur + 1) % point_count) {
        vec_sub_ba(&S, &points[cur], camera_position);
        distance = vec_length(&S);
        /* Push the nearer end of the piece out to the same distance from the camera as the
           farther one. */
        if (previous_distance < distance) {
            if (previous_distance == 0.0f) {
                T1 = S;
            } else {
                vec_scale(&T1, &R, distance / previous_distance);
            }
            vec_add_ba(&E, camera_position, &S);
            vec_add_ab(&F, camera_position, &T1);
        } else {
            if (distance == 0.0f) {
                T2 = R;
            } else {
                vec_scale(&T2, &S, previous_distance / distance);
            }
            vec_add_ba(&E, camera_position, &T2);
            vec_add_ab(&F, camera_position, &R);
        }
        vec_sub_ab(&B, &F, &E);
        previous_distance = distance;
        vec_scale(&G, &B, end_extension);
        vec_sub_ab(&E, &E, &G);
        vec_add_ab(&F, &F, &G);
        vec_sub_ab(&H, camera_position, &E);
        vec3_cross(&X, &H, &B);
        vec_set_length(&Y, &X, glow_width);
        vec_add_ab(&glow_quad.v[0], &E, &Y);
        vec_sub_ab(&glow_quad.v[1], &E, &Y);
        vec_add_ba(&glow_quad.v[2], &F, &Y);
        vec_sub_ab(&glow_quad.v[3], &F, &Y);
        color = colour_lerp(c3, c2, t);
        t += step;
        glow_quad.col[3] = color;
        glow_quad.col[2] = color;
        fx_quad_draw(&glow_quad, 0, 0);
        R = S;
        glow_quad.col[1] = glow_quad.col[2];
        glow_quad.col[0] = glow_quad.col[2];
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003430E8 */
