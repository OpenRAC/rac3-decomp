#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004A1180 (src/levels/shared/L01_0049FBC8.c): 8 -> 10 */
extern s32 func_0037DF98(s32);
extern void *func_003AED40(s32);
extern s32 func_0037DF98(s32);
extern s32 func_00389D18(f32, s32, s32);
extern void menu_106_enter_us();

/* localdecomp:start func_L01_0049D920 */
typedef struct {
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 enabled;
    u8 pad15[3];
} Entry_004A1180;

extern Entry_004A1180 menu_106_rows_us[];
extern f32 gui_screen_width_l01_us;
extern u8 menu_106_layout_us[];
extern s32 menu_106_selected_row_us;
extern s32 D_L01_001D968C;
extern s32 menu_106_shown_row_us;
__asm__(".extern D_L01_001D9690, 4");
__asm__(".extern D_L01_001D968C, 4");
__asm__(".extern D_L01_001D9688, 4");

extern void menu_106_images_load(void);
extern f32 func_003BEB48(f32, f32, f32);
extern void func_003B3DB8(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E3A80(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E29B8(s32, s32);
extern s32 func_003E34A0(s32, s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void menu_106_gui_create_from_table(void *);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 func_003E3330(s32, f32, f32);
extern s32 func_003E2DE0(s32, s32);
extern s32 func_003E31A8(s32, s32);
extern void menu_106_refresh_unlocks(void);
extern void menu_106_list_create(void);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 func_003E3250(s32, s32, s32);
extern void menu_106_show_selection(void);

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
    Entry_004A1180 *p;
    Entry_004A1180 *q;

    menu_106_images_load();
    ratio = (f32)func_00389D18(1.2f, func_0037DF98(0x106), -1) / gui_screen_width_l01_us;
    if (max < ratio) {
        resize = 0.588000059f / ratio;
        scaled = 1;
        ratio = max;
    }
    ratio = (ratio - min) / (max - min);
    scale = func_003BEB48(low, high, ratio);
    if (high < scale) {
        scale = high;
    } else if (scale < low) {
        scale = low;
    }
    func_003B3DB8(0x10, scale, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                  func_0037DF98(0x106), 0xD0006, 0x124, 0xD0007, 0xCD5);
    func_003E3A80(0xD0009, func_0037DF98(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    func_003E29B8(0xD0009, 1);
    func_003E3A80(0xD000A, func_0037DF98(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    func_003E29B8(0xD000A, 1);
    func_003E34A0(0xD000B, 0xD0009, 0xD000A);
    if (scaled) {
        gui_element_set_size(0xD0005, resize, resize);
    }
    menu_106_gui_create_from_table(menu_106_layout_us);
    gui_text_set_shrink_to_fit(0x570005, 1);
    func_003E3330(0x570005, 0.49f, 0.0f);
    func_003E2DE0(0x11, 0x570000);
    func_003E29B8(0x570006, 1);
    func_003E31A8(0x570009, (s32)func_003AED40(0));
    menu_106_refresh_unlocks();
    menu_106_list_create();
    menu_106_selected_row_us = -1;
    p = &menu_106_rows_us[i];
    if (p->id) {
        selected = -1;
        q = p;
        do {
            if (q->enabled) {
                selected = i;
            }
            q++;
            i++;
        } while (q->id && selected < 0);
        menu_106_selected_row_us = selected;
    }
    if (menu_106_selected_row_us < 0 && D_L01_001D968C) {
        menu_106_selected_row_us = 0;
    }
    gui_element_set_visible(0x570009, 0);
    gui_element_set_sprite(0x570009, 0);
    func_003E3250(0x570009, 1, 10);
    menu_106_shown_row_us = -1;
    menu_106_show_selection();
}
/* localdecomp:end func_L01_0049D920 */
