#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0049C688 (src/levels/shared/L01_0049C688.c): 8 -> 10 */
extern void *func_003AED40(s32);
extern s32 *func_003B46F0(s32);
extern s32 func_0037DF98(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void menu_1c3_start_us();

/* localdecomp:start func_L01_00498E28 */
typedef struct Menu1c3Row {
    s32 text;
    u8 pad[16];
    u8 enabled;
    u8 tail[3];
} Menu1c3Row;
extern s32 menu_1c3_shown_row_us, D_L01_001D94A0, menu_1c3_saved_selection_us, menu_1c3_selected_row_us;
__asm__(".extern D_L01_001D9498, 4");
__asm__(".extern D_L01_001D94A0, 4");
__asm__(".extern D_L01_001D94A4, 4");
__asm__(".extern D_L01_001D94A8, 4");
extern f32 gui_screen_width_l01_us;
extern Menu1c3Row menu_1c3_rows_us[];
extern u8 menu_1c3_layout_table_us[];
extern void menu_1c3_image_loader_start(void);
extern s32 func_00389D18(s32, s32, f32);
extern f32 func_003BEB48(f32, f32, f32);
extern void func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void menu_1c3_gui_table_create(void *);
extern void func_003E2DE0(s32, s32);
extern void func_003E31A8(s32, void *);
extern void menu_1c3_refresh_rows(void);
extern void menu_1c3_list_create(void);
extern void list_widget_select_row(s32 *, s32);
extern void func_003E3250(s32, s32, s32);

void menu_1c3_start_us(void) {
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
    Menu1c3Row *row;
    Menu1c3Row *first;
    menu_1c3_image_loader_start();
    ratio = (f32)func_00389D18(func_0037DF98(0x1C3), -1, 1.2f) / gui_screen_width_l01_us;
    if (ratio > maxWidth) {
        scale = 1;
        zoom = 0.58800006f / ratio;
        ratio = maxWidth;
    }
    width = func_003BEB48(low, high, (ratio - zero) / maxWidth);
    if (width > high) width = high;
    else if (width < low) width = low;
    func_003B3DB8(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, func_0037DF98(0x1C3), 0xD0006, 0x124, 0xD0007, 0xCD5, width);
    if (scale) gui_element_set_size(0xD0005, zoom, zoom);
    menu_1c3_gui_table_create(menu_1c3_layout_table_us);
    func_003E2DE0(0x11, 0x4E0000);
    func_003E31A8(0x4E0003, func_003AED40(1));
    gui_element_set_sprite(0x4E0003, 0);
    menu_1c3_refresh_rows();
    menu_1c3_list_create();
    menu_1c3_selected_row_us = -1;
    first = &menu_1c3_rows_us[i];
    if (first->text) {
        row = first;
        selected = -1;
        while (row->text && selected < 0) {
            if (row->enabled) selected = i;
            row++;
            i++;
        }
        menu_1c3_selected_row_us = selected;
    }
    if (menu_1c3_selected_row_us < 0 && D_L01_001D94A0 != 0) menu_1c3_selected_row_us = 0;
    if (menu_1c3_saved_selection_us >= 0) list_widget_select_row(func_003B46F0(0), menu_1c3_saved_selection_us);
    menu_1c3_saved_selection_us = -1;
    menu_1c3_shown_row_us = -1;
    gui_element_set_visible(0x4E0003, 0);
    func_003E3250(0x4E0003, 1, 10);
}
/* localdecomp:end func_L01_00498E28 */
