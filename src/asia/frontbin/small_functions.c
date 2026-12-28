#include "common.h"

/* Small functions that only the Asian versions have. */

extern u8 font_color_codes_active;
extern u8 widget3d_wide_correction_on;
extern u8 save_data_restore_pending;
__asm__(".extern save_data_restore_pending, 1");
extern void save_data_restore(s32 slot);

u8 font_color_codes_enabled(void) {
    return font_color_codes_active;
}

void widget3d_set_wide_correction(u8 on) {
    widget3d_wide_correction_on = on;
}

/* Restores the save data of SLOT and forgets that a restore was waiting. */
void save_screen_restore(s32 slot) {
    save_data_restore_pending = 0;
    save_data_restore(slot);
}
