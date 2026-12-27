#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003A0D40 */
extern void moby_play_sound(s32 a0, s32 a1, struct Moby *a2);
extern void moby_killed(struct Moby *a0, s32 a1, s32 a2);
/*
 * Death handling: plays the moby's sound 0, clears the word, records the kill and clears flag
 * 0x20.
 */
void splitter_small_die(struct Moby *moby) {
    moby_play_sound(0, 0, moby);
    moby->parent = 0;
    moby_killed(moby, 0, 3);
    moby->mode_flags &= ~0x20;
}
/* localdecomp:end func_L08_003A0D40 */
