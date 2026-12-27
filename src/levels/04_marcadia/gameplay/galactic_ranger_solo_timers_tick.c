#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003CE660 */
void timer_tick(s32);

/*
 * Counts down the frame timer at pvar +0x2F0 and counts up the moby's time in its state, stopping
 * at 0xFFFF.
 */
void galactic_ranger_solo_timers_tick(struct Moby *moby) {
    u16 state_frames;

    timer_tick(((s32)moby->pvar) + 0x2F0);
    state_frames = moby->state_time;
    if (state_frames <= 0xFFFEU) {
        moby->state_time = (u16) (state_frames + 1);
    }
}
/* localdecomp:end func_L04_003CE660 */
