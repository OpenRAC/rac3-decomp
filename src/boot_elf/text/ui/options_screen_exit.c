#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/options_screen_exit.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_get(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 text_get();
extern void options_screen_exit(void);
extern void front_options_screen_update();
extern void options_screen_empty_callback(void);
extern void options_screen_overlay_draw(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5890 */
typedef struct { u8 p[0x1C0]; u32 f1C0; u32 f1C4; } OptionsPad;
extern s32 options_screen_state;
extern s32 options_confirm_frame_timer;
extern s32 options_confirm_seconds_left;
extern s32 progressive_confirm_seconds;
extern s32 progressive_confirm_frames_per_second;
extern s32 options_screen_move_repeat;
extern s32 video_wide_buffer_003B5890;
extern s32 video_wide_buffer_g_003AFF20;
extern OptionsPad *hero_pad_003B5890;
extern OptionsPad *hero_pad_g_003AFF20;
extern u8 options_popup_text[];
extern char options_confirm_format[];
extern s32 popup_update_input(void);
extern s32 popup_get_result(void);
extern s32 popup_open();
extern void popup_set_buttons();
extern void options_apply_display_mode(void);
extern void popup_reset(void);
extern void display_position_adjust(s32, s32, s32);
extern void list_widget_update(void *, s32);
extern void libc_sprintf();
extern s32 options_screen_state;
extern s32 options_confirm_frame_timer;
extern s32 options_confirm_seconds_left;
extern s32 progressive_confirm_seconds;
extern s32 progressive_confirm_frames_per_second;
extern s32 options_screen_move_repeat;
extern s32 video_wide_buffer_003B5890 __attribute__((section(".data")));
extern s32 video_wide_buffer_g_003B5890;
extern OptionsPad *hero_pad_003B5890 __attribute__((section(".data")));
extern OptionsPad *hero_pad_g_003B5890;
extern u8 options_popup_text[];
extern char options_confirm_format[];
extern s32 popup_update_input(void);
extern s32 popup_get_result(void);
extern s32 popup_open();
extern void popup_set_buttons();
extern void options_apply_display_mode(void);
extern void popup_reset(void);
extern void display_position_adjust(s32, s32, s32);
extern void list_widget_update(void *, s32);
extern void options_update_preview(void);
extern void options_handle_buttons(s32, s32);
extern void libc_sprintf();
extern s32 *list_widget_get(s32);
extern void options_refresh_values(void);
/* Update callback of the options screen, a state machine on `options_screen_state`: 0 browses the list, 1 to
   4 ask for, apply and confirm a progressive scan change (undone if refused or the countdown
   ends), and 5 moves the picture on screen with the pad. */
void front_options_screen_update(s32 screen) {
    switch (options_screen_state) {
    case 1:
        if (popup_update_input() != 0) break;
        switch (popup_get_result()) {
        case 1: {
            u8 *message; char *format;
            s32 x, y, z;
            options_confirm_seconds_left = progressive_confirm_seconds;
            options_confirm_frame_timer = progressive_confirm_frames_per_second;
            message = options_popup_text;
            format = options_confirm_format;
            x = text_get(0x511);
            y = text_get(0x512);
            z = text_get(0x513);
            libc_sprintf(message, format, x, y, options_confirm_seconds_left, z);
            {
                s32 title = text_get(0x8E3);
                popup_open(0, title, text_get(0x8DF), message, 0);
            }
            popup_set_buttons(0x20, 0x10);
            options_screen_state = 2;
            break;
        }
        case 2:
            options_screen_state = 0;
            break;
        }
        break;
    case 2:
        video_wide_buffer_g_003B5890 = video_wide_buffer_003B5890 == 0;
        options_apply_display_mode();
        options_screen_state = 3;
        break;
    case 3: {
        u8 *message; char *format;
        s32 x, y, z;
        message = options_popup_text;
        format = options_confirm_format;
        x = text_get(0x511);
        y = text_get(0x512);
        z = text_get(0x513);
        libc_sprintf(message, format, x, y, options_confirm_seconds_left, z);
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
            if (--options_confirm_frame_timer > 0) break;
            if (--options_confirm_seconds_left <= 0) {
                ((s32 (*)(void))popup_reset)();
                options_screen_state = 4;
            }
            options_confirm_frame_timer = progressive_confirm_frames_per_second;
        }
        break;
    }
    case 4:
        video_wide_buffer_g_003B5890 = video_wide_buffer_003B5890 == 0;
        options_apply_display_mode();
        options_screen_state = 0;
        break;
    case 5: {
        u32 held;
        if (popup_update_input() == 0) {
            options_screen_state = 0;
            break;
        }
        held = hero_pad_g_003B5890->f1C0;
        /* Any direction on the pad; the picture moves two units sideways or one up or down every
           third frame. */
        if (held & 0xF000) {
            s32 dx, dy;
            u32 held_again;
            if (++options_screen_move_repeat < 3) break;
            options_screen_move_repeat = 0;
            if (held & 0x8000) dx = -2;
            else dx = (held & 0x2000) ? 2 : 0;
            held_again = hero_pad_003B5890->f1C0;
            if (held_again & 0x1000) dy = -1;
            else if (held_again & 0x4000) dy = 1;
            else dy = 0;
            display_position_adjust(dx, dy, 1);
        }
        break;
    }
    case 0: {
        s32 pressed = hero_pad_003B5890->f1C4;
        list_widget_update(list_widget_get(0), pressed);
        options_update_preview();
        options_handle_buttons(screen, pressed);
        options_refresh_values();
        break;
    }
    }
}
/* localdecomp:end func_003B5890 */

/* localdecomp:start func_003B5B80 */
extern s32 gui_slot_release_current_page();
extern void options_release_images(void);
extern s32 disc_read_update(s32);
extern void popup_reset(void);
/* Exit callback of the options screen: releases GUI slots 16, 17 and 20, shuts the preview
   player down, waits for pending disc work and dismisses any popup. */
void options_screen_exit(void) {
    gui_slot_release_current_page(0x10);
    gui_slot_release_current_page(0x11);
    gui_slot_release_current_page(0x14);
    options_release_images();
    disc_read_update(1);
    popup_reset();
}
/* localdecomp:end func_003B5B80 */

/* localdecomp:start func_003B5BC8 */
/* First draw callback of the options screen; only calls func_00381C48, which is empty. */
void options_screen_empty_callback(void) {
    func_00381C48();
}
/* localdecomp:end func_003B5BC8 */

/* localdecomp:start func_003B5BE8 */
extern s32 func_00381C50(void);
extern void popup_draw();
 
/* Second draw callback of the options screen: draws the popup, if one is open. */
void options_screen_overlay_draw(void) {
    func_00381C50();
    popup_draw();
}
/* localdecomp:end func_003B5BE8 */
