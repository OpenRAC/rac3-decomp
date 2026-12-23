#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060C330 */
extern s32 timer_tick(void *);
extern s32 screen_fade_update(s16, s32, s32, s32);
extern s32 mp_transition_step_timer;
extern s16 mp_transition_frame __attribute__((section(".data")));

/* Step callback of a transition screen: ticks its timer and sets the screen fade for the current
   frame of a 250-frame sequence with 12-frame fades. Returns 1 once the timer has run out. */
s32 transition_timed_step_mp(void)
{
    s32 finished = timer_tick(&mp_transition_step_timer) != 0;
    screen_fade_update(mp_transition_frame, 250, 12, 12);
    return finished;
}
/* localdecomp:end func_L39_0060C330 */
