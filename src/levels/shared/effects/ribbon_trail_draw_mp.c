#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_00564800 */
typedef struct { vu0_v4 v[4]; s32 col[4]; f32 uv[8]; unsigned long tag[4]; } RibbonTrailPacketMp;

extern s32 split_screen_view_index;
__asm__(".extern D_L39_00241118, 16");
extern struct GameCamera mp_game_cameras[];
extern void packet_set_gs_register(s32, unsigned long);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);
extern f32 vec_length(void *);

/* Draws a ribbon along a ring buffer of n points from index start to end in two camera-facing
   layers, fading colors along its length. The second layer has half-width halfw and overlaps
   each segment by the fraction ext. */
void ribbon_trail_draw_mp(void *points, s32 n, s32 texture_a, s32 texture_b, s32 color_a, s32 colAmask,
                       s32 colBmix, s32 color_b, s32 start, s32 end, s32 count,
                       f32 width, f32 halfw, f32 ext) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern s32 colour_lerp(s32, s32, f32);
    vu0_v4 *pts = points;
    RibbonTrailPacketMp q1;
    RibbonTrailPacketMp q2;
    vu0_v4 S;
    vu0_v4 W;
    vu0_v4 d140;
    vu0_v4 d150;
    vu0_v4 A;
    vu0_v4 B;
    vu0_v4 d180;
    vu0_v4 d190;
    vu0_v4 d1A0;
    vu0_v4 s1B0;
    vu0_v4 s1C0;
    vu0_v4 X;
    s32 j;
    s32 first;
    s32 prev;
    s32 col;
    f32 step;
    f32 t;
    f32 len0;
    f32 len1;

    fx_quad_setup(&q1, texture_a, 1, 0x80);
    q1.col[3] = colAmask;
    q1.col[2] = colAmask;
    q1.col[1] = colAmask;
    q1.col[0] = colAmask;
    q1.uv[0] = 0.0f;
    q1.uv[1] = 0.0f;
    q1.uv[2] = 0.0f;
    q1.uv[3] = 1.0f;
    q1.uv[4] = 1.0f;
    q1.uv[5] = 0.0f;
    q1.uv[6] = 1.0f;
    q1.uv[7] = 1.0f;
    fx_quad_setup(&q2, texture_b, 1, 0x80);
    q2.col[3] = color_b;
    q2.col[2] = color_b;
    q2.col[1] = color_b;
    q2.col[0] = color_b;
    q2.uv[0] = 0.0f;
    q2.uv[1] = 0.0f;
    q2.uv[2] = 0.0f;
    q2.uv[3] = 1.0f;
    q2.uv[4] = 1.0f;
    q2.uv[5] = 0.0f;
    q2.uv[6] = 1.0f;
    q2.uv[7] = 1.0f;

    first = (start + 1) % n;
    vec_sub_ab(&d140, &pts[start], &mp_game_cameras[split_screen_view_index].position);
    vec_sub_ba(&d150, &pts[first], &pts[start]);
    j = first;
    vec3_cross(&S, &d150, &d140);
    vec_set_length(&S, &S, width);
    count--;
    step = 1.0f / (f32)count;
    t = step;
    vec_add_ab(&q1.v[0], &pts[start], &S);
    vec_sub_ab(&q1.v[1], &pts[start], &S);
    prev = start;
    while (j != end) {
        vec_sub_ab(&d140, &pts[j], &mp_game_cameras[split_screen_view_index].position);
        vec_sub_ba(&d150, &pts[j], &pts[prev]);
        vec3_cross(&S, &d150, &d140);
        vec_set_length(&S, &S, width);
        vec_add_ba(&q1.v[2], &pts[j], &S);
        vec_sub_ab(&q1.v[3], &pts[j], &S);
        col = colour_lerp(colAmask, color_a, t);
        t += step;
        q1.col[3] = col;
        q1.col[2] = col;
        fx_quad_draw(&q1, 0, 0);
        prev = j;
        j = (j + 1) % n;
        q1.v[0] = q1.v[2];
        q1.v[1] = q1.v[3];
        q1.col[0] = q1.col[1] = q1.col[2];
    }

    j = first;
    t = step;
    vec_sub_ab(&d190, &pts[start], &mp_game_cameras[split_screen_view_index].position);
    len0 = vec_length(&d190);
    while (j != end) {
        vec_sub_ab(&d180, &pts[j], &mp_game_cameras[split_screen_view_index].position);
        len1 = vec_length(&d180);
        if (len0 < len1) {
            if (len0 == 0.0f) {
                s1B0 = d180;
            } else {
                vec_scale(&s1B0, &d190, len1 / len0);
            }
            vec_add_ba(&A, &mp_game_cameras[split_screen_view_index].position, &d180);
            vec_add_ab(&B, &mp_game_cameras[split_screen_view_index].position, &s1B0);
        } else {
            if (len1 == 0.0f) {
                s1C0 = d190;
            } else {
                vec_scale(&s1C0, &d180, len0 / len1);
            }
            vec_add_ba(&A, &mp_game_cameras[split_screen_view_index].position, &s1C0);
            vec_add_ab(&B, &mp_game_cameras[split_screen_view_index].position, &d190);
        }
        vec_sub_ab(&d150, &B, &A);
        len0 = len1;
        vec_scale(&X, &d150, ext);
        vec_sub_ab(&A, &A, &X);
        vec_add_ab(&B, &B, &X);
        vec_sub_ab(&d1A0, &mp_game_cameras[split_screen_view_index].position, &A);
        vec3_cross(&S, &d1A0, &d150);
        vec_set_length(&W, &S, halfw);
        vec_add_ab(&q2.v[0], &A, &W);
        vec_sub_ab(&q2.v[1], &A, &W);
        vec_add_ba(&q2.v[2], &B, &W);
        vec_sub_ab(&q2.v[3], &B, &W);
        col = colour_lerp(color_b, colBmix, t);
        t += step;
        q2.col[3] = col;
        q2.col[2] = col;
        fx_quad_draw(&q2, 0, 0);
        d190 = d180;
        q2.col[0] = q2.col[1] = q2.col[2];
        j = (j + 1) % n;
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L39_00564800 */
