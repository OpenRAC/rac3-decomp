#include "common.h"
#include "names/us/frontbin.h"

/*
 * NTSC-U version of `draw_screen_glint` in src/frontbin/collision/point_in_cuboid.c: the random
 * delay is not scaled by 5/6 (50/60 Hz).
 */
/* localdecomp:start func_U_00383BB0 */
#include "vu0.h"
typedef struct { vu0_v4 pos[4]; s32 rgba[4]; f32 uv[4][2]; long a, tex, c, d; } ScreenGlintPacketUs;
typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 uv_scale_x;
    /* 0x28 */ f32 uv_scale_y;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ f32 glint_speed;
    /* 0x38 */ f32 glint_position;
    /* 0x3C */ s32 glint_delay;
} ScreenGlintDisplayUs;
extern f32 screen_glint_half_width_us, screen_glint_u_offset_us, screen_glint_lift_us;
extern s32 screen_glint_rgba_us;
extern f32 moby_display_corner_u_us, moby_display_corner_v_us;
extern f32 moby_display_corner_u_1_us, moby_display_corner_u_2_us, moby_display_corner_u_3_us, moby_display_corner_v_1_us, moby_display_corner_v_2_us, moby_display_corner_v_3_us;
__asm__(".extern D_U_001D59B0, 4");
__asm__(".extern D_U_001D59B4, 4");
__asm__(".extern D_U_001D59B8, 4");
__asm__(".extern D_U_001D59BC, 4");
__asm__(".extern D_U_001D5948, 4");
__asm__(".extern D_U_001D5958, 4");
extern vu0_v4 D_U_00222500_00383BB0;
extern s32 timer_tick(void *);
extern void func_U_003BEB58_00383BB0(vu0_v4 *, vu0_v4, vu0_v4, f32);
extern void func_U_00388758_00383BB0(vu0_v4 *, vu0_v4, vu0_v4);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 lerp(f32, f32, f32);
extern void fx_quad_draw(void *, s32, s32);
extern s32 rand_int(s32 lo, s32 hi);
/* Draws a textured band across the surface spanned by the four corners, lifted slightly towards
   the camera, and slides it along by the object's speed; probably a glint sweeping over a screen.
   When the band reaches the end it wraps around and waits a random delay, and nothing is drawn
   while that timer runs. */
void draw_screen_glint_us(void *o, void *q, long tex) {
    ScreenGlintDisplayUs *obj = o;
    vu0_v4 *quad = q;
    ScreenGlintPacketUs p;
    vu0_v4 t0, t1;
    vu0_v4 n, d;
    f32 s, dot;
    if (timer_tick(&obj->glint_delay) == 0) {
        return;
    }
    p.c = 0xFF90UL << 32 | 0x260;
    p.tex = tex;
    p.a = 5;
    p.d = 0x8000UL << 24 | 0x44;
    p.rgba[3] = screen_glint_rgba_us;
    p.rgba[2] = screen_glint_rgba_us;
    p.rgba[1] = screen_glint_rgba_us;
    p.rgba[0] = screen_glint_rgba_us;
    t0 = quad[0]; t1 = quad[1];
    func_U_003BEB58_00383BB0(&p.pos[0], t0, t1, obj->glint_position - screen_glint_half_width_us);
    t0 = quad[0]; t1 = quad[1];
    func_U_003BEB58_00383BB0(&p.pos[1], t0, t1, obj->glint_position + screen_glint_half_width_us);
    t0 = quad[2]; t1 = quad[3];
    func_U_003BEB58_00383BB0(&p.pos[2], t0, t1, obj->glint_position - screen_glint_half_width_us);
    t0 = quad[2]; t1 = quad[3];
    func_U_003BEB58_00383BB0(&p.pos[3], t0, t1, obj->glint_position + screen_glint_half_width_us);
    {
        vu0_q q0, q1, q2, q3, y0, y2;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(quad[1]));
        __asm__("lqc2 %0, %1" : "=j"(q0) : "m"(quad[0]));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(quad[2]));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(y0) : "j"(q1), "j"(q0));
        __asm__("lqc2 %0, %1" : "=j"(q3) : "m"(quad[0]));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(y2) : "j"(q2), "j"(q3));
        __asm__("sqc2 %1, %0" : "=m"(t0) : "j"(y0));
        __asm__("sqc2 %1, %0" : "=m"(t1) : "j"(y2));
    }
    func_U_00388758_00383BB0(&n, t0, t1);
    vec_sub_ba(&d, &D_U_00222500_00383BB0, &quad[0]);
    dot = vec3_dot(&n, &d);
    s = screen_glint_lift_us;
    if (!(dot > 0.0f)) {
        s = -s;
    }
    vec_set_length((s32)&n, (s32)&n, s);
    vec_add_ab(&p.pos[0], &p.pos[0], &n);
    vec_add_ab(&p.pos[1], &p.pos[1], &n);
    vec_add_ba(&p.pos[2], &p.pos[2], &n);
    vec_add_ab(&p.pos[3], &p.pos[3], &n);
    p.uv[0][0] = obj->uv_scale_x * moby_display_corner_u_us + 0.5f + screen_glint_u_offset_us;
    p.uv[1][0] = obj->uv_scale_x * moby_display_corner_u_1_us + 0.5f + screen_glint_u_offset_us;
    p.uv[2][0] = obj->uv_scale_x * moby_display_corner_u_2_us + 0.5f - screen_glint_u_offset_us;
    p.uv[3][0] = obj->uv_scale_x * moby_display_corner_u_3_us + 0.5f - screen_glint_u_offset_us;
    p.uv[0][1] = obj->uv_scale_y * lerp(moby_display_corner_v_us, moby_display_corner_v_1_us, obj->glint_position - screen_glint_half_width_us) + 0.5f;
    p.uv[1][1] = obj->uv_scale_y * lerp(moby_display_corner_v_1_us, moby_display_corner_v_us, obj->glint_position - screen_glint_half_width_us) + 0.5f;
    p.uv[2][1] = obj->uv_scale_y * lerp(moby_display_corner_v_2_us, moby_display_corner_v_3_us, obj->glint_position - screen_glint_half_width_us) + 0.5f;
    p.uv[3][1] = obj->uv_scale_y * lerp(moby_display_corner_v_3_us, moby_display_corner_v_2_us, obj->glint_position - screen_glint_half_width_us) + 0.5f;
    fx_quad_draw(&p, 0, 0);
    obj->glint_position += obj->glint_speed;
    if (obj->glint_speed > 0.0f) {
        if (obj->glint_position >= 1.0f - screen_glint_half_width_us) {
            obj->glint_position -= 1.0f;
            obj->glint_delay = rand_int(30, 120);
        }
        if (obj->glint_position < screen_glint_half_width_us) {
            obj->glint_position = screen_glint_half_width_us;
        }
    } else {
        if (obj->glint_position <= screen_glint_half_width_us) {
            obj->glint_position += 1.0f;
            obj->glint_delay = rand_int(30, 120);
        }
        if (obj->glint_position >= 1.0f - screen_glint_half_width_us) {
            obj->glint_position = 1.0f - screen_glint_half_width_us;
        }
    }
}
/* localdecomp:end func_U_00383BB0 */
