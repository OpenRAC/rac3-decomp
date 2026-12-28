#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/moby.h"


extern vu0_q refractor_sphere_center_us[1] __attribute__((section(".sdata")));

/* localdecomp:start func_L01_00367D38 */
extern vu0_q hero_position_us;
extern struct ScreenState screen_state_us;
extern s32 D_L01_001DFBC0_00367D38;
extern f32 D_L01_001E1CA8_00367D38;
extern vu0_v4 D_L01_001E1CC0_00367D38 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1CD0_00367D38 __attribute__((section(".sdata")));
extern f32 refractor_blend_us;
extern f32 refractor_unfold_segments_us;
extern s32 refractor_flash_timer_us;
extern s32 D_L01_001E1D60;
extern s32 D_L01_001E1D70_00367D38;
extern s32 refractor_beam_state_us;
extern f32 refractor_beam_params_us[];
extern vu0_v4 D_L01_001E2AC0_00367D38;

/* Draw callback of the gadget: the pulsing sphere, a second inner shape while unfolded, the glows
   at the end of the outgoing beam, the incoming beams, a screen flash and a flare quad at the
   muzzle while a countdown runs. */
void refractor_draw_us(struct Moby *obj) {
    extern void gravity_up(void *, void *);
    extern f32 fast_fmod(f32, f32);
    extern f32 fast_sin_us(f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(vu0_q *, vu0_q *, f32);
    extern void fx_ring_fan_us(void *, s32, f32, s32, s32, s32);
    extern void fx_beam_rings_us(void *, void *);
    extern void random_point_near_us(s32, unsigned long);
    extern f32 rand_angle_us(void);
    extern void fx_billboard_us(void *, s32, u32, s32, f32, f32, f32);
    extern void fx_screen_rect_us(s32, s32, s32, s32, long);
    extern void gravity_direction_us(void *, void *, s32);
    extern void fx_quad_setup_us(void *, s32, s32, s32);
    extern void fx_quad_draw_us(void *, s32, s32);
    vu0_v4 p0;
    vu0_v4 pts[4];
    vu0_v4 b;
    vu0_v4 a;
    RefractorFlashQuad q;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    vu0_v4 h;
    vu0_v4 k;
    f32 pulse;
    f32 phase;
    f32 t;
    s32 color;
    s32 n;
    s32 c0;
    s32 c1;

    gravity_up(&hero_position_us, &p0);
    n = refractor_unfold_segments_us;
    pulse = fast_fmod((f32)D_L01_001DFBC0_00367D38, 180.0f) / 180.0f;
    pulse = (fast_sin_us(pulse * DEG_TO_RAD(360.0f)) + 1.0f) * 0.5f;
    color = colour_lerp_us(0x38B43264, 0x38801028, pulse);
    phase = fast_fmod((f32)D_L01_001DFBC0_00367D38, 22.5f) / 22.5f;
    if (refractor_blend_us > 0.0f) {
        color -= (s32)(refractor_blend_us * 24.0f) << 24;
    }
    pts[2] = D_L01_001E1CD0_00367D38;
    vec3_cross_us(&pts[1], &p0, &D_L01_001E1CD0_00367D38);
    vec_set_length_us(&pts[1], &pts[1], 1.0f);
    vec3_cross_us(&pts[0], &D_L01_001E1CD0_00367D38, &pts[1]);
    pts[3] = *(vu0_v4 *)refractor_sphere_center_us;
    vec_scale_us(&pts[0], &pts[0], D_L01_001E1CA8_00367D38);
    vec_scale_us(&pts[1], &pts[1], D_L01_001E1CA8_00367D38);
    vec_scale_us(&pts[2], &pts[2], D_L01_001E1CA8_00367D38);
    fx_ring_fan_us(&pts[0], 0x30, phase, color, n, 1);
    if (obj->state != 4) {
        c0 = 0xB43264;
        c1 = 0x801028;
        if (refractor_blend_us > 0.0f) {
            color = (0x7F - (s32)(refractor_blend_us * 32.0f)) << 24;
            c0 = color + c0;
            c1 = color + c1;
        } else {
            c0 = 0x7FB43264;
            c1 = 0x7F801028;
        }
        color = colour_lerp_us(c0, c1, pulse);
        phase = fast_fmod((f32)D_L01_001DFBC0_00367D38, 16.7999992f) / 16.7999992f;
        vec_neg(&pts[2], &pts[2]);
        vec_neg(&pts[1], &pts[1]);
        vec_scale_us(&pts[3], &D_L01_001E1CD0_00367D38, 0.7f);
        vec_add_ab(&pts[3], &pts[3], &D_L01_001E1CC0_00367D38);
        vec_set_length_us(&pts[0], &pts[0], 0.5f);
        vec_set_length_us(&pts[1], &pts[1], 0.5f);
        vec_set_length_us(&pts[2], &pts[2], 0.5f);
        fx_ring_fan_us(&pts[0], 0x30, phase, color, 4, 1);
    }
    fx_beam_rings_us(&D_L01_001E1D60, refractor_beam_params_us);
    if (refractor_beam_state_us == 1) {
        random_point_near_us(0x47, 0x53001);
        fx_billboard_us(&D_L01_001E1D70_00367D38, 0x39, 0xFFFF2040, 1, 2.0f * refractor_beam_params_us[5], refractor_beam_params_us[5], rand_angle_us());
        fx_billboard_us(&D_L01_001E1D70_00367D38, 0x39, 0x4FFF2040, 1, refractor_beam_params_us[5] * 2.5f, refractor_beam_params_us[5], rand_angle_us());
        fx_billboard_us(&D_L01_001E1D70_00367D38, 0x31, 0x60FF4060, 1, refractor_beam_params_us[5] * 3.0f, refractor_beam_params_us[5], rand_angle_us());
    }
    refractor_incoming_beams_draw(obj, refractor_sphere_center_us);
    if (refractor_flash_timer_us != 0) {
        if (refractor_flash_timer_us >= 0x1D) {
            random_point_near_us(0x42, 0x48);
            fx_screen_rect_us(0, screen_state_us.height, 0, screen_state_us.width, (s32)0x80808080);
        }
        vec_scale_us(&a, &D_L01_001E1CD0_00367D38, 0.75f);
        vec_add_ab(&a, &a, &D_L01_001E1CC0_00367D38);
        gravity_direction_us(&a, &b, 1);
        t = (f32)refractor_flash_timer_us / 30.0f;
        fx_quad_setup_us(&q, 0xB, 4, 0x80);
        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;
        q.rgba[0] = q.rgba[1] = q.rgba[2] = q.rgba[3] = ((s32)(t * 255.0f) << 24) | 0xFFFFFF;
        vec_sub_ba(&d, &a, &D_L01_001E2AC0_00367D38);
        vec_set_length_us(&e, &d, 0.1f);
        vec_add_ba(&f, &D_L01_001E2AC0_00367D38, &e);
        vec3_cross_us(&g, &d, &b);
        vec_set_length_us(&g, &g, 0.08f);
        vec3_cross_us(&h, &g, &d);
        vec_set_length_us(&h, &h, 0.08f);
        vec_add_ba(&k, &f, &h);
        vec_add_ab(&q.pos[0], &k, &g);
        vec_sub_ab(&q.pos[1], &k, &g);
        vec_sub_ab(&k, &f, &h);
        vec_add_ba(&q.pos[2], &k, &g);
        vec_sub_ab(&q.pos[3], &k, &g);
        fx_quad_draw_us(&q, 0, 0);
    }
}
/* localdecomp:end func_L01_00367D38 */
