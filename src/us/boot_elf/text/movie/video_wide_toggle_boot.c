#include "common.h"
#include "names/us/boot_elf.h"

/* localdecomp:start func_U_003B6430 */
extern s32 video_wide_buffer_us;
extern s32 D_U_001D89E0;
extern s32 options_screen_state_us;
extern char video_wide_confirm_message_us[];
/* This alias keeps the absolute load separate from the GP-relative store. */
extern s32 D_001D5520_003B6430[] __attribute__((section(".sdata")));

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
void video_wide_toggle_boot_us(void)
{
    long mode;
    char *first;
    char *second;

    mode = D_001D5520_003B6430[0];

    if (mode != 0) {
        video_wide_buffer_us = (mode == 0);
        options_apply_display_mode();
    } else {
        libc_sprintf(
            video_wide_confirm_message_us,
            text_get(0x50A),
            D_U_001D89E0);

        first = text_get(0x8E2);
        second = text_get(0x8DF);

        popup_open(0, first, second, video_wide_confirm_message_us, 0);
        popup_set_buttons(0x40, 0x10);
        options_screen_state_us = 1;
    }
}
/* localdecomp:end func_U_003B6430 */
