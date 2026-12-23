#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/menu_screen_enter.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */


typedef struct { s32 element_id; s32 text_id; s32 x8; s32 xC; } MenuScreenItemIds;
extern f32 D_001D894C;
extern f32 menu_item_spacing;
extern f32 menu_item_first_y;
extern f32 menu_left_sprite_x;
extern f32 menu_left_sprite_y;
extern f32 menu_right_sprite_x;
extern f32 menu_right_sprite_y;
extern MenuScreenItemIds menu_screen_entries_003B4C30[];
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_set_alignment(s32, s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit_by_id(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 text_get();

typedef struct { s32 x0; s32 x4; u8 b8; u8 p9[3]; void (*fnC)(void); } MenuScreenEntry;
extern f32 menu_bar_y[2];
extern f32 menu_bar_width;
extern s32 menu_selected_item;
extern s32 menu_item_first_y_static_ready;
extern s32 menu_item_spacing_static_ready;
extern f32 menu_item_first_y_static;
extern f32 menu_item_spacing_static;
extern f32 menu_item_first_y;
extern f32 menu_item_spacing;
extern f32 menu_highlight_width;
extern f32 menu_highlight_x;
extern f32 menu_highlight_height[2];
extern f32 menu_highlight_y[2];
extern u8 *hero_pad;
extern MenuScreenEntry menu_screen_entries[];
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern void level_sound_play();
extern s32 save_screen_close_requested();
extern void save_screen_clear_close_request();
extern void gui_screen_stop(void *p);
extern void gui_highlight_step_pulse();
extern void gui_highlight_apply_pulse(s32);
/* localdecomp:start func_003B4C30 */
/* the copy of func_003B4878 */
__asm__(".extern D_001D894C, 4");
__asm__(".extern D_001D8940, 4");
__asm__(".extern D_001D8944, 4");
__asm__(".extern D_001D8950, 4");
__asm__(".extern D_001D8958, 4");
__asm__(".extern D_001D8954, 4");
extern s32 gui_container_create(s32);
/* Enter callback of the five-item menu screen: creates its background panels and highlight, adds
   one text item per entry of `menu_screen_entries` (string 0x169C gets its own style and position), lays
   them out vertically and adds the animated corner quads. */
void main_menu_build(void) {
    f32 half = 0.5f;
    f32 one = 1.0f;
    f32 one2;
    f32 zero;
    s32 i, j;
    MenuScreenItemIds *e;
    f32 y, item_spacing;
    gui_model_create(0xD0000, 0x3D, 0x332299DE, half, half, one, one, D_001D894C);
    gui_model_create(0xD0001, 0x3E, 0x332299DE, half, half, one, one, D_001D894C);
    gui_model_create(0xD0002, 0x3F, 0x331465B7, half, half, one, one, D_001D894C);
    gui_model_create(0xD0003, 0x40, 0x802299DE, half, half, one, one, D_001D894C);
    gui_sprite_create(0xD0028, 0x402299DE, 0, half, half, 0.333333f, 0.025f);
    gui_container_create(0xD000B);
    gui_container_add_five(0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0028);
    gui_slot_assign(0x10, 0xD000B);
    gui_container_create(0xD0025);
    for (i = 0; i < 5; i++) {
        if (menu_screen_entries_003B4C30[i].text_id == 0x169C) {
            gui_text_box_create(menu_screen_entries_003B4C30[i].element_id, text_get(0x169C), 0x8066CCFF, 0.5f, 0.0f, 0.465f, 0.078f, 1.0f);
            gui_element_set_flags_by_id(menu_screen_entries_003B4C30[i].element_id, 0x40, 1);
            gui_text_box_set_alignment(menu_screen_entries_003B4C30[i].element_id, 1, 1);
        } else {
            zero = 0.0f;
            one2 = 1.0f;
            gui_text_create(menu_screen_entries_003B4C30[i].element_id, text_get(menu_screen_entries_003B4C30[i].text_id), 0x8066CCFF, zero, zero, one2, one2);
            gui_element_set_flags_by_id(menu_screen_entries_003B4C30[i].element_id, 0x40, 1);
            gui_text_set_fit(menu_screen_entries_003B4C30[i].element_id, 0.425f, 0.85f);
            gui_text_set_shrink_to_fit_by_id(menu_screen_entries_003B4C30[i].element_id, 1);
        }
        gui_container_add(0xD0025, menu_screen_entries_003B4C30[i].element_id);
    }
    gui_slot_assign(0x11, 0xD0025);
    {
    s32 special_text_id = 0x169C;
    item_spacing = menu_item_spacing;
    y = menu_item_first_y;
    for (i = 4, j = 0; i >= 0; i--, j++) {
        if (menu_screen_entries_003B4C30[j].text_id == special_text_id) y = 0.558f;
        gui_element_set_position_by_id(menu_screen_entries_003B4C30[j].element_id, 0.5f, y);
        if (menu_screen_entries_003B4C30[j].text_id == special_text_id) y = 0.647f;
        else y += item_spacing;
    }
    }
    gui_sprite_create(0x5B0000, 0x332299DE, 0xED5A, menu_left_sprite_x, menu_left_sprite_y, -0.07f, 0.08615385f);
    gui_sprite_create(0x5B0001, 0x332299DE, 0xED5A, menu_right_sprite_x, menu_right_sprite_y, 0.07f, -0.08615385f);
    gui_container_add_two(0xD000B, 0x5B0000, 0x5B0001);
    for (i = 0; i < 4; i++) {
        gui_sprite_create(i + 0x5B0002, 0x331465B7, 0, 0.5f, 0.2f, 0.33f, 0.006667f);
        gui_container_add(0xD000B, i + 0x5B0002);
    }
}
/* localdecomp:end func_003B4C30 */

/* localdecomp:start func_003B5088 */
/* the copy of func_003B4CD0 */
__asm__(".extern D_001D8960, 8");
__asm__(".extern D_001D8970, 4");
__asm__(".extern D_001D8948, 4");
__asm__(".extern D_001DA13C, 4");
__asm__(".extern D_001DA144, 4");
__asm__(".extern D_001DA138, 4");
__asm__(".extern D_001DA140, 4");
__asm__(".extern D_001D8944, 4");
__asm__(".extern D_001D8940, 4");
__asm__(".extern D_001D8974, 4");
__asm__(".extern D_001D8978, 4");
__asm__(".extern D_001D8998, 8");
__asm__(".extern D_001D8980, 8");
/* Update callback of the menu screen: moves the selection with up and down over enabled entries,
   runs the selected entry's action on cross, closes the screen when `save_screen_close_requested` asks, then
   animates the highlight and colors the items. */
void main_menu_update(void *screen) {
    s32 i;
    s32 pressed;
    s32 found;
    for (i = 0; i < 4; i++) {
        gui_element_set_position_by_id(i + 0x5B0002, 0.5f, menu_bar_y[i]);
        gui_element_set_size_by_id(i + 0x5B0002, menu_bar_width, 0.006667f);
    }
    pressed = *(s32 *)(hero_pad + 0x1C4);
    if (pressed & 0x4000) {
        found = 0;
        do {
            menu_selected_item++;
            if (menu_selected_item >= 5) menu_selected_item = 0;
            if (menu_screen_entries[menu_selected_item].b8) found = 1;
        } while (found == 0);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x1000) {
        found = 0;
        do {
            menu_selected_item--;
            if (menu_selected_item < 0) menu_selected_item = 4;
            if (menu_screen_entries[menu_selected_item].b8) found = 1;
        } while (found == 0);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x40) {
        if (menu_screen_entries[menu_selected_item].b8 && menu_screen_entries[menu_selected_item].fnC) {
            menu_screen_entries[menu_selected_item].fnC();
            level_sound_play(4, 0, 0);
        }
    } else if (!(pressed & 0x910)) {
        if (save_screen_close_requested()) {
            save_screen_clear_close_request();
            gui_screen_stop(screen);
        }
    }
    if (menu_item_first_y_static_ready == 0) {
        menu_item_first_y_static_ready = 1;
        menu_item_first_y_static = menu_item_first_y;
    }
    if (menu_item_spacing_static_ready == 0) {
        menu_item_spacing_static_ready = 1;
        menu_item_spacing_static = menu_item_spacing;
    }
    gui_element_set_size_by_id(0xD0028, menu_highlight_width, menu_highlight_height[menu_selected_item]);
    gui_element_set_position_by_id(0xD0028, menu_highlight_x, menu_highlight_y[menu_selected_item]);
    for (i = 0; i < 5; i++) {
        if (menu_screen_entries[i].b8) {
            gui_element_set_colour_by_id(menu_screen_entries[i].x0, 0x8066CCFF);
            if (i == menu_selected_item) gui_element_set_colour_by_id(menu_screen_entries[i].x0, 0x66D6EEFA);
        } else {
            gui_element_set_colour_by_id(menu_screen_entries[i].x0, 0x80808080);
        }
    }
    gui_highlight_step_pulse();
    gui_highlight_apply_pulse(0xD0028);
}
/* localdecomp:end func_003B5088 */
