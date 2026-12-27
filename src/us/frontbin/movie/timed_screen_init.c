#include "common.h"
#include "names/us/frontbin.h"

/*
 * NTSC-U version of `timed_screen_init` in src/frontbin/movie/queue_unseen_transition_cutscene.c:
 * (frontbin): 5 -> 6; 250 -> 300.
 */
/* localdecomp:start func_U_003B8EC0 */
extern void screen_chunk_load(s32, s32);
extern void fade_to_black(s32);
extern s32 timed_screen_frames_left_us;
__asm__(".extern D_U_001DA340, 16");
/* Init callback of a timed screen: resets the level state and starts a 300-frame timer. Returns
   1. */
s32 timed_screen_init(void) {
    screen_chunk_load(0, 0);
    fade_to_black(6);
    timed_screen_frames_left_us = 300;
    return 1;
}
/* localdecomp:end func_U_003B8EC0 */
