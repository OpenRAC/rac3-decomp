#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"

/* localdecomp:start func_L04_003CE660 */
void timer_tick(s32);

/* Counts down the frame timer at pvar +0x2F0 and counts up the moby's time in its state (+0x96),
   stopping at 0xFFFF. */
void galactic_ranger_solo_timers_tick(void *moby) {
    u16 state_frames;

    timer_tick((*(s32 *)((u8 *)moby + 0x68)) + 0x2F0);
    state_frames = *(u16 *)((u8 *)moby + 0x96);
    if (state_frames <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (state_frames + 1);
    }
}
/* localdecomp:end func_L04_003CE660 */
