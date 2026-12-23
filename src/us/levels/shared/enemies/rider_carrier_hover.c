#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003AB5D0 (src/levels/shared/L01_003A4970.c): timestep 1/60 for 0.02, the $gp data 0x40 later */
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
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
typedef struct { u8 pad0[0xC44]; f32 strength; u8 padC48[0xD00-0xC48]; f32 a, b, c; } CarrierHoverState;
void rider_carrier_hover(u8 *object, CarrierHoverState *state, f32 *x, f32 *y, f32 *z) {
    f32 radians;
    f32 timestep;
    if (object[0x20] == 2) {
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
    state->a = func_00389380(state->a, rider_carrier_aim_tolerance * radians * timestep);
    *x = func_00388978(state->a) * rider_carrier_look_ahead_min * state->strength;
    { f32 sb = func_00388978(state->b);
      f32 sc = func_00388978(state->c);
      *y = rider_carrier_pitch_speed * sb * sc * 1.5f * state->strength; }
    { f32 sb = func_00388978(state->b);
      f32 cc = func_00388960(state->c);
      *z = rider_carrier_pitch_speed * sb * cc * state->strength; }
    state->b = func_00389380(state->b, rider_carrier_tilt_angle_us * radians * timestep);
    state->c = func_00389380(state->c, rider_carrier_tilt_rate_first_us * radians * timestep);
    *z += func_00388978(state->a + rider_carrier_pitch_limit) * rider_carrier_pitch_accel * state->strength;
}
/* localdecomp:end func_L01_003A9E48 */
