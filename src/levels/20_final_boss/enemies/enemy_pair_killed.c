#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003FB120 */
void moby_remove(s32);
void moby_killed(void *, s32, s32);
s32 class_sound_play(s32, s32, s32, s32);

/* Death of the two-moby enemy: plays a sound of class 0x1E00, removes the partner moby and
   awards the kill. */
void enemy_pair_killed(struct Moby *moby) {
    struct EnemyPairVars *pvars;

    pvars = moby->pvar;
    class_sound_play(0, 0, moby, 0x1E00);
    moby_remove(((s32)pvars->part));
    pvars->unk_240 = 0;
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L20_003FB120 */

/* localdecomp:start func_L20_003FB180 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);

/* Ticks the enemy's two timers and frame counter and updates one of its joint layers. */
void enemy_pair_frame_end(struct Moby *moby) {
    struct EnemyPairVars *pvars;
    u32 frames;

    pvars = moby->pvar;
    timer_tick(&pvars->timer_2E0);
    timer_tick_short(pvars->unk_2E4);
    frames = moby->state_time;
    if (frames <= 0xFFFE) {
        moby->state_time = frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 0, 1, 2.5f);
}
/* localdecomp:end func_L20_003FB180 */
