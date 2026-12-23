#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0049D5E8 (src/levels/shared/L01_0049D5E8.c): 8 -> 10 */
/* localdecomp:start func_L01_00499D88 */
typedef struct Menu1c4StartRow {
    s32 text;
    u8 pad[16];
    u8 enabled;
    u8 tail[3];
} Menu1c4StartRow;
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
extern Menu1c4StartRow menu_1c4_rows_us[];
extern u8 menu_1c4_layout_table_us[];
extern char *func_0037DF98(s32);
extern s32 libc_sprintf(char *, char *, char *);
extern void menu_1c4_image_loader_start(void);
extern s32 func_00389D18(char *, s32, f32);
extern f32 func_003BEB48(f32, f32, f32);
extern void func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern void gui_element_set_text(s32, char *);
extern void gui_element_set_size(s32, f32, f32);
extern void menu_1c4_gui_table_create(void *);
extern void func_003E3A80(s32, char *, s32, f32, f32, f32, f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);
extern void func_003E30C8(s32, s32);
extern void func_003E2DE0(s32, s32);
extern char *func_003AED40(s32);
extern void func_003E31A8(s32, char *);
extern void func_L01_0049A5B0_00499D88(void);
extern void func_L01_00514680(s32, s32, s32);
extern void func_003E29B8(s32, s32);
extern void menu_1c4_load_next_picture(void), menu_1c4_load_previous_picture(void);
extern void gui_element_set_visible(s32, s32), gui_element_set_sprite(s32, s32);
extern void func_003E3250(s32, s32, s32);

void menu_1c4_start_us(void) {
    s32 i = 0;
    s32 scale = 0;
    f32 width;
    f32 ratio;
    f32 maxWidth = 0.49f;
    f32 low = 6.0f;
    f32 high = 11.0f;
    f32 zoom = 0.0f;
    f32 zero = 0.0f;
    s32 selected;
    Menu1c4StartRow *row;
    Menu1c4StartRow *first;
    libc_sprintf(menu_1c4_prompt_1b84_text_us, menu_1c4_prompt_format_us, func_0037DF98(0x1B84));
    libc_sprintf(menu_1c4_prompt_1b83_text_us, menu_1c4_prompt_format_us, func_0037DF98(0x1B83));
    menu_1c4_slide_state_us = 0;
    menu_1c4_image_loader_start();
    ratio = (f32)func_00389D18(func_0037DF98(0x1C4), -1, 1.2f) / gui_screen_width_l01_us;
    if (ratio > maxWidth) {
        scale = 1;
        zoom = 0.58800006f / ratio;
        ratio = maxWidth;
    }
    width = func_003BEB48(low, high, (ratio - zero) / maxWidth);
    if (width > high) width = high;
    else if (width < low) width = low;
    func_003B3DB8(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, func_0037DF98(0x1C4), 0xD0006, 0x124, 0xD0007, 0xCD5, width);
    gui_element_set_text(0xD0006, menu_1c4_prompt_1b84_text_us);
    gui_element_set_text(0xD0007, menu_1c4_prompt_1b83_text_us);
    if (scale) gui_element_set_size(0xD0005, zoom, zoom);
    menu_1c4_gui_table_create(menu_1c4_layout_table_us);
    func_003E3A80(0x500009, func_0037DF98(0xCD5), 0x8066CCFF, 0.5f, 0.931999981f, 0.9f, 0.9f);
    gui_element_set_shadow_offset(0x500009, 0.00449999981f, 0.00449999981f);
    gui_element_set_flags(0x500009, 0x40, 1);
    func_003E30C8(0x500000, 0x500009);
    func_003E2DE0(0x11, 0x500000);
    func_003E31A8(0x500003, func_003AED40(0));
    func_003E31A8(0x500004, func_003AED40(1));
    func_003E31A8(0x500005, func_003AED40(2));
    func_L01_0049A5B0_00499D88();
    func_L01_00514680(0x500008, 1, 1);
    func_003E29B8(0x500008, 1);
    menu_1c4_selected_row_us = -1;
    first = &menu_1c4_rows_us[i];
    if (first->text) {
        row = first;
        selected = -1;
        while (row->text && selected < 0) {
            if (row->enabled) selected = i;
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
    func_003E3250(menu_1c4_current_picture_id_us, 1, 10);
}
/* localdecomp:end func_L01_00499D88 */
