#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003516C8 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_florana[];

/* End of frame for the Swamp Monster: counts down two timers, counts frames in the state, drives
   a joint spring and probes the ground when it is within 24 units of the camera. */
void swamp_monster_post_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 frames;

    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    frames = *(u16 *)(moby + 0x96);
    if (frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x240, 3, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_florana, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L02_003516C8 */
