#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* NTSC-U version of `menu_106_enter`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern s32 text_get_us(s32);
extern void *image_loader_get_us(s32);
extern s32 font_string_width_us(f32, s32, s32);
extern void menu_106_enter_us();

/* localdecomp:start func_L01_0049D920 */

extern struct Menu106Rows menu_106_rows_us[];
extern f32 gui_screen_width_l01_us;
extern u8 menu_106_layout_us[];
extern s32 menu_106_selected_row_us;
extern s32 D_L01_001D968C;
extern s32 menu_106_shown_row_us;
__asm__(".extern D_L01_001D9690, 4");
__asm__(".extern D_L01_001D968C, 4");
__asm__(".extern D_L01_001D9688, 4");

extern void menu_106_images_load(void);
extern f32 lerp_us(f32, f32, f32);
extern void gui_frame_build_us(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font_us(s32, s32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void menu_106_gui_create_from_table(void *);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit_us(s32, f32, f32);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, s32);
extern void menu_106_refresh_unlocks(void);
extern void menu_106_list_create(void);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern void menu_106_show_selection(void);

/* Enter callback of the menu titled with text 0x106: sets up the image loader, builds the frame
   (shrinking a title that is too wide), side prompts and layout, computes which rows are
   unlocked, builds the list, selects the first unlocked row and shows it. */
void menu_106_enter_us(void) {
    s32 i = 0;
    s32 scaled = 0;
    s32 selected;
    f32 ratio;
    f32 scale;
    f32 resize = 0.0f;
    f32 min = 0.0f;
    f32 max = 0.49f;
    f32 low = 6.0f;
    f32 high = 11.0f;
    struct Menu106Rows *p;
    struct Menu106Rows *q;

    menu_106_images_load();
    ratio = (f32)font_string_width_us(1.2f, text_get_us(0x106), -1) / gui_screen_width_l01_us;
    if (max < ratio) {
        resize = 0.588000059f / ratio;
        scaled = 1;
        ratio = max;
    }
    ratio = (ratio - min) / (max - min);
    scale = lerp_us(low, high, ratio);
    if (high < scale) {
        scale = high;
    } else if (scale < low) {
        scale = low;
    }
    gui_frame_build_us(0x10, scale, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                  text_get_us(0x106), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5);
    gui_text_create_us(0xD0009, text_get_us(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD0009, 1);
    gui_text_create_us(0xD000A, text_get_us(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD000A, 1);
    gui_container_add_two_us(0xD000B, 0xD0009, 0xD000A);
    if (scaled) {
        gui_element_set_size(0xD0005, resize, resize);
    }
    menu_106_gui_create_from_table(menu_106_layout_us);
    gui_text_set_shrink_to_fit(0x570005, 1);
    gui_text_set_fit_us(0x570005, 0.49f, 0.0f);
    gui_slot_assign_us(0x11, 0x570000);
    gui_element_set_font_us(0x570006, 1);
    gui_sprite_set_image_loader_by_id_us(0x570009, (s32)image_loader_get_us(0));
    menu_106_refresh_unlocks();
    menu_106_list_create();
    menu_106_selected_row_us = -1;
    p = &menu_106_rows_us[i];
    if (p->state) {
        selected = -1;
        q = p;
        do {
            if (q->enabled) {
                selected = i;
            }
            q++;
            i++;
        } while (q->state && selected < 0);
        menu_106_selected_row_us = selected;
    }
    if (menu_106_selected_row_us < 0 && D_L01_001D968C) {
        menu_106_selected_row_us = 0;
    }
    gui_element_set_visible(0x570009, 0);
    gui_element_set_sprite(0x570009, 0);
    gui_sprite_set_fade_frames_by_id_us(0x570009, 1, 10);
    menu_106_shown_row_us = -1;
    menu_106_show_selection();
}
/* localdecomp:end func_L01_0049D920 */
