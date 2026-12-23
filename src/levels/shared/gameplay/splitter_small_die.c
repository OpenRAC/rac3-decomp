#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003A0D40 */
extern void moby_play_sound(s32 a0, s32 a1, u8 *a2);
extern void moby_killed(u8 *a0, s32 a1, s32 a2);
/* Death handling: plays the moby's sound 0, clears the word at +0xB8, records the kill and
   clears flag 0x20. */
void splitter_small_die(u8 *moby) {
    moby_play_sound(0, 0, moby);
    *(s32 *)(moby + 184) = 0;
    moby_killed(moby, 0, 3);
    *(u16 *)(moby + 52) &= ~0x20;
}
/* localdecomp:end func_L08_003A0D40 */
