#include "common.h"

/* Small functions that only the Asian versions' online menu has. */

extern u8 font_color_codes_locked;
__asm__(".extern font_color_codes_locked, 1");
extern u8 font_color_codes_active;
__asm__(".extern font_color_codes_active, 1");

typedef struct {
    /* 0x0000 */ u8 unk_0000[0x41DC];
    /* 0x41DC */ u8 wide_correction;
} GuiPageData;

/* Turns the text's colour codes on or off. They stay off while they are locked. */
void font_color_codes_set(s32 on) {
    if (font_color_codes_locked != 0) {
        font_color_codes_active = 0;
    } else {
        font_color_codes_active = on;
    }
}

s32 pause_menu_request_close_none(void) {
    return 1;
}

void gui_page_set_wide_correction(GuiPageData **page, u8 on) {
    (*page)->wide_correction = on;
}
