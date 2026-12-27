#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "structs/render_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_0035F7B8 */

extern char camera_transform_koros[];
extern void timer_tick(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(struct Moby *);

/* Housekeeping each frame: ticks two timers and the moby's age counter, drives the joint layer,
   and if the byte at 0x31 is set and the moby is within 32 units of the point at `camera_transform_koros`,
   probes the ground and sets the byte at 0x6F to 30. */
void battledrone_tick(struct Moby *moby) {
    char *pvars = moby->pvar;

    timer_tick(pvars + 724);
    timer_tick(pvars + 728);
    if (moby->state_time < 0xFFFF) {
        moby->state_time++;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 576, 1, 1, 2.5f);
    if (moby->in_view != 0 && vec_distance_squared(camera_transform_koros, (u8 *)&moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 30;
    }
}
/* localdecomp:end func_L14_0035F7B8 */
