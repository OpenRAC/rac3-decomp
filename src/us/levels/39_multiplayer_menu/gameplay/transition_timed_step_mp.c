#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00609C30 */
extern u8 transition_step_timer_mp_us[] __attribute__((section(".sdata")));
extern s16 D_L39_001FC4E0[];
extern s32 timer_tick_us(void *);
extern void screen_fade_update_us(s32 a0, s32 a1, s32 a2, s32 a3);

/* Calls `screen_fade_update_us` with the first entry of D_L39_001FC4E0 and fixed values 300, 15, 15, and
 * returns whether timer_tick on `transition_step_timer_mp_us` expired. */
s32 transition_timed_step_mp_us(void) {
    s32 r = timer_tick_us(transition_step_timer_mp_us) != 0;
    screen_fade_update_us(D_L39_001FC4E0[1], 300, 15, 15);
    return r;
}
/* localdecomp:end func_L39_00609C30 */
