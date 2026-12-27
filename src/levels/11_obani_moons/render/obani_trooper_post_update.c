#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

/* localdecomp:start func_L11_003AB590 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(struct Moby *);
extern u8 game_cameras[];

/* Moby update: ticks the two timers at pvar +0x2D0 and +0x2D4, counts frames at moby +0x96 and
   drives the joint layer at pvar +0x240 towards scale 2.5. While the moby is drawn and within 32
   units of the camera it also probes the ground under it. */
void obani_trooper_post_update(struct Moby *moby)
{
    struct ObaniTrooperVars *vars = moby->pvar;
    u16 frames;

    timer_tick(&vars->timer_2D0);
    timer_tick_short(vars->unk_2D4);
    frames = moby->state_time;
    if (frames <= 0xFFFEu) {
        moby->state_time = frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, vars->layer, 1, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(game_cameras, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 30;
        }
    }
}
/* localdecomp:end func_L11_003AB590 */
