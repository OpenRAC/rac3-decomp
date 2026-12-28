#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/pad.h"
#include "structs/ui_types.h"

/* localdecomp:start func_U_003C19D8 */
extern ResultsScreenPanel results_screen_state_us[];
extern s32 results_tally_sound_interval_us;
extern f32 results_panel_angle_step_us;
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
#ifdef VERSION_KR
__asm__(".extern D_U_001D90C4, 4");
__asm__(".extern D_U_001D9074, 4");
#endif
extern void screen_sound_play(s32);
extern s32 timer_tick(void *);
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern s32 level_load_is_done(void);
extern void screen_sound_set_volume(s32, f32);
extern f32 angle_add(f32, f32);

/*
 * Advances the panel at `results_screen_state` by one tick through its fade-in, hold, counting and
 * fade-out phases (the phase is, its countdown). Returns 1 when the panel has finished.
 */
s32 results_screen_update_us(void)
{
    s32 done = 0;

    if (results_screen_state_us->unk_60 == 0) {
        screen_sound_play(2);
        results_screen_state_us->unk_60 = 1;
    }
    if (results_screen_state_us->unk_40) {
        switch (results_screen_state_us->state) {
        case 0:
            results_screen_state_us->unk_30 = 1.0f - (f32)results_screen_state_us->unk_4C / 60.0f;
            if (timer_tick(&results_screen_state_us->unk_4C)) {
                results_screen_state_us->state = 1;
                results_screen_state_us->unk_4C = 90;
            }
            break;
        case 1:
            if (timer_tick(&results_screen_state_us->unk_4C)) {
                results_screen_state_us->state = 2;
                results_screen_state_us->unk_4C = results_screen_state_us->unk_34 * 4;
            }
            break;
        case 2:
            results_screen_state_us->unk_30 = 1.0f;
            if ((results_screen_state_us->unk_34 * 4 - results_screen_state_us->unk_4C) % results_tally_sound_interval_us == 0) {
                screen_sound_play(0);
            }
            if (timer_tick(&results_screen_state_us->unk_4C)) {
                results_screen_state_us->state = 3;
                results_screen_state_us->unk_4C = 90;
                screen_sound_play(1);
            }
            break;
        case 3:
            results_screen_state_us->unk_30 = 1.0f;
            if (timer_tick(&results_screen_state_us->unk_4C)) {
                results_screen_state_us->state = 4;
                results_screen_state_us->unk_4C = 120;
            }
            if (hero_pad_us->menu_pressed & 0x40) {
                results_screen_state_us->unk_4C = 0;
            }
            break;
        case 4:
            if (level_load_past_step_2()) {
                screen_sound_banks_unload();
            }
            if (level_load_is_done()) {
                if (timer_tick(&results_screen_state_us->unk_4C)) {
                    results_screen_state_us->state = 5;
                    results_screen_state_us->unk_4C = 60;
                }
            }
            break;
        case 5:
            done = (timer_tick(&results_screen_state_us->unk_4C) == 1);
            results_screen_state_us->unk_30 = (f32)results_screen_state_us->unk_4C / 60.0f;
            screen_sound_set_volume(2, results_screen_state_us->unk_30);
            break;
        }
    } else {
        switch (results_screen_state_us->state) {
        case 0:
            results_screen_state_us->unk_30 = 1.0f - (f32)results_screen_state_us->unk_4C / 60.0f;
            if (timer_tick(&results_screen_state_us->unk_4C)) {
                results_screen_state_us->state = 1;
                results_screen_state_us->unk_4C = 120;
            }
            break;
        case 1:
            results_screen_state_us->unk_30 = 1.0f;
            if (level_load_is_done()) {
                if (timer_tick(&results_screen_state_us->unk_4C)) {
                    results_screen_state_us->state = 2;
                    results_screen_state_us->unk_4C = 60;
                }
            }
            break;
        case 2:
            if (timer_tick(&results_screen_state_us->unk_4C) == 1) {
                done = 1;
            }
            results_screen_state_us->unk_30 = (f32)results_screen_state_us->unk_4C / 60.0f;
            break;
        }
        results_screen_state_us->angle = angle_add(results_screen_state_us->angle, results_panel_angle_step_us);
    }
    return done;
}
/* localdecomp:end func_U_003C19D8 */
