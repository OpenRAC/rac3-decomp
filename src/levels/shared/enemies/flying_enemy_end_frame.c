#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"


/* localdecomp:start func_L02_003A5030 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_bank_to_velocity(void *, void *, f32);
extern u8 camera_transform_florana[];
extern f32 flying_enemy_bob_amplitude, flying_enemy_bob_step_degrees;
__asm__(".extern D_L02_001DDD24, 4");
__asm__(".extern D_L02_001DDD28, 4");

/* End-of-frame upkeep for the flying enemy: ticks its two timers and state frame counter,
   updates a joint layer, probes the ground when it is drawn and within 24 units of
   `camera_transform_florana`, bobs it and banks it into its motion. */
void flying_enemy_end_frame(struct Moby *moby)
{
    struct FlyingEnemyEndFrameVars *vars = moby->pvar;
    u16 state_frames;

    timer_tick((u8 *)vars + 0x2D0);
    timer_tick_short((u8 *)vars + 0x2D4);
    state_frames = moby->state_time;
    if (state_frames <= 0xFFFEu) {
        moby->state_time = state_frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, (u8 *)vars + 0x240, 1, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_florana, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    moby_bob(moby, (u8 *)vars + 0x308, (u8 *)vars + 0x30C, flying_enemy_bob_amplitude, flying_enemy_bob_step_degrees * 0.017453292f * 0.020000001f, -1.0f);
    moby_bank_to_velocity(moby, vars->velocity, vars->turn_rate);
}
/* localdecomp:end func_L02_003A5030 */
