#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L08_003A3B20 */

extern u8 camera_position[];

extern void timer_tick(void *p);
extern void timer_tick_short(void *p);
extern void joint_layer_target_scale_by_flag(void *moby, void *p, s32 a, s32 b, f32 f);
extern f32 vec_distance_squared(void *a, void *b);
extern void moby_ground_probe(void *moby);

/* Ticks two timers and a frame counter, drives a joint scale layer and, while the moby is drawn
   and within 32 units of the point at `camera_position` (probably the camera), probes the ground
   under it. */
void aquatos_scaled_prop_update(struct Moby *moby) {
    u8 *pvars = moby->pvar;
    timer_tick(pvars + 780);
    timer_tick_short(pvars + 796);
    if (moby->state_time < 0xFFFF) {
        moby->state_time++;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 576, 3, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, (u8 *)&moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 30;
        }
    }
}
/* localdecomp:end func_L08_003A3B20 */
