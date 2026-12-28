#include "common.h"

/* Small functions that only the Asian versions' levels have. */

extern s32 game_mode_update_count; /* game_mode_apply()'s calls since the last mode change */
extern s32 disc_help_voice_list[];
__asm__(".extern disc_help_voice_list, 16");
extern u8 widget3d_wide_correction_on;

s32 is_level_24(s32 level) {
    return level == 24;
}

/* Returns the table of help voices in the disc's directory. */
s32 *help_voice_list_get(void) {
    return disc_help_voice_list;
}

s32 game_mode_update_count_get(void) {
    return game_mode_update_count;
}

void widget3d_set_wide_correction(u8 on) {
    widget3d_wide_correction_on = on;
}

extern u8 save_data_restore_pending;
__asm__(".extern save_data_restore_pending, 1");
extern u8 font_color_codes_active;
extern void save_data_restore(s32 slot);

u8 font_color_codes_enabled(void) {
    return font_color_codes_active;
}

/* Restores the save data of SLOT and forgets that a restore was waiting. */
void save_screen_restore(s32 slot) {
    save_data_restore_pending = 0;
    save_data_restore(slot);
}
