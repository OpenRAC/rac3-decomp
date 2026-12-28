#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/shared_enemies_records.h"

/* localdecomp:start func_L02_003A3110 */
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_bank_to_velocity_us(void *, void *, f32);
extern u8 camera_transform_florana_us[];
extern f32 flying_enemy_bob_amplitude_us, flying_enemy_bob_step_degrees_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0x124];
    /* 0x124 */ f32 unk_124;
} FlyingEnemyEndFrameData;

__asm__(".extern D_L02_001DDD64, 4");
__asm__(".extern D_L02_001DDD68, 4");

/* End-of-frame upkeep for the flying enemy: ticks its two timers and state frame counter, updates
   a joint layer, probes the ground when it is drawn and within 24 units of
   `camera_transform_florana`, bobs it and banks it into its motion. */
void flying_enemy_end_frame_us(struct FlyingEnemyEndRecord *a0)
{
    u8 *p = a0->pvar;
    u16 value;

    timer_tick_us(p + 0x2D0);
    timer_tick_short_us(p + 0x2D4);
    value = a0->state_time;
    if (value <= 0xFFFEu) {
        a0->state_time = value + 1;
    }
    joint_layer_target_scale_by_flag_us(a0, p + 0x240, 1, 1, 2.5f);
    if (a0->in_view != 0) {
        if (vec_distance_squared(camera_transform_florana_us, &a0->position) < 576.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x16;
        }
    }
    moby_bob(a0, p + 0x308, p + 0x30C, flying_enemy_bob_amplitude_us, flying_enemy_bob_step_degrees_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, -1.0f);
    moby_bank_to_velocity_us(a0, p + 0x110, ((FlyingEnemyEndFrameData *)p)->unk_124);
}
/* localdecomp:end func_L02_003A3110 */
