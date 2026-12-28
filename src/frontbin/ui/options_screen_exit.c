#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/options_screen_exit.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_get(s32);
extern s32 text_get();
extern void options_screen_exit(void);
extern void front_options_screen_update();
extern void options_screen_empty_callback(void);
extern void options_screen_overlay_draw(void);
/* --- end of declarations from other files --- */

extern s32 options_screen_state;
extern s32 display_confirm_frame_timer;
extern s32 display_confirm_seconds_left;
extern s32 D_001D89B0;
extern s32 display_confirm_frames_per_second;
extern s32 screen_move_repeat_timer;
extern s32 display_wide_buffer_enabled_003B54D8;
extern s32 display_wide_buffer_enabled_g_003B54D8;
extern struct PadPlayer *pad_player_003B54D8;
extern struct PadPlayer *pad_player_g_003B54D8;
extern u8 options_message_buffer[];
extern char display_confirm_message_format[];
extern s32 popup_update_input(void);
extern s32 popup_get_result(void);
extern s32 popup_open();
extern void popup_set_buttons();
extern void options_apply_display_mode(void);
extern void popup_reset(void);
extern void display_position_adjust(s32, s32, s32);
extern void list_widget_update(void *, s32);
extern void libc_sprintf();
/* localdecomp:start func_003B54D8 */
extern s32 display_wide_buffer_enabled_003B54D8 __attribute__((section(".data")));
extern struct PadPlayer *pad_player_003B54D8 __attribute__((section(".data")));
extern void options_update_preview(void);
extern void options_handle_buttons(s32, s32);
extern s32 *list_widget_get(s32);
extern void options_refresh_values(void);
/* Runs one frame of the options screen. `options_screen_state` selects what is happening: normal list input,
   the display mode confirmation with its countdown (the mode is switched back if not confirmed),
   or moving the picture with the directional buttons. */
void front_options_screen_update(s32 screen) {
    switch (options_screen_state) {
    case 1:
        if (popup_update_input() != 0) break;
        switch (popup_get_result()) {
        case 1: {
            u8 *message; char *format;
            s32 x, y, z;
            display_confirm_seconds_left = D_001D89B0;
            display_confirm_frame_timer = display_confirm_frames_per_second;
            message = options_message_buffer;
            format = display_confirm_message_format;
            x = text_get(0x511);
            y = text_get(0x512);
            z = text_get(0x513);
            libc_sprintf(message, format, x, y, display_confirm_seconds_left, z);
            {
                s32 yes_text = text_get(ASIA_OR(0x1FEA, 0x8E3));
                popup_open(0, yes_text, text_get(0x8DF), message, 0);
            }
            popup_set_buttons(ASIA_OR(0x60, 0x20), 0x10);
            options_screen_state = 2;
            break;
        }
        case 2:
            options_screen_state = 0;
            break;
        }
        break;
    case 2:
        display_wide_buffer_enabled_g_003B54D8 = display_wide_buffer_enabled_003B54D8 == 0;
        options_apply_display_mode();
        options_screen_state = 3;
        break;
    case 3: {
        u8 *message; char *format;
        s32 x, y, z;
        message = options_message_buffer;
        format = display_confirm_message_format;
        x = text_get(0x511);
        y = text_get(0x512);
        z = text_get(0x513);
        libc_sprintf(message, format, x, y, display_confirm_seconds_left, z);
        if (popup_update_input() == 0) {
            switch (popup_get_result()) {
            case 1:
                options_screen_state = 0;
                break;
            case 2:
                options_screen_state = 4;
                break;
            }
        } else {
            if (--display_confirm_frame_timer > 0) break;
            if (--display_confirm_seconds_left <= 0) {
                ((s32 (*)(void))popup_reset)();
                options_screen_state = 4;
            }
            display_confirm_frame_timer = display_confirm_frames_per_second;
        }
        break;
    }
    case 4:
        display_wide_buffer_enabled_g_003B54D8 = display_wide_buffer_enabled_003B54D8 == 0;
        options_apply_display_mode();
        options_screen_state = 0;
        break;
    case 5: {
        u32 held;
        if (popup_update_input() == 0) {
            options_screen_state = 0;
            break;
        }
        held = pad_player_g_003B54D8->pressed;
        if (held & 0xF000) {
            s32 dx, dy;
            u32 q;
            if (++screen_move_repeat_timer < 3) break;
            screen_move_repeat_timer = 0;
            if (held & 0x8000) dx = -2;
            else dx = (held & 0x2000) ? 2 : 0;
            q = pad_player_003B54D8->pressed;
            if (q & 0x1000) dy = -1;
            else if (q & 0x4000) dy = 1;
            else dy = 0;
            display_position_adjust(dx, dy, 1);
        }
        break;
    }
    case 0: {
        s32 pressed = pad_player_003B54D8->held;
        list_widget_update(list_widget_get(0), pressed);
        options_update_preview();
        options_handle_buttons(screen, pressed);
        options_refresh_values();
        break;
    }
    }
}
/* localdecomp:end func_003B54D8 */

/* localdecomp:start func_003B57C8 */
extern s32 gui_slot_release_current_page();
extern void options_release_images(void);
extern s32 disc_read_update(s32);
/* Closes the options screen: releases its GUI slots and image loader and closes any dialog. */
void options_screen_exit(void) {
    gui_slot_release_current_page(0x10);
    gui_slot_release_current_page(0x11);
    gui_slot_release_current_page(0x14);
    options_release_images();
    disc_read_update(1);
    popup_reset();
}
/* localdecomp:end func_003B57C8 */

/* localdecomp:start func_003B5810 */
/* Options screen callback that calls the empty func_00381D38. */
void options_screen_empty_callback(void) {
    func_00381D38();
}
/* localdecomp:end func_003B5810 */

/* localdecomp:start func_003B5830 */
extern s32 func_00381D40(void);
extern void popup_draw();
 
/* Options screen callback that calls func_00381D40 and `popup_draw`. */
void options_screen_overlay_draw(void) {
    func_00381D40();
    popup_draw();
}
/* localdecomp:end func_003B5830 */
