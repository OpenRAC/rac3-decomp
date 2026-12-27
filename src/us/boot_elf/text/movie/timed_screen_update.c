#include "common.h"
#include "names/us/boot_elf.h"

/*
 * NTSC-U version of `timed_screen_update` in
 * src/boot_elf/text/movie/queue_unseen_transition_cutscene.c: (boot_elf): 250 -> 300; 12 -> 15; 12
 * -> 15.
 */
/* localdecomp:start func_U_003BE6B8 */
extern s16 D_0016C5A2[];
extern s32 timer_tick(s32 *);
void screen_fade_update(s16, s32, s32, s32);
extern u8 timed_screen_frames_left_us;

/* Step callback of the timed screen: counts the timer down and fades in and out over 15 frames.
   Returns 1 when the timer has run out. */
s32 timed_screen_update_boot_us(void) {
    s32 temp_s0;

    temp_s0 = timer_tick(&timed_screen_frames_left_us) != 0;
    screen_fade_update(D_0016C5A2[0], 0x12C, 0xF, 0xF);
    return temp_s0;
}
/* localdecomp:end func_U_003BE6B8 */
