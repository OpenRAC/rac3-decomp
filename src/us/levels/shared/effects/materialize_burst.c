#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
extern void vec_scale_us(void *, void *, f32);
extern void materialize_burst_us(struct Moby *);


/* localdecomp:start func_L01_003407A0 */
#include "vu0.h"
__asm__(".extern D_L01_001DD1C8, 8");
__asm__(".extern D_L01_001DD1D0, 8");
__asm__(".extern D_L01_001DD1D8, 8");
__asm__(".extern D_L01_001DD1E0_003407A0, 8");
extern MaterializeFloatRange materialize_burst_speed_range_us;
extern MaterializeIntRange materialize_burst_life_range_us;
extern MaterializeIntRange materialize_burst_color_range_us;
extern MaterializeFloatRange D_L01_001DD1E0_003407A0;
extern MaterializeFloatRange materialize_burst_angle_step_range_us[];
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern s32 rand_below_us(s32);
extern void particle_spawn_drift(void *, void *, s32, s32, u8, s32, s32, s32, f32);
/* Throws 32 pairs of drifting particles outward in a ring from half a unit above the moby, with
   random speed, color and lifetime. */
void materialize_burst_us(struct Moby *obj) {
    vu0_v4 pos;
    s32 i;
    s32 lifetime, color;
    f32 angle = 0.0f;
    f32 r;
    pos = obj->position;
    pos.z += 0.5f;
    {
    MaterializeFloatRange radius = { materialize_burst_speed_range_us.world_size * 0.0166666675f, materialize_burst_speed_range_us.world_size2 * 0.0166666675f };
    MaterializeFloatRange angleRange = materialize_burst_angle_step_range_us[0];
    vu0_v4 vel;
    i = 31;
    do {
        i--;
        lifetime = (rand_int_us(materialize_burst_life_range_us.lo, materialize_burst_life_range_us.hi));
        color = colour_lerp_us(materialize_burst_color_range_us.lo, materialize_burst_color_range_us.hi, rand_range_us(0.0f, 1.0f));
        r = rand_range_us(radius.world_size, radius.world_size2);
        vel.x = fast_cos_us(angle) * r;
        vel.y = fast_sin_us(angle) * r;
        vel.z = 0.0f;
        angle = angle_add_us(angle, rand_range_us(angleRange.world_size, angleRange.world_size2));
        particle_spawn_drift(&pos, &vel, color, lifetime, rand_below_us(255), 0, 64, 0, D_L01_001DD1E0_003407A0.world_size);
        vec_scale_us(&vel, &vel, 0.8f);
        particle_spawn_drift(&pos, &vel, color, lifetime, rand_below_us(255), 0, 64, 0, D_L01_001DD1E0_003407A0.world_size2);
    } while (i >= 0);
    }
}
/* localdecomp:end func_L01_003407A0 */
