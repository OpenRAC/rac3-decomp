#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_003552F8 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void damage_queue_add_unpushed(struct Moby *, struct Moby *, s32, u8 *, f32);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);
extern void moby_ground_probe(void *);
extern f32 vec_distance_squared(void *, void *);
extern u8 camera_transform_museum[];

/* Late part of the walker's frame: ticks its timers and frame counter, breaks a crate it has
   been touching for 26 frames or more (probably), and probes the ground when the moby is visible
   and within 24 units of a reference point, probably the camera. */
void walker_thrower_post_update(struct Moby *moby) {
    struct WalkerThrowerL24Vars *pvars = moby->pvar;
    struct Moby *crate;

    timer_tick((u8 *)pvars + 0x2D0);
    timer_tick_short((u8 *)pvars + 0x2D4);
    if (moby->state_time <= 0xFFFE) {
        moby->state_time = moby->state_time + 1;
    }
    if (pvars->unk_F0 >= 0x1A) {
        crate = &pvars->crate->bsphere;
        if (crate != 0) {
            if (crate->oclass == 0x1F4) {
                damage_queue_add_unpushed(crate, moby, 0x10000, &crate->position, 10.0f);
            }
        }
    }
    joint_layer_target_scale_by_flag(moby, (u8 *)pvars + 0x240, 2, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_museum, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L24_003552F8 */
