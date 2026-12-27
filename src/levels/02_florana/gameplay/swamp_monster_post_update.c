#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_003516C8 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_florana[];

/* End of frame for the Swamp Monster: counts down two timers, counts frames in the state, drives
   a joint spring and probes the ground when it is within 24 units of the camera. */
void swamp_monster_post_update(struct Moby *moby)
{
    struct SwampMonsterVars *pvars = moby->pvar;
    u16 frames;

    timer_tick(pvars->unk_2D0);
    timer_tick_short(pvars->unk_2D4);
    frames = moby->state_time;
    if (frames <= 0xFFFEu) {
        moby->state_time = frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 3, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_florana, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L02_003516C8 */
