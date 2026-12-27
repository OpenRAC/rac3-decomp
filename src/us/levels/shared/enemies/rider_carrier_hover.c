#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `rider_carrier_hover` in src/levels/shared/enemies/tyhrranoid_saucer_update.c:
 * timestep 1/60 for 0.02, the $gp data 0x40 later.
 */
/* localdecomp:start func_L01_003A9E48 */
extern f32 rider_carrier_hover_ramp_step_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE480, 4");
extern f32 rider_carrier_aim_tolerance __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3EC, 4");
extern f32 rider_carrier_look_ahead_min __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3E8, 4");
extern f32 rider_carrier_pitch_speed __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3F8, 4");
extern f32 rider_carrier_tilt_angle_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3FC, 4");
extern f32 rider_carrier_tilt_rate_first_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE400, 4");
extern f32 rider_carrier_pitch_limit __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3F0, 4");
extern f32 rider_carrier_pitch_accel __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3F4, 4");
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
/* Computes the carrier's hover motion for this frame: a height offset and two tilt angles from
   three advancing phases, scaled by a strength that ramps up to 1 outside state 2. */
void rider_carrier_hover_us(struct Moby *object, CarrierHoverState *state, f32 *x, f32 *y, f32 *z) {
    f32 radians;
    f32 timestep;
    if (object->state == 2) {
        *x = 0;
        *y = 0;
        *z = 0;
    } else if (state->strength < 1.0f) {
        state->strength += rider_carrier_hover_ramp_step_us;
        if (state->strength > 1.0f)
            state->strength = 1.0f;
    }
    radians = 0.01745329238474369f;
    timestep = 0.01666666753590107f;
    state->a = angle_add_us(state->a, rider_carrier_aim_tolerance * radians * timestep);
    *x = fast_sin_us(state->a) * rider_carrier_look_ahead_min * state->strength;
    { f32 sb = fast_sin_us(state->b);
      f32 sc = fast_sin_us(state->c);
      *y = rider_carrier_pitch_speed * sb * sc * 1.5f * state->strength; }
    { f32 sb = fast_sin_us(state->b);
      f32 cc = fast_cos_us(state->c);
      *z = rider_carrier_pitch_speed * sb * cc * state->strength; }
    state->b = angle_add_us(state->b, rider_carrier_tilt_angle_us * radians * timestep);
    state->c = angle_add_us(state->c, rider_carrier_tilt_rate_first_us * radians * timestep);
    *z += fast_sin_us(state->a + rider_carrier_pitch_limit) * rider_carrier_pitch_accel * state->strength;
}
/* localdecomp:end func_L01_003A9E48 */
