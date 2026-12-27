#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L20_003B24B0 */
void moby_killed(s32, s32, s32);
void message_show(s32, s32, s32);

/* Calls message_show with no text (probably to clear the message) and then moby_killed for the
   moby. */
void final_boss_killed(s32 moby) {
    message_show(-1, -1, 0);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L20_003B24B0 */

/* declarations `final_boss_tick`'s C had before it in L20_003AF880.c */
extern void final_boss_tick(struct Moby *);
/* localdecomp:start func_L20_003B24F0 */
/* donor: rac2 func_L06_00443E18 (matched there), renamed and adapted to rac3 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);

/*
 * Per-frame bookkeeping for the boss: ticks its two countdown timers, advances the frame counter
 * (stopping at 0xFFFF) and updates the scale of a joint, 2.5 while a global flag is set (probably
 * a cheat).
 */
void final_boss_tick(struct Moby *moby)
{
    struct VarsRecord *pvars = moby->pvar;
    u32 frame_count;

    timer_tick(pvars->unk_2D0);
    timer_tick_short(pvars->unk_2D4);
    frame_count = moby->state_time;
    if (frame_count <= 0xFFFE)
        moby->state_time = frame_count + 1;
    joint_layer_target_scale_by_flag(moby, &pvars->layer, 0, 1, 2.5f);
}
/* localdecomp:end func_L20_003B24F0 */
