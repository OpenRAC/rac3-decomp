#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/option_toggle_widescreen.h"
#include "structs/shared_gameplay_records.h"
#include "structs/ui_types.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L01_00491290 */
extern u8 display_is_50hz[];
extern s32 level_sound_play(s32, s32, s32);
extern s32 snd_queue_command_0b(s32);
/* Options row handler: on left, right or Cross toggles the setting at +8 and sends its new value
   to the sound server (probably stereo or mono). */
void option_toggle_sound_mode(s32 buttons) {
    if (buttons & (0xA000 | PAD_CONFIRM)) {
        struct DisplayIs50hz *settings;
        level_sound_play(4, 0, 0);
        settings = (struct DisplayIs50hz *)display_is_50hz;
        settings->unk_08 = settings->unk_08 == 0;
        snd_queue_command_0b(settings->unk_08 ^ 1);
    }
}
/* localdecomp:end func_L01_00491290 */

/* localdecomp:start func_L01_004912D8 */
/* Options row handler: on left, right or Cross flips the settings byte at +6. */
void option_toggle_byte_6(s32 buttons) {
    if (buttons & (0xA000 | PAD_CONFIRM)) {
        struct DisplayIs50hz *settings = display_is_50hz;
        settings->unk_06 = settings->unk_06 == 0;
        level_sound_play(4, 0, 0);
    }
}
/* localdecomp:end func_L01_004912D8 */

/* localdecomp:start func_L01_00491318 */
extern s32 level_sound_play(s32 a0, s32 a1, s32 a2);
/*
 * Options slider handler: left and right lower or raise the setting by 30, held within 0 to 1024
 * (probably a volume).
 */
void option_slide_volume_c(s32 buttons) {
    s32 level;
    if (buttons & 0x8000) {
        struct DisplayIs50hz *settings = &(*(struct DisplayIs50hz *)&display_is_50hz);
        level = settings->unk_0C - 30;
        settings->unk_0C = (level < 0) ? 0 : level;
    } else if (buttons & 0x2000) {
        struct DisplayIs50hz *settings = &(*(struct DisplayIs50hz *)&display_is_50hz);
        level = settings->unk_0C + 30;
        settings->unk_0C = (level > 1024) ? 1024 : level;
    }
    level_sound_play(3, 0, 0);
}
/* localdecomp:end func_L01_00491318 */

/* localdecomp:start func_L01_00491390 */
/*
 * Options slider handler: left and right lower or raise the setting by 30, held within 0 to 1024
 * (probably a volume).
 */
void option_slide_volume_10(s32 buttons) {
    s32 level;
    if (buttons & 0x8000) {
        struct DisplayIs50hz *settings = &(*(struct DisplayIs50hz *)&display_is_50hz);
        level = settings->unk_10 - 30;
        settings->unk_10 = (level < 0) ? 0 : level;
    } else if (buttons & 0x2000) {
        struct DisplayIs50hz *settings = &(*(struct DisplayIs50hz *)&display_is_50hz);
        level = settings->unk_10 + 30;
        settings->unk_10 = (level > 1024) ? 1024 : level;
    }
    level_sound_play(3, 0, 0);
}
/* localdecomp:end func_L01_00491390 */

/* localdecomp:start func_L01_00491408 */
/* Options row handler: on left, right or Cross flips the settings byte at +5. */
void option_toggle_byte_5(s32 buttons) {
    if (buttons & (0xA000 | PAD_CONFIRM)) {
        struct DisplayIs50hz *settings;
        level_sound_play(4, 0, 0);
        settings = display_is_50hz;
        settings->unk_05 = settings->unk_05 == 0;
    }
}
/* localdecomp:end func_L01_00491408 */

/* localdecomp:start func_L01_00491448 */
/* Options row handler: on left, right or Cross flips the settings byte at +4. */
void option_toggle_byte_4(s32 buttons) {
    if (buttons & (0xA000 | PAD_CONFIRM)) {
        struct DisplayIs50hz *settings;
        level_sound_play(4, 0, 0);
        settings = display_is_50hz;
        settings->unk_04 = settings->unk_04 == 0;
    }
}
/* localdecomp:end func_L01_00491448 */

/* localdecomp:start func_L01_00491488 */
extern void view_projection_setup(void);
/* Options row handler: on left, right or Cross toggles the widescreen setting and recomputes the
   view projection. */
void option_toggle_widescreen(s32 buttons) {
    if (buttons & (0xA000 | PAD_CONFIRM)) {
        struct DisplayIs50hz *settings;
        level_sound_play(3, 0, 0);
        settings = display_is_50hz;
        settings->unk_AD = settings->unk_AD == 0;
        view_projection_setup();
    }
}
/* localdecomp:end func_L01_00491488 */

/* localdecomp:start func_L01_004914D0 */
extern void pause_options_start(void);
extern void pause_options_stop(void);
extern void pause_options_update(s32);
extern void pause_options_pre_draw(void);
extern void pause_options_post_draw(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 pause_options_screen_ready_0;
extern s32 pause_options_screen_ready_1;
extern s32 pause_options_screen_ready_2;
extern s32 pause_options_screen_ready_3;
extern s32 pause_options_screen_context_0[2];
extern s32 pause_options_screen_context_1[2];
extern s32 pause_options_screen_context_2[2];
extern s32 pause_options_screen_context_3[2];
extern PauseOptionsScreenTable pause_options_screens[];
/* Returns the pause options menu's screen record for a GUI context (0 to 3), constructing all
   four on first use. */
s32 pause_options_menu_get(s32 context) {
    PauseOptionsScreenTable screens;
    if (pause_options_screen_ready_0 == 0) {
        gui_screen_init(pause_options_screen_context_0, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_0 = 1;
    }
    if (pause_options_screen_ready_1 == 0) {
        gui_screen_init(pause_options_screen_context_1, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_1 = 1;
    }
    if (pause_options_screen_ready_2 == 0) {
        gui_screen_init(pause_options_screen_context_2, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_2 = 1;
    }
    if (pause_options_screen_ready_3 == 0) {
        gui_screen_init(pause_options_screen_context_3, (s32)pause_options_start, (s32)pause_options_stop, (s32)pause_options_update, (s32)pause_options_pre_draw, (s32)pause_options_post_draw);
        pause_options_screen_ready_3 = 1;
    }
    screens = pause_options_screens[0];
    return *(s32 *)(screens.b + (context << 2));
}
/* localdecomp:end func_L01_004914D0 */
