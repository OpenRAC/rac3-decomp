#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* NTSC-U version of `menu_1c3_start`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern void *image_loader_get_us(s32);
extern s32 *list_widget_get_us(s32);
extern s32 text_get_us(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void menu_1c3_start_us();

/* localdecomp:start func_L01_00498E28 */
extern s32 menu_1c3_shown_row_us, D_L01_001D94A0, menu_1c3_saved_selection_us, menu_1c3_selected_row_us;
__asm__(".extern D_L01_001D9498, 4");
__asm__(".extern D_L01_001D94A0, 4");
__asm__(".extern D_L01_001D94A4, 4");
__asm__(".extern D_L01_001D94A8, 4");
extern f32 gui_screen_width_l01_us;
extern struct Menu1c3Rows menu_1c3_rows_us[];
extern u8 menu_1c3_layout_table_us[];
extern void menu_1c3_image_loader_start(void);
extern s32 font_string_width_us(s32, s32, f32);
extern f32 lerp_us(f32, f32, f32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void menu_1c3_gui_table_create(void *);
extern void gui_slot_assign_us(s32, s32);
extern void gui_sprite_set_image_loader_by_id_us(s32, void *);
extern void menu_1c3_refresh_rows(void);
extern void menu_1c3_list_create(void);
extern void list_widget_select_row(s32 *, s32);
extern void gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);

/* Enter callback of the menu titled with text 0x1C3: builds the frame (shrinking a title that is
   too wide), the layout and the list of unlocked rows, selects a first row and restores the list
   position saved on the last visit. */
void menu_1c3_start_us(void) {
    s32 i = 0;
    s32 scale = 0;
    f32 width;
    f32 ratio;
    f32 maxWidth = 0.49f;
#ifdef VERSION_KR
    f32 zoom = 0.0f;
#endif
    f32 low = 6.0f;
    f32 high = 11.0f;
#ifndef VERSION_KR
    f32 zoom = 0.0f;
#endif
    f32 zero = 0.0f;
    s32 selected;
    struct Menu1c3Rows *row;
    struct Menu1c3Rows *first;
    menu_1c3_image_loader_start();
    ratio = (f32)font_string_width_us(text_get_us(0x1C3), -1, 1.2f) / gui_screen_width_l01_us;
    if (ratio > maxWidth) {
        scale = 1;
        zoom = 0.58800006f / ratio;
        ratio = maxWidth;
    }
    width = lerp_us(low, high, (ratio - zero) / maxWidth);
    if (width > high) width = high;
    else if (width < low) width = low;
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get_us(0x1C3), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, width);
    if (scale) gui_element_set_size(0xD0005, zoom, zoom);
    menu_1c3_gui_table_create(menu_1c3_layout_table_us);
    gui_slot_assign_us(0x11, 0x4E0000);
    gui_sprite_set_image_loader_by_id_us(0x4E0003, image_loader_get_us(1));
    gui_element_set_sprite(0x4E0003, 0);
    menu_1c3_refresh_rows();
    menu_1c3_list_create();
    menu_1c3_selected_row_us = -1;
    first = &menu_1c3_rows_us[i];
    if (first->label_id) {
        row = first;
        selected = -1;
        while (row->label_id && selected < 0) {
            if (row->flag) selected = i;
            row++;
            i++;
        }
        menu_1c3_selected_row_us = selected;
    }
    if (menu_1c3_selected_row_us < 0 && D_L01_001D94A0 != 0) menu_1c3_selected_row_us = 0;
    if (menu_1c3_saved_selection_us >= 0) list_widget_select_row(list_widget_get_us(0), menu_1c3_saved_selection_us);
    menu_1c3_saved_selection_us = -1;
    menu_1c3_shown_row_us = -1;
    gui_element_set_visible(0x4E0003, 0);
    gui_sprite_set_fade_frames_by_id_us(0x4E0003, 1, 10);
}
/* localdecomp:end func_L01_00498E28 */
