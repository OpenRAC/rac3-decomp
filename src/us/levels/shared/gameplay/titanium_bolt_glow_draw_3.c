#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

extern void titanium_bolt_glow_draw_us(struct Moby *);

/* localdecomp:start func_L02_00325D78 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 rotation[4];
    /* 0x30 */ f32 rotation_speed[4];
    /* 0x40 */ s32 pulse_timer[4];
    /* 0x50 */ f32 size[4];
} TitaniumBoltGlowVars;

extern vu0_v4 D_L02_001E1300_00325D78;
extern s32 titanium_bolt_glow_colour_a_us;
__asm__(".extern D_L02_001DC94C, 4");
extern s32 titanium_bolt_glow_colour_b_us;
__asm__(".extern D_L02_001DC950, 4");
extern s32 titanium_bolt_glow_blend_flag_us;
__asm__(".extern D_L02_001DC954, 4");
extern s32 D_L02_001DC958_00325D78;
__asm__(".extern D_L02_001DC958_00325D78, 4");
extern void vec_scale_us(void *, void *, float);
extern void moby_point_position_us(void *, int, void *);
extern float moby_anim_frame_number(void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Draws the bolt's four glow sprites on a line pointing away from the camera, turning each one
   and pulsing its color between two values. Outside state 1 the glow shrinks as the moby's
   animation advances. */
void titanium_bolt_glow_draw_us(struct Moby *a0) {
    vu0_v4 d;
    vu0_v4 v10;
    vu0_v4 e;
    TitaniumBoltGlowVars *st;
    f32 mul;
    s32 i;

    mul = 1.0f;
    st = a0->pvar;
    if (a0->state == 1) {
        vec_scale_us(&v10, a0, 0.0009765625f);
    } else {
        moby_point_position_us(a0, 0, &v10);
        mul = (160.0f - moby_anim_frame_number(a0)) / 160.0f * 5.0f;
        if (1.0f < mul) {
            mul = 1.0f;
        }
    }
    vec_sub_ba(&d, &D_L02_001E1300_00325D78, &v10);
    vec_set_length_us(&d, &d, -0.3f);
    vec_set_length_us(&e, &d, 0.1f);
    vec_add_ab(&d, &d, &v10);
    for (i = 0; i < 4; i++) {
        st->rotation[i] = st->rotation[i] + st->rotation_speed[i];
        if (st->rotation[i] >= 255.0f) {
            st->rotation[i] = st->rotation[i] - 255.0f;
        } else if (st->rotation[i] <= 0.0f) {
            st->rotation[i] = st->rotation[i] + 255.0f;
        }
        if (timer_tick_us(&st->pulse_timer[i]) != 0) {
            st->pulse_timer[i] = 0xFF;
        }
        particle_spawn_still_us(&d, colour_lerp_us(titanium_bolt_glow_colour_a_us, titanium_bolt_glow_colour_b_us, fabs_asm(0.5f - (f32)(0xFF - st->pulse_timer[i]) / 255.0f)),
                          (s32)st->rotation[i] & 0xFF, D_L02_001DC958_00325D78, titanium_bolt_glow_blend_flag_us, 2, 0, 0, st->size[i] * mul);
        vec_add_ab(&d, &d, &e);
    }
}
/* localdecomp:end func_L02_00325D78 */
