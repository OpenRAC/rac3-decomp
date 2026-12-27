#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_0048DC28 */
extern s32 D_001D5520 __attribute__((section(".data")));
extern s32 D_001D5520_sda;
extern s32 D_L01_001D8D9C;
extern s32 display_mode_prompt_shown_us;
extern char display_mode_prompt_text_us[];
extern void options_apply_display_mode_us(void);
extern s32 text_get_us(s32);
extern void libc_sprintf(char *, s32, s32);
extern s32 popup_open_us(s32, s32, s32, s32, s32);
extern void popup_set_buttons_us(s32, s32);

/* Handles a pause or menu button press: if a flag is set, toggles it and calls a helper; otherwise
 * builds a text prompt from three text_get strings and shows it, then sets a flag. */
void display_mode_toggle_prompt_us(s32 pad) {
    s32 a;
    s32 b;
    if (pad & 0xA040) {
        if (D_001D5520 != 0) {
            D_001D5520_sda = !D_001D5520;
            options_apply_display_mode_us();
        } else {
            libc_sprintf(display_mode_prompt_text_us, text_get_us(0x50A), D_L01_001D8D9C);
            b = text_get_us(0x8E2);
            a = text_get_us(0x8DF);
            popup_open_us(0, b, a, (s32)display_mode_prompt_text_us, 0);
            popup_set_buttons_us(0x40, 0x10);
            display_mode_prompt_shown_us = 1;
        }
    }
}
/* localdecomp:end func_L01_0048DC28 */
