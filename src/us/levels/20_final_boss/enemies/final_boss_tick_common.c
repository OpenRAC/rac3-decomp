#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/final_boss_records.h"

/* localdecomp:start func_L20_003D5268 */
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 D_L20_001E2E80_003D5268[];

/* Per-frame housekeeping for the boss: ticks its timers and age counter, drives its joint layers,
   and probes the ground under it while it is drawn and within 90 units of the camera. */
void final_boss_tick_common_us(struct FinalBossTickRecord *a0) {
    u8 *v = a0->pvar;

    timer_tick_us(v + 0x2D0);
    timer_tick_short_us(v + 0x2D4);
    timer_tick_us(v + 0x664);
    if (a0->counter < 0xFFFF) {
        a0->counter += 1;
    }
    joint_layer_target_scale_by_flag_us(a0, v + 0x240, 10, 1, 2.5f);
    if (a0->in_view != 0) {
        if (vec_distance_squared(D_L20_001E2E80_003D5268, &a0->unk_10) < 8100.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x54;
        }
    }
    joint_layer_drive(a0, v + 0x330, 4, 0.03f, 0.3f);
    joint_layer_drive(a0, v + 0x3B0, 5, 0.03f, 0.3f);
    joint_layer_drive(a0, v + 0x430, 6, 0.03f, 0.3f);
    joint_layer_drive(a0, v + 0x4B0, 7, 0.03f, 0.3f);
    joint_layer_drive(a0, v + 0x530, 8, 0.03f, 0.3f);
}
/* localdecomp:end func_L20_003D5268 */
