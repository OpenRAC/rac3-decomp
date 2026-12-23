#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "vu0.h"

/* declared by functions of L20_003D6F30.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, void *, s32);
extern void packet_set_gs_register(s32 reg, long value);
extern f32 final_boss_camera_position[];

/* localdecomp:start func_L20_003D7CE0 */

typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    f32 uv[4][2];
    u8 p70[0x20];
} TrailQuad;

/* Draws a trail through a ring buffer of n points from index start to end: first a camera-facing
   ribbon blending from color c1 to c0, then a second layer of short quads along the line of
   sight blending from c3 to c2. w0 and w1 are the widths and w2 lengthens each quad. */
void fx_l20_ribbon_trail_draw(vu0_v4 *points, s32 n, s32 ribbon_texture, s32 streak_texture, s32 c0, s32 c1, s32 c2, s32 c3,
                       s32 start, s32 end, s32 cnt, f32 w0, f32 w1, f32 w2) {
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 vec_length(void *);
    TrailQuad ribbon;
    TrailQuad streak;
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
    s32 current;
    s32 prev;
    s32 next;
    s32 col;
    f32 t;
    f32 step;
    f32 previous_distance;
    f32 current_distance;

    fx_quad_setup(&ribbon, ribbon_texture, 1, 0x80);
    ribbon.col[3] = c1;
    ribbon.col[2] = c1;
    ribbon.col[1] = c1;
    ribbon.col[0] = c1;
    ribbon.uv[0][0] = 0.0f;
    ribbon.uv[0][1] = 0.0f;
    ribbon.uv[1][0] = 0.0f;
    ribbon.uv[1][1] = 1.0f;
    ribbon.uv[2][0] = 1.0f;
    ribbon.uv[2][1] = 0.0f;
    ribbon.uv[3][0] = 1.0f;
    ribbon.uv[3][1] = 1.0f;
    fx_quad_setup(&streak, streak_texture, 1, 0x80);
    streak.col[3] = c3;
    streak.col[2] = c3;
    streak.col[1] = c3;
    streak.col[0] = c3;
    streak.uv[0][0] = 0.0f;
    streak.uv[0][1] = 0.0f;
    streak.uv[1][0] = 0.0f;
    streak.uv[1][1] = 1.0f;
    streak.uv[2][0] = 1.0f;
    streak.uv[2][1] = 0.0f;
    streak.uv[3][0] = 1.0f;
    streak.uv[3][1] = 1.0f;

    next = (start + 1) % n;
    vec_sub_ba(&A, &points[start], final_boss_camera_position);
    vec_sub_ba(&B, &points[next], &points[start]);
    vec3_cross(&X, &B, &A);
    vec_set_length(&X, &X, w0);
    step = 1.0f / (f32)(cnt - 1);
    vec_add_ba(&ribbon.v[0], &points[start], &X);
    vec_sub_ba(&ribbon.v[1], &points[start], &X);
    t = step;
    prev = start;
    for (current = next; current != end; current = (current + 1) % n) {
        vec_sub_ab(&A, &points[current], final_boss_camera_position);
        vec_sub_ab(&B, &points[current], &points[prev]);
        vec3_cross(&X, &B, &A);
        vec_set_length(&X, &X, w0);
        vec_add_ba(&ribbon.v[2], &points[current], &X);
        vec_sub_ab(&ribbon.v[3], &points[current], &X);
        col = colour_lerp(c1, c0, t);
        t += step;
        ribbon.col[3] = col;
        ribbon.col[2] = col;
        fx_quad_draw(&ribbon, 0, 0);
        prev = current;
        ribbon.v[0] = ribbon.v[2];
        ribbon.v[1] = ribbon.v[3];
        ribbon.col[1] = ribbon.col[2];
        ribbon.col[0] = ribbon.col[2];
    }

    vec_sub_ba(&R, &points[start], final_boss_camera_position);
    t = step;
    previous_distance = vec_length(&R);
    for (current = next; current != end; current = (current + 1) % n) {
        vec_sub_ba(&S, &points[current], final_boss_camera_position);
        current_distance = vec_length(&S);
        if (previous_distance < current_distance) {
            if (previous_distance == 0.0f) {
                T1 = S;
            } else {
                vec_scale(&T1, &R, current_distance / previous_distance);
            }
            vec_add_ba(&E, final_boss_camera_position, &S);
            vec_add_ab(&F, final_boss_camera_position, &T1);
        } else {
            if (current_distance == 0.0f) {
                T2 = R;
            } else {
                vec_scale(&T2, &S, previous_distance / current_distance);
            }
            vec_add_ba(&E, final_boss_camera_position, &T2);
            vec_add_ab(&F, final_boss_camera_position, &R);
        }
        vec_sub_ab(&B, &F, &E);
        previous_distance = current_distance;
        vec_scale(&G, &B, w2);
        vec_sub_ab(&E, &E, &G);
        vec_add_ab(&F, &F, &G);
        vec_sub_ab(&H, final_boss_camera_position, &E);
        vec3_cross(&X, &H, &B);
        vec_set_length(&Y, &X, w1);
        vec_add_ab(&streak.v[0], &E, &Y);
        vec_sub_ab(&streak.v[1], &E, &Y);
        vec_add_ba(&streak.v[2], &F, &Y);
        vec_sub_ab(&streak.v[3], &F, &Y);
        col = colour_lerp(c3, c2, t);
        t += step;
        streak.col[3] = col;
        streak.col[2] = col;
        fx_quad_draw(&streak, 0, 0);
        R = S;
        streak.col[1] = streak.col[2];
        streak.col[0] = streak.col[2];
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L20_003D7CE0 */
