#include "common.h"
#include "names/us/boot_elf.h"

/* Adapted from the PAL draft in nonmatching/frontbin/func_003C1728.c. */
/* localdecomp:start func_U_003C19D8 */
typedef struct {
    u8 pad00[0x30];
    f32 f30;
    s32 f34, f38, f3C, f40, f44, f48, f4C;
    f32 f50;
    u8 pad54[0xC];
    u8 f60;
} ResultsScreenState;
extern ResultsScreenState results_screen_state_us[];
extern s32 results_tally_sound_interval_us;
extern f32 results_panel_angle_step_us;
extern u8 *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern void screen_sound_play(s32);
extern s32 timer_tick(void *);
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern s32 level_load_is_done(void);
extern void screen_sound_set_volume(s32, f32);
extern f32 angle_add(f32, f32);

s32 results_screen_update_us(void)
{
    s32 done = 0;

    if (results_screen_state_us->f60 == 0) {
        screen_sound_play(2);
        results_screen_state_us->f60 = 1;
    }
    if (results_screen_state_us->f40) {
        switch (results_screen_state_us->f48) {
        case 0:
            results_screen_state_us->f30 = 1.0f - (f32)results_screen_state_us->f4C / 60.0f;
            if (timer_tick(&results_screen_state_us->f4C)) {
                results_screen_state_us->f48 = 1;
                results_screen_state_us->f4C = 90;
            }
            break;
        case 1:
            if (timer_tick(&results_screen_state_us->f4C)) {
                results_screen_state_us->f48 = 2;
                results_screen_state_us->f4C = results_screen_state_us->f34 * 4;
            }
            break;
        case 2:
            results_screen_state_us->f30 = 1.0f;
            if ((results_screen_state_us->f34 * 4 - results_screen_state_us->f4C) % results_tally_sound_interval_us == 0) {
                screen_sound_play(0);
            }
            if (timer_tick(&results_screen_state_us->f4C)) {
                results_screen_state_us->f48 = 3;
                results_screen_state_us->f4C = 90;
                screen_sound_play(1);
            }
            break;
        case 3:
            results_screen_state_us->f30 = 1.0f;
            if (timer_tick(&results_screen_state_us->f4C)) {
                results_screen_state_us->f48 = 4;
                results_screen_state_us->f4C = 120;
            }
            if (*(u32 *)(hero_pad_us + 0x1C4) & 0x40) {
                results_screen_state_us->f4C = 0;
            }
            break;
        case 4:
            if (level_load_past_step_2()) {
                screen_sound_banks_unload();
            }
            if (level_load_is_done()) {
                if (timer_tick(&results_screen_state_us->f4C)) {
                    results_screen_state_us->f48 = 5;
                    results_screen_state_us->f4C = 60;
                }
            }
            break;
        case 5:
            done = (timer_tick(&results_screen_state_us->f4C) == 1);
            results_screen_state_us->f30 = (f32)results_screen_state_us->f4C / 60.0f;
            screen_sound_set_volume(2, results_screen_state_us->f30);
            break;
        }
    } else {
        switch (results_screen_state_us->f48) {
        case 0:
            results_screen_state_us->f30 = 1.0f - (f32)results_screen_state_us->f4C / 60.0f;
            if (timer_tick(&results_screen_state_us->f4C)) {
                results_screen_state_us->f48 = 1;
                results_screen_state_us->f4C = 120;
            }
            break;
        case 1:
            results_screen_state_us->f30 = 1.0f;
            if (level_load_is_done()) {
                if (timer_tick(&results_screen_state_us->f4C)) {
                    results_screen_state_us->f48 = 2;
                    results_screen_state_us->f4C = 60;
                }
            }
            break;
        case 2:
            if (timer_tick(&results_screen_state_us->f4C) == 1) {
                done = 1;
            }
            results_screen_state_us->f30 = (f32)results_screen_state_us->f4C / 60.0f;
            break;
        }
        results_screen_state_us->f50 = angle_add(results_screen_state_us->f50, results_panel_angle_step_us);
    }
    return done;
}
/* localdecomp:end func_U_003C19D8 */
