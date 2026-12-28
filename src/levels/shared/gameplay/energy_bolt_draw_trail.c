#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_camera.h"

typedef struct {
    s32 timer;
    s32 timer2;
} ExplosionL04Timers;

/* localdecomp:start func_L04_00355740 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ f32 u, v;
} EnergyBoltQuadUv;
typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    EnergyBoltQuadUv uv[4];
    long unk_70, unk_78, unk_80, unk_88;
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
void energy_bolt_draw_trail(void *unused, u32 color_head, u32 color_tail, struct Moby *moby) {
    EnergyBoltQuad quad;
    vu0_v4 back;
    vu0_v4 from_camera;
    vu0_v4 tail;
    vu0_v4 far_end;
    vu0_v4 side;
    struct EnergyBolt2Vars *pvars;
    s32 i;

    pvars = moby->pvar;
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
        quad.uv[i].u -= pvars->unk_28;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    pvars->unk_28 += 0.1f;
    if (4.0f <= pvars->unk_28) {
        pvars->unk_28 -= 4.0f;
    }
    vec_set_length(&back, pvars, -0.17f);
    vec_add_ba(&back, &moby->position, &back);
    vec_sub_ab(&from_camera, &moby->position, &camera_position);
    if (pvars->unk_34 != 0 && pvars->unk_38 < 4.0f) {
        vec_set_length(&tail, pvars, -pvars->unk_38);
    } else {
        vec_set_length(&tail, pvars, -4.0f);
    }
    vec_add_ba(&far_end, &back, &tail);
    vec3_cross(&side, &from_camera, &tail);
    vec_set_length(&side, &side, 0.1f);
    vec_add_ba(&quad.v[0], &moby->position, &side);
    vec_sub_ab(&quad.v[1], &moby->position, &side);
    vec_add_ba(&quad.v[2], &far_end, &side);
    vec_sub_ab(&quad.v[3], &far_end, &side);
    fx_quad_draw(&quad, 0, 0);
    quad.col[0] = quad.col[2];
    quad.col[1] = quad.col[3];
    quad.col[3] = 0x801010;
    quad.col[2] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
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
    vec_add_ab(&quad.v[0], &moby->position, &side);
    vec_sub_ab(&quad.v[1], &moby->position, &side);
    vec_add_ab(&far_end, &moby->position, &tail);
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
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->position));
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
    fx_billboard(&moby->position, 0x13, 0x60804020, 1, 0.3f, 0.08f, rand_angle());
}
/* localdecomp:end func_L04_00355740 */

/* localdecomp:start func_L04_00355BF8 */


extern s32 timer_tick_short(s32 *a0);
extern void explosion_draw(struct Moby *o);
extern void moby_remove(struct Moby *a0);

/* Update of an explosion moby: counts its two timers down and queues the draw callback, and
   removes the moby when the first timer has run out. */
void explosion_l04_update(struct Moby *moby) {
    ExplosionL04Timers *timers = *(ExplosionL04Timers **)&moby->pvar;
    if (timer_tick_short(&timers->timer) == 0) {
        timer_tick_short(&timers->timer2);
        func_L01_00404A10_00355BF8(explosion_draw, moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_00355BF8 */

/* localdecomp:start func_L04_00355C60 */
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void screen_distortion_quad_draw(void *, s32, f32, f32, f32, f32, f32, s32);
extern s16 screen_state_marcadia[];

/* Draw callback of an explosion: a full-screen white flash in its first two frames, and a screen
   distortion quad that grows during the first ten frames (and again for a few frames near the
   end of its life). */
void explosion_draw(struct Moby *moby) {
    struct Explosion3Vars *pvars = moby->pvar;
    if (pvars->unk_02 - pvars->unk_00 < 2 && pvars->unk_04 != 0 && pvars->unk_1C != 0) {
        packet_set_gs_register(0x42, 0x48);
        fx_screen_rect(0, screen_state_marcadia[0xA9], 0, screen_state_marcadia[0xA8], (s32)0x80808080);
    }
    if (pvars->unk_18 != 0) {
        if (pvars->unk_02 - pvars->unk_00 < 10) {
#ifdef VERSION_KR
            {
                f32 part = (pvars->unk_02 - pvars->unk_00) / 10.0f;
                screen_distortion_quad_draw(&moby->position, 0x3B, pvars->unk_08 + (pvars->unk_0C - pvars->unk_08) * part, 0.5f, 0.0f, 0.0f, 0.0f, 0);
            }
#else
            screen_distortion_quad_draw(&moby->position, 0x3B, pvars->unk_08 + (pvars->unk_0C - pvars->unk_08) * ((f32)(pvars->unk_02 - pvars->unk_00) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
#endif
        } else if ((u16)(pvars->unk_00 - 0x2E) < 4) {
#ifdef VERSION_KR
            {
                f32 part = (pvars->unk_00 - 0x2D) / 10.0f;
                screen_distortion_quad_draw(&moby->position, 0x3B, pvars->unk_08 + (pvars->unk_0C - pvars->unk_08) * part, 0.5f, 0.0f, 0.0f, 0.0f, 0);
            }
#else
            screen_distortion_quad_draw(&moby->position, 0x3B, pvars->unk_08 + (pvars->unk_0C - pvars->unk_08) * ((f32)(pvars->unk_00 - 0x2D) / 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
#endif
        }
    }
}
/* localdecomp:end func_L04_00355C60 */

/* localdecomp:start func_L04_00355DE0 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    EnergyBoltQuadUv uv[4];
    long unk_70, unk_78, unk_80, unk_88;
} ScreenDistortionQuad;

extern s32 camera_active_index;
extern struct CameraTransform camera_transform_marcadia[];
extern vu0_v4 billboard_quad_corners[4];
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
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
    struct CameraTransform *cam;

    fx_quad_setup(&q, tex, 1, 0x80);
    q.unk_88 = 0x800000004A;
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
    vec3_cross(&side_axis, &to_camera, &cam->unk_1D0);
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
            /* BUG: a random number below 1 is always 0, here and below. */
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
    q.unk_88 = 0x8000000054;
    packet_set_gs_register(0x47, 0x33001);
    fx_quad_draw(&q, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L04_00355DE0 */
