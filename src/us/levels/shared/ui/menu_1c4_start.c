#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* NTSC-U version of `menu_1c4_start`. Constants changed from PAL to NTSC-U: 8 -> 10. */
/* localdecomp:start func_L01_00499D88 */
extern char menu_1c4_prompt_format_us[];
extern char menu_1c4_prompt_1b84_text_us[8], menu_1c4_prompt_1b83_text_us[8];
extern s32 menu_1c4_slide_state_us, menu_1c4_locked_rows_browsable_us, menu_1c4_selected_row_us;
extern s32 menu_1c4_current_picture_id_us, D_L01_001D9500_00499D88, menu_1c4_next_picture_id_us;
__asm__(".extern D_L01_001D9530, 8");
__asm__(".extern D_L01_001D9550, 8");
__asm__(".extern D_L01_001D94F0, 4");
__asm__(".extern D_L01_001D94F4, 4");
__asm__(".extern D_L01_001D94F8, 4");
__asm__(".extern D_L01_001D94FC, 4");
__asm__(".extern D_L01_001D9500_00499D88, 4");
__asm__(".extern D_L01_001D9504, 4");
extern f32 gui_screen_width_l01_us;
extern struct Menu1c4Rows menu_1c4_rows_us[];
extern u8 menu_1c4_layout_table_us[];
extern char *text_get_us(s32);
extern s32 libc_sprintf(char *, char *, char *);
extern void menu_1c4_image_loader_start(void);
extern s32 font_string_width_us(char *, s32, f32);
extern f32 lerp_us(f32, f32, f32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern void gui_element_set_text(s32, char *);
extern void gui_element_set_size(s32, f32, f32);
extern void menu_1c4_gui_table_create(void *);
extern void gui_text_create_us(s32, char *, s32, f32, f32, f32, f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_container_add_us(s32, s32);
extern void gui_slot_assign_us(s32, s32);
extern char *image_loader_get_us(s32);
extern void gui_sprite_set_image_loader_by_id_us(s32, char *);
extern void func_L01_0049A5B0_00499D88(void);
extern void gui_container_set_flags_l01(s32, s32, s32);
extern void gui_element_set_font_us(s32, s32);
extern void menu_1c4_load_next_picture(void), menu_1c4_load_previous_picture(void);
extern void gui_element_set_visible(s32, s32), gui_element_set_sprite(s32, s32);
extern void gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);

/* Enter callback of the menu titled with text 0x1C4: formats the two side prompts, builds the
   frame (shrinking a title that is too wide), layout and image widgets, selects the first
   unlocked row (or row 0 if locked rows can be browsed) and loads the pictures of the neighboring
   rows. */
void menu_1c4_start_us(void) {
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
    struct Menu1c4Rows *row;
    struct Menu1c4Rows *first;
    libc_sprintf(menu_1c4_prompt_1b84_text_us, menu_1c4_prompt_format_us, text_get_us(0x1B84));
    libc_sprintf(menu_1c4_prompt_1b83_text_us, menu_1c4_prompt_format_us, text_get_us(0x1B83));
    menu_1c4_slide_state_us = 0;
    menu_1c4_image_loader_start();
    ratio = (f32)font_string_width_us(text_get_us(0x1C4), -1, 1.2f) / gui_screen_width_l01_us;
    if (ratio > maxWidth) {
        scale = 1;
        zoom = 0.58800006f / ratio;
        ratio = maxWidth;
    }
    width = lerp_us(low, high, (ratio - zero) / maxWidth);
    if (width > high) width = high;
    else if (width < low) width = low;
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get_us(0x1C4), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, width);
    gui_element_set_text(0xD0006, menu_1c4_prompt_1b84_text_us);
    gui_element_set_text(0xD0007, menu_1c4_prompt_1b83_text_us);
    if (scale) gui_element_set_size(0xD0005, zoom, zoom);
    menu_1c4_gui_table_create(menu_1c4_layout_table_us);
    gui_text_create_us(0x500009, text_get_us(0xCD5), 0x8066CCFF, 0.5f, 0.931999981f, 0.9f, 0.9f);
    gui_element_set_shadow_offset(0x500009, 0.00449999981f, 0.00449999981f);
    gui_element_set_flags(0x500009, 0x40, 1);
    gui_container_add_us(0x500000, 0x500009);
    gui_slot_assign_us(0x11, 0x500000);
    gui_sprite_set_image_loader_by_id_us(0x500003, image_loader_get_us(0));
#ifndef VERSION_ASIA
    gui_sprite_set_image_loader_by_id_us(0x500004, image_loader_get_us(1));
    gui_sprite_set_image_loader_by_id_us(0x500005, image_loader_get_us(2));
#endif
    func_L01_0049A5B0_00499D88();
    gui_container_set_flags_l01(0x500008, 1, 1);
    gui_element_set_font_us(0x500008, 1);
    menu_1c4_selected_row_us = -1;
    first = &menu_1c4_rows_us[i];
    if (first->label_id) {
        row = first;
        selected = -1;
        while (row->label_id && selected < 0) {
            if (row->flag) selected = i;
            row++;
            i++;
        }
        menu_1c4_selected_row_us = selected;
    }
    if (menu_1c4_selected_row_us < 0 && menu_1c4_locked_rows_browsable_us != 0) menu_1c4_selected_row_us = 0;
    if (menu_1c4_selected_row_us >= 0) {
        menu_1c4_current_picture_id_us = 0x500003;
        D_L01_001D9500_00499D88 = 0x500004;
        menu_1c4_next_picture_id_us = 0x500005;
        menu_1c4_load_next_picture();
        menu_1c4_load_previous_picture();
    }
    gui_element_set_visible(menu_1c4_current_picture_id_us, 0);
    gui_element_set_sprite(menu_1c4_current_picture_id_us, 0);
    gui_sprite_set_fade_frames_by_id_us(menu_1c4_current_picture_id_us, 1, 10);
}
/* localdecomp:end func_L01_00499D88 */
