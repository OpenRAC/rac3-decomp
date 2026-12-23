#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_options_handle_buttons.h"

/* localdecomp:start func_L39_005E5678 */
typedef struct { s32 f0; void (*f4)(s32); s32 f8; } MpOptionRow;
extern s32 mp_weapon_icon_uv_size;
__asm__(".extern D_001D8378_sda, 4");
extern MpOptionRow mp_splash_logo_height[] __attribute__((section(".sdata")));
__asm__(".extern D_001D83A8_sda, 4");
extern MpOptionRow D_L39_00243ABC[] __attribute__((section(".sdata")));
extern s32 gui_context_index(void);
extern void mp_screen_fade_set(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern void level_sound_play_mp(s32, s32, s32);
extern void func_L01_00353C80(void *);
extern s32 pause_options_menu_get(s32);
extern void gui_screen_set_next(s32);

/* Handles buttons on the options screen: left, right and cross go to the selected row's handler,
   start or select closes the menu and triangle returns to the pause options menu. */
void mp_options_handle_buttons(void *screen, u32 buttons) {
    if (buttons & 0xA040) {
        s32 row = mp_weapon_icon_uv_size;
        if ((D_L39_00243ABC + row)->f0 != 0) {
            (mp_splash_logo_height + row)->f4(buttons);
        }
    } else if (buttons & 0x900) {
        mp_screen_fade_set(gui_context_index(), 0);
        mp_player_menu_open_set(gui_context_index(), 0);
        level_sound_play_mp(4, 0, 0);
        func_L01_00353C80(screen);
    } else if (buttons & 0x10) {
        level_sound_play_mp(4, 0, 0);
        gui_screen_set_next(pause_options_menu_get(gui_context_index()));
        func_L01_00353C80(screen);
    }
}
/* localdecomp:end func_L39_005E5678 */

/* localdecomp:start func_L39_005E5768 */
typedef struct MpOptionSettings {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7;
    s32 f8;
    u8 padC[0xAD - 0xC];
    u8 fAD;
} MpOptionSettings;


extern s32 mp_player_settings[];
extern s32 mp_video_mode_flag;
extern s32 mp_weapon_right_column;
__asm__(".extern D_001D8374_sda, 4");
__asm__(".extern D_001D83A8_sda, 8");
extern char D_L39_00243B10[];
extern char D_L39_00243B18[];
extern char D_L39_00243B20[];
extern char D_L39_00243B28[];
extern s32 gui_context_index(void);
extern void *list_widget_get(s32);
extern char *gui_text_table_cell(void *, s32, s32);
extern char *text_get(s32);
extern int mp_sprintf(char *, char *, ...);

/* Writes the label and current value of every option row into the current player's list widget. */
void mp_options_refresh_texts(void) {
    s32 list_index = 0;
    s32 i = 0;
    char *value_text;
    char *format;
    char *format2;

    s32 context;
    context = gui_context_index();
    switch (context) {
    case 0:
        list_index = 0;
        break;
    case 1:
        list_index = 1;
        break;
    case 2:
        list_index = 2;
        break;
    case 3:
        list_index = 3;
        break;
    }
    for (i = 0; i < mp_weapon_right_column; i++) {
        switch (mp_splash_logo_height[i].f0) {
        case 0x146: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B10, text_get(0x146));
            format = D_L39_00243B18;
            b = gui_text_table_cell(list_widget_get(list_index), 1, i);
            if (((MpOptionSettings *)mp_player_settings)->f8 != 0) {
                value_text = text_get(0x237);
            } else {
                value_text = text_get(0x236);
            }
            mp_sprintf(b, format, value_text);
            break;
        }
        case 0x148: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B10, text_get(0x148));
            format = D_L39_00243B18;
            b = gui_text_table_cell(list_widget_get(list_index), 1, i);
            if (((MpOptionSettings *)mp_player_settings)->f6 != 0) {
                value_text = text_get(0x175);
            } else {
                value_text = text_get(0x176);
            }
            mp_sprintf(b, format, value_text);
            break;
        }
        case 0x234: {
            char *a;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B10, text_get(0x234));
            mp_sprintf(gui_text_table_cell(list_widget_get(list_index), 1, i), D_L39_00243B20);
            break;
        }
        case 0x233: {
            char *a;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B10, text_get(0x233));
            mp_sprintf(gui_text_table_cell(list_widget_get(list_index), 1, i), D_L39_00243B20);
            break;
        }
        case 0x508: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B10, text_get(0x508));
            format = D_L39_00243B18;
            b = gui_text_table_cell(list_widget_get(list_index), 1, i);
            if (((MpOptionSettings *)mp_player_settings)->fAD != 0) {
                value_text = text_get(0x175);
            } else {
                value_text = text_get(0x176);
            }
            mp_sprintf(b, format, value_text);
            break;
        }
        case 0x509: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B10, text_get(0x509));
            format = D_L39_00243B18;
            b = gui_text_table_cell(list_widget_get(list_index), 1, i);
            if (mp_video_mode_flag != 0) {
                value_text = text_get(0x175);
            } else {
                value_text = text_get(0x176);
            }
            mp_sprintf(b, format, value_text);
            break;
        }
        case 0x18E: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B28, text_get(0x142), text_get(0x18E));
            format2 = D_L39_00243B18;
            b = gui_text_table_cell(list_widget_get(list_index), 1, i);
            if (((MpOptionSettings *)mp_player_settings)->f5 != 0) {
                value_text = text_get(0x175);
            } else {
                value_text = text_get(0x176);
            }
            mp_sprintf(b, format2, value_text);
            break;
        }
        case 0x18D: {
            char *a;
            char *b;
            a = gui_text_table_cell(list_widget_get(list_index), 0, i);
            mp_sprintf(a, D_L39_00243B28, text_get(0x142), text_get(0x18D));
            format2 = D_L39_00243B18;
            b = gui_text_table_cell(list_widget_get(list_index), 1, i);
            if (((MpOptionSettings *)mp_player_settings)->f4 != 0) {
                value_text = text_get(0x175);
            } else {
                value_text = text_get(0x176);
            }
            mp_sprintf(b, format2, value_text);
            break;
        }
        }
    }
}
/* localdecomp:end func_L39_005E5768 */

/* localdecomp:start func_L39_005E5CD8 */
extern s32 mp_player_settings[];
extern f32 mp_splash_panorama_x;
extern f32 mp_splash_scroll_step;
extern f32 mp_splash_logo_left;
__asm__(".extern D_001D8394_sda, 4");
__asm__(".extern D_001D8398_sda, 4");
__asm__(".extern D_001D839C_sda, 4");
extern void gui_element_get_position(s32, f32 *, f32 *);
extern void gui_element_set_position(s32, f32, f32);

/* Moves the two slider knobs along their bars to match two player settings that run from 0 to
   1024, probably the sound volumes. */
void mp_options_place_slider_knobs(void) {
    f32 knob2_y, knob2_x, knob1_y, knob1_x;
    f32 setting2, setting1, left, width;
    f32 e = 0.008f;
    f32 z = 0.0f;

    setting1 = (f32)mp_player_settings[3] * (1.0f / 1024.0f);
    setting2 = (f32)mp_player_settings[4] * (1.0f / 1024.0f);
    knob1_x = z;
    knob1_y = z;
    knob2_x = z;
    knob2_y = z;
    gui_element_get_position(0x1E0009, &knob1_x, &knob1_y);
    gui_element_get_position(0x1E000C, &knob2_x, &knob2_y);
    left = mp_splash_panorama_x + mp_splash_logo_left;
    width = mp_splash_scroll_step - left - e;
    left = left + e;
    knob1_x = left + width * setting1;
    knob2_x = left + width * setting2;
    gui_element_set_position(0x1E0009, knob1_x, knob1_y);
    gui_element_set_position(0x1E000C, knob2_x, knob2_y);
}
/* localdecomp:end func_L39_005E5CD8 */
