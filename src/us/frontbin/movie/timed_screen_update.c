#include "common.h"
#include "names/us/frontbin.h"

/* localdecomp:start func_U_003B8EF8 */
extern s32 timed_screen_frames_left_us;
__asm__(".extern D_U_001DA340, 16");
extern s16 D_0016C5A2[];

extern s32 timer_tick(s32 *counter);
extern void screen_fade_update(s32 position, s32 duration,
                          s32 fadeIn, s32 fadeOut);

/* Step callback of the timed screen: counts the timer down and fades in and out over 15 frames.
   Returns 1 when the timer has run out. */
s32 timed_screen_update_us(void) {
    s32 complete;

    complete = timer_tick(&timed_screen_frames_left_us) != 0;
    screen_fade_update(D_0016C5A2[0], 300, 15, 15);
    return complete;
}
/* localdecomp:end func_U_003B8EF8 */
