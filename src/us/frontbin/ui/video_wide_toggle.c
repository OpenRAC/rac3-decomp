#include "common.h"
#include "names/us/frontbin.h"

/* localdecomp:start func_U_003B0C70 */
extern s32 D_001D5520;
extern s32 D_U_001D89E0;
extern s32 options_screen_state_us;
extern char D_U_0037B6D0[];
/* This alias keeps the absolute load separate from the GP-relative store. */
extern s32 D_001D5520_003B0C70[] __attribute__((section(".sdata")));

extern char *text_get(s32 id);
extern s32 libc_sprintf(char *dest, const char *format, ...);
extern void options_apply_display_mode(void);
extern s32 popup_open(
    s32 type,
    const char *first,
    const char *second,
    const char *message,
    s32 flags);
extern void popup_set_buttons(s32 first, s32 second);

/* Turns wide screen off at once, or asks with a popup before it is turned on. */
void video_wide_toggle_us(void)
{
    long mode;
    char *first;
    char *second;

    mode = D_001D5520_003B0C70[0];

    if (mode != 0) {
        D_001D5520 = (mode == 0);
        options_apply_display_mode();
    } else {
        libc_sprintf(
            D_U_0037B6D0,
            text_get(0x50A),
            D_U_001D89E0);

        first = text_get(0x8E2);
        second = text_get(0x8DF);

        popup_open(0, first, second, D_U_0037B6D0, 0);
        popup_set_buttons(0x40, 0x10);
        options_screen_state_us = 1;
    }
}
/* localdecomp:end func_U_003B0C70 */
