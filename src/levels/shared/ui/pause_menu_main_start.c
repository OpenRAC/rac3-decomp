#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_menu_main_start.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"

/* declared by functions of L01_0047F220.c, which this file was cut from */
extern s32 text_get(s32);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);

/* localdecomp:start func_L01_0047F520 */
extern void gui_text_set_flag_by_id(s32, s32, s32);

__asm__(".extern D_L01_001D82C8, 8");
__asm__(".extern D_L01_001D82D0, 8");
__asm__(".extern D_L01_001D82D8, 8");
__asm__(".extern D_L01_001D82E0, 4");
__asm__(".extern D_L01_001D82E4, 4");
__asm__(".extern D_L01_001D82E8, 4");
__asm__(".extern D_L01_001D82EC, 4");
__asm__(".extern D_L01_001D82F0, 4");
__asm__(".extern D_L01_001D82F4, 4");
__asm__(".extern D_L01_001D82F8, 4");
__asm__(".extern D_L01_001D82FC, 4");
extern s32 level_current;
extern s32 challenge_current_index;
extern u8 display_is_50hz[];
extern struct PauseMenuMainCurrentRows pause_menu_main_rows[];
extern struct PauseMenuMainCurrentRows pause_menu_main_rows_nine_a[];
extern struct PauseMenuMainCurrentRows pause_menu_main_rows_nine_b[];
extern f32 pause_menu_main_side_y[2];
extern f32 pause_menu_main_side_y_nine_a[2];
extern f32 pause_menu_main_side_y_nine_b[2];
extern struct PauseMenuMainCurrentRows *pause_menu_main_current_rows;
extern f32 *pause_menu_main_current_side_y;
extern s32 pause_menu_main_selection;
extern s32 pause_menu_main_row_count;
extern s32 pause_menu_main_had_extra_row;
extern f32 pause_menu_main_row_spacing;
extern f32 pause_menu_main_left_side_x;
extern f32 pause_menu_main_right_side_x;
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_container_create(s32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_container_add_two(s32, s32, s32);

/* Start callback of the pause menu's main page: picks the option list for the current level
   (some levels add an extra row), then builds the panel, one text row per option with separators
   between them, and the side decorations. */
void pause_menu_main_start(void) {
    s32 level;
    s32 extra_row;
    s32 i;
    s32 j;
    s32 separator_id;
    u8 language;
    f32 panel_scale;
    f32 y;

    level = level_current;
    if ((level == 12 || level == 18 || level == 20 || level == 26 || level == 29 || level == 4) && challenge_current_index != -1) {
        pause_menu_main_current_rows = pause_menu_main_rows_nine_a;
        pause_menu_main_current_side_y = pause_menu_main_side_y_nine_a;
        pause_menu_main_row_count = 9;
        extra_row = 1;
    } else if ((level == 7 || level == 3) && challenge_current_index != -1) {
        pause_menu_main_current_rows = pause_menu_main_rows_nine_b;
        pause_menu_main_current_side_y = pause_menu_main_side_y_nine_b;
        pause_menu_main_row_count = 9;
        extra_row = 1;
    } else {
        pause_menu_main_current_rows = pause_menu_main_rows;
        pause_menu_main_current_side_y = pause_menu_main_side_y;
        pause_menu_main_row_count = 8;
        extra_row = 0;
    }
    if (pause_menu_main_had_extra_row != extra_row) {
        pause_menu_main_selection += extra_row - pause_menu_main_had_extra_row;
        pause_menu_main_had_extra_row = extra_row;
    }
    if (pause_menu_main_selection > pause_menu_main_row_count) {
        pause_menu_main_selection = pause_menu_main_row_count;
    }
    if (pause_menu_main_selection < 0) {
        pause_menu_main_selection = 0;
    }
    panel_scale = (f32)pause_menu_main_row_count * 0.09f + -0.18f;
    if (panel_scale < 0.0f) {
        panel_scale = 0.0f;
    }
    panel_scale += 1.0f;
    gui_model_create(0xD0000, 0x3D, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, panel_scale);
    gui_model_create(0xD0001, 0x3E, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, panel_scale);
    gui_model_create(0xD0002, 0x3F, 0x331465B7, 0.5f, 0.5f, 1.0f, 1.0f, panel_scale);
    gui_model_create(0xD0003, 0x40, 0x802299DE, 0.5f, 0.5f, 1.0f, 1.0f, panel_scale);
    gui_sprite_create(0xD0028, 0x402299DE, 0.5f, 0.5f, 0.333333f, 0.025f, 0);
    gui_container_create(0xD000B);
    gui_container_add_five(0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0028);
    gui_slot_assign(0x10, 0xD000B);
    gui_container_create(0xD0025);
    gui_container_create(0xD0026);
    for (i = 0; i < pause_menu_main_row_count; i++) {
        gui_text_create(pause_menu_main_current_rows[i].element_id, text_get(pause_menu_main_current_rows[i].text_id), 0x8066CCFF, 0.0f, 0.0f, 1.0f, 1.0f);
        gui_element_set_flags(pause_menu_main_current_rows[i].element_id, 0x40, 1);
        gui_container_add(0xD0025, pause_menu_main_current_rows[i].element_id);
#ifdef VERSION_ASIA
        if (pause_menu_main_current_rows[i].text_id == 0x104) {
            gui_text_set_flag_by_id(pause_menu_main_current_rows[i].element_id, 2, 0);
        }
#endif
        if (i < pause_menu_main_row_count - 1) {
#ifdef VERSION_ASIA
            separator_id = 0xD0019;
            separator_id += i;
#else
            separator_id = i + 0xD0019;
#endif
            gui_sprite_create(separator_id, 0x202299DE, 0.0f, 0.0f, 1.0f, 1.0f, 0);
            gui_container_add(0xD0026, separator_id);
        }
        language = display_is_50hz[0xB7];
        if (language >= 2) {
            gui_element_set_size(pause_menu_main_current_rows[i].element_id, 0.7f, 0.8f);
        }
    }
    gui_container_add(0xD0025, 0xD0026);
    gui_slot_assign(0x11, 0xD0025);
    y = 0.5f - (f32)(pause_menu_main_row_count - 1) * 0.03f;
    for (j = 0; j < pause_menu_main_row_count; j++) {
        gui_element_set_position(pause_menu_main_current_rows[j].element_id, 0.5f, y);
        if (j < pause_menu_main_row_count - 1) {
            separator_id = j + 0xD0019;
            gui_element_set_position(separator_id, 0.5f, y + pause_menu_main_row_spacing * 0.5f);
            gui_element_set_size(separator_id, 0.43f, 0.0048f);
        }
        y += pause_menu_main_row_spacing;
    }
    gui_sprite_create(0x5A0001, 0x332299DE, pause_menu_main_left_side_x, pause_menu_main_current_side_y[0], -0.07f, 0.08615385f, 0xED5A);
    gui_sprite_create(0x5A0002, 0x332299DE, pause_menu_main_right_side_x, pause_menu_main_current_side_y[1], 0.07f, -0.08615385f, 0xED5A);
    gui_container_add_two(0xD000B, 0x5A0001, 0x5A0002);
}
/* localdecomp:end func_L01_0047F520 */

/* localdecomp:start func_L01_0047FAC8 */
typedef struct {
    s32 element_id;
    s32 unk_04;
    u8 enabled;
    u8 pad9[3];
    void (*action)(void);
    u8 closes_screen;
    u8 pad11[3];
} PauseMainUpdateRow;
extern struct Pad *hero_pad;
extern u8 D_L01_001D672C[] __attribute__((section(".sdata")));
extern PauseMainUpdateRow *pause_menu_main_current_rows_0047FAC8;
extern f32 pause_menu_main_highlight_height;
extern f32 pause_menu_main_highlight_width;
extern f32 pause_menu_main_highlight_step;
extern f32 pause_menu_main_highlight_x;
__asm__(".extern D_L01_001D82E0_0047FAC8, 4");
__asm__(".extern D_L01_001D82E8, 4");
__asm__(".extern D_L01_001D82EC, 4");
__asm__(".extern D_L01_001D8300, 4");
__asm__(".extern D_L01_001D8304, 4");
__asm__(".extern D_L01_001D8308, 4");
__asm__(".extern D_L01_001D830C, 4");
extern void pause_menu_call_empty_hooks(void);
extern void pause_menu_check_cheat_code(void);
extern s32 pause_menu_confirm_popup_update(void);
extern void level_sound_play(s32, s32, s32);
extern void gui_screen_set_stopped(s32);
extern s32 gui_element_set_colour(s32, u32);
extern void gui_highlight_step_pulse(void);
extern void gui_highlight_apply_pulse(s32);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);

/* Update callback of the main page: moves the selection up and down past disabled rows, runs the
   chosen row's action, leaves the menu on Triangle, Select or Start, and places and colors the
   highlight and rows. */
void pause_menu_main_update(s32 screen) {
    s32 found;
    s32 i;
    s32 off;
    s32 pressed;
    f32 top_y;

    pause_menu_call_empty_hooks();
    pause_menu_check_cheat_code();
    if (pause_menu_confirm_popup_update() != 0) {
        return;
    }
    pressed = hero_pad->menu_pressed;
    if (pressed & 0x4000) {
        found = 0;
        do {
            pause_menu_main_selection++;
            if (pause_menu_main_selection >= pause_menu_main_row_count) {
                pause_menu_main_selection = 0;
            }
            if (pause_menu_main_current_rows_0047FAC8[pause_menu_main_selection].enabled != 0) {
                found = 1;
            }
        } while (found == 0);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x1000) {
        found = 0;
        do {
            pause_menu_main_selection--;
            if (pause_menu_main_selection < 0) {
                pause_menu_main_selection = pause_menu_main_row_count - 1;
            }
            if (pause_menu_main_current_rows_0047FAC8[pause_menu_main_selection].enabled != 0) {
                found = 1;
            }
        } while (found == 0);
        level_sound_play(3, 0, 0);
    } else if (pressed & PAD_CONFIRM) {
        if (pause_menu_main_current_rows_0047FAC8[pause_menu_main_selection].enabled != 0 && pause_menu_main_current_rows_0047FAC8[pause_menu_main_selection].action != 0) {
            pause_menu_main_current_rows_0047FAC8[pause_menu_main_selection].action();
            if (pause_menu_main_current_rows_0047FAC8[pause_menu_main_selection].closes_screen != 0) {
                gui_screen_set_stopped(screen);
            }
            level_sound_play(4, 0, 0);
        }
    } else if (pressed & 0x910) {
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
    }
    top_y = 0.5f - (f32)(pause_menu_main_row_count - 1) * 0.03f;
    gui_element_set_size(0xD0028, pause_menu_main_highlight_width, pause_menu_main_highlight_height);
    gui_element_set_position(0xD0028, pause_menu_main_highlight_x, top_y + (f32)pause_menu_main_selection * pause_menu_main_highlight_step);
    for (i = 0; i < pause_menu_main_row_count; i++) {
        if (pause_menu_main_current_rows_0047FAC8[i].enabled != 0) {
            gui_element_set_colour(pause_menu_main_current_rows_0047FAC8[i].element_id, 0x8066CCFF);
            if (i == pause_menu_main_selection) {
                gui_element_set_colour(pause_menu_main_current_rows_0047FAC8[i].element_id, 0x66D6EEFA);
            }
        } else {
            gui_element_set_colour(pause_menu_main_current_rows_0047FAC8[i].element_id, 0x80808080);
        }
    }
    gui_highlight_step_pulse();
    gui_highlight_apply_pulse(0xD0028);
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C[0] == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_0047FAC8 */
