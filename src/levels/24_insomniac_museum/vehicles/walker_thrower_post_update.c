#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_003552F8 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void damage_queue_add_unpushed(u8 *, u8 *, s32, u8 *, f32);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);
extern void moby_ground_probe(void *);
extern f32 vec_distance_squared(void *, void *);
extern u8 camera_transform_museum[];

/* Late part of the walker's frame: ticks its timers and frame counter, breaks a crate it has
   been touching for 26 frames or more (probably), and probes the ground when the moby is visible
   and within 24 units of a reference point, probably the camera. */
void walker_thrower_post_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *crate;

    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    if (*(s32 *)(pvars + 0xF0) >= 0x1A) {
        crate = *(u8 **)(pvars + 0xF4);
        if (crate != 0) {
            if (*(s16 *)(crate + 0xAA) == 0x1F4) {
                damage_queue_add_unpushed(crate, moby, 0x10000, crate + 0x10, 10.0f);
            }
        }
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x240, 2, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_museum, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L24_003552F8 */
