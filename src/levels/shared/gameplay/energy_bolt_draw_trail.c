#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/energy_bolt_draw_trail.h"
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
} ExplosionL04Timers;
typedef struct {
    u8 pad0[0x68];
    ExplosionL04Timers *p68;
} ExplosionL04Moby;

/* localdecomp:start func_L04_00355740 */
#include "vu0.h"

typedef struct { f32 u, v; } EnergyBoltQuadUv;
typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    EnergyBoltQuadUv uv[4];
    long x70, x78, x80, x88;
} EnergyBoltQuad;

extern void fx_quad_set_unit(u8 *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern vu0_v4 camera_position;

/* Draws an energy bolt's streak: a scrolling quad behind the head, two colored quads with the
   given colors, a narrower one trailing and a glow billboard. The streak is at most 4 units
   long. The first parameter is not used. */
void energy_bolt_draw_trail(void *unused, u32 color_head, u32 color_tail, u8 *moby) {
    EnergyBoltQuad quad;
    vu0_v4 back;
    vu0_v4 from_camera;
    vu0_v4 tail;
    vu0_v4 far_end;
    vu0_v4 side;
    u8 *pvars;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    fx_quad_set_unit((u8 *)&quad);
    fx_quad_setup(&quad, 0x2F, 0, 0x80);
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
    vec_set_length(&back, pvars, -0.17f);
    vec_add_ba(&back, moby + 0x10, &back);
    vec_sub_ab(&from_camera, moby + 0x10, &camera_position);
    if (pvars[0x34] != 0 && *(f32 *)(pvars + 0x38) < 4.0f) {
        vec_set_length(&tail, pvars, -*(f32 *)(pvars + 0x38));
    } else {
        vec_set_length(&tail, pvars, -4.0f);
    }
    vec_add_ba(&far_end, &back, &tail);
    vec3_cross(&side, &from_camera, &tail);
    vec_set_length(&side, &side, 0.1f);
    vec_add_ba(&quad.v[0], moby + 0x10, &side);
    vec_sub_ab(&quad.v[1], moby + 0x10, &side);
    vec_add_ba(&quad.v[2], &far_end, &side);
    vec_sub_ab(&quad.v[3], &far_end, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[0] = quad.col[2];
    quad.col[1] = quad.col[3];
    quad.col[3] = 0x801010;
    quad.col[2] = 0x801010;
    *(vu0_q *)&quad.v[0] = *(vu0_q *)&quad.v[2];
    *(vu0_q *)&quad.v[1] = *(vu0_q *)&quad.v[3];
    vec_add_ba(&quad.v[2], &quad.v[2], &tail);
    vec_add_ab(&quad.v[3], &quad.v[3], &tail);
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, 0x29, 1, 0x80);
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
    vec_set_length(&side, &side, 0.2f);
    vec_add_ab(&quad.v[0], moby + 0x10, &side);
    vec_sub_ab(&quad.v[1], moby + 0x10, &side);
    vec_add_ab(&far_end, moby + 0x10, &tail);
    vec_add_ba(&far_end, &far_end, &tail);
    vec_add_ab(&quad.v[2], &far_end, &side);
    vec_sub_ab(&quad.v[3], &far_end, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[1] = color_head;
    quad.col[3] = color_tail;
    quad.col[0] = color_head;
    quad.col[2] = color_tail;
    vec_set_length(&side, &side, 0.4f);
    vec_set_length(&back, pvars, -0.1f);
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
    fx_quad_draw(&quad, 0, 0);
    fx_billboard(moby + 0x10, 0x13, 0x60804020, 1, 0.3f, 0.08f, rand_angle());
}
/* localdecomp:end func_L04_00355740 */

/* localdecomp:start func_L04_00355BF8 */


extern s32 timer_tick_short(s32 *a0);
extern void draw_callback_add(void (*a0)(u8 *), ExplosionL04Moby *a1);
extern void explosion_draw(u8 *o);
extern void moby_remove(ExplosionL04Moby *a0);

/* Update of an explosion moby: counts its two timers down and queues the draw callback, and
   removes the moby when the first timer has run out. */
void explosion_l04_update(ExplosionL04Moby *moby) {
    ExplosionL04Timers *timers = moby->p68;
    if (timer_tick_short(&timers->w0) == 0) {
        timer_tick_short(&timers->w4);
        draw_callback_add(explosion_draw, moby);
    } else {
        moby_remove(moby);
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
} ExplosionL04DrawVars;
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void screen_distortion_quad_draw(void *, s32, f32, f32, f32, f32, f32, s32);
extern s16 screen_state_marcadia[];

/* Draw callback of an explosion: a full-screen white flash in its first two frames, and a screen
   distortion quad that grows during the first ten frames (and again for a few frames near the
   end of its life). */
void explosion_draw(u8 *moby) {
    ExplosionL04DrawVars *pvars = *(ExplosionL04DrawVars **)(moby + 0x68);
    if (pvars->h2 - pvars->h0 < 2 && pvars->h4 != 0 && pvars->w1C != 0) {
        packet_set_gs_register(0x42, 0x48);
        fx_screen_rect(0, screen_state_marcadia[0xA9], 0, screen_state_marcadia[0xA8], (s32)0x80808080);
    }
    if (pvars->w18 != 0) {
        if (pvars->h2 - pvars->h0 < 10) {
            screen_distortion_quad_draw(moby + 0x10, 0x3B, pvars->f8 + (pvars->fC - pvars->f8) * ((f32)(pvars->h2 - pvars->h0) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(pvars->h0 - 0x2E) < 4) {
            screen_distortion_quad_draw(moby + 0x10, 0x3B, pvars->f8 + (pvars->fC - pvars->f8) * ((f32)(pvars->h0 - 0x2D) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}
/* localdecomp:end func_L04_00355C60 */

/* localdecomp:start func_L04_00355DE0 */
typedef struct { f32 u, v; } ScreenDistortionQuadUv;
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    ScreenDistortionQuadUv uv[4];
    long x70, x78, x80, x88;
} ScreenDistortionQuad;
typedef struct { vu0_v4 pos; u8 p10[0x1C0]; vu0_v4 up; u8 p1E0[0x460 - 0x1E0]; } ScreenDistortionCamera;

extern s32 camera_active_index;
extern ScreenDistortionCamera camera_transform_marcadia[];
extern vu0_v4 billboard_quad_corners[4];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);

/* Draws a camera-facing quad whose texture coordinates are taken from where its corners (pulled
   in by 20% when shrink is set) land on screen, so it distorts what is behind it, then draws it
   again with the given texture. jitter randomly shifts the coordinates; unused is ignored. */
void screen_distortion_quad_draw(void *pos, s32 tex, f32 size, f32 lift, f32 roll, f32 unused, f32 jitter, s32 shrink) {
    ScreenDistortionQuad q;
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
    ScreenDistortionCamera *cam;

    fx_quad_setup(&q, tex, 1, 0x80);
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
    vec_sub_ba(&to_camera, &camera_transform_marcadia[camera_active_index], &center);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    cam = &camera_transform_marcadia[camera_active_index];
    vec3_cross(&side_axis, &to_camera, &cam->up);
    vec_set_length(&side_axis, &side_axis, 1.0f);
    vec3_cross(&up_axis, &side_axis, &to_camera);
    if (roll != 0.0f) {
        *(vu0_q *)&offset = 0;
        offset.x = roll;
        mat3_from_euler_vu0(&spin, &offset);
        matrix_multiply(&to_camera, &to_camera, &spin);
    }
    vec_scale(&offset, &to_camera, lift);
    vec_add_ab(&center, &center, &offset);
    for (i = 0; i < 4; i++) {
        vec_scale(&q.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&q.v[i], &q.v[i], &to_camera);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&q, 0, 0);
    if (shrink != 0) {
        spin = q.v[0];
        for (k = 1; k < 4; k++) {
            vec_add_ba(&spin, &spin, &q.v[k]);
        }
        vec_scale(&spin, &spin, 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ba(&corner, &q.v[j], &spin);
            vec_scale(&corner, &corner, 0.8f);
            vec_add_ab(&corner, &spin, &corner);
            world_to_screen_uv(&corner, &q.uv[j].u, &q.uv[j].v);
            if (rand_below(1) == 0) {
                q.uv[j].u += rand_range(-jitter, jitter);
                q.uv[j].v += rand_range(-jitter, jitter);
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
            world_to_screen_uv(&q.v[n], &q.uv[n].u, &q.uv[n].v);
            if (rand_below(1) == 0) {
                q.uv[n].u += rand_range(-jitter, jitter);
                q.uv[n].v += rand_range(-jitter, jitter);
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
    fx_quad_setup(&q, -1, 1, 0x80);
    q.x88 = 0x8000000054;
    packet_set_gs_register(0x47, 0x33001);
    fx_quad_draw(&q, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L04_00355DE0 */
