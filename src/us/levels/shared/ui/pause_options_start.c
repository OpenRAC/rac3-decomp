#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00491630 (src/levels/shared/L01_00491630.c): 8 -> 10 */
extern void pause_options_start_us(void);

/* localdecomp:start func_L01_0048DE38 */
extern s32 D_L01_001D8E50_0048DE38;
__asm__(".extern D_L01_001D8E50_0048DE38, 4");
extern s32 D_L01_001D8E28_0048DE38[4] __attribute__((section(".sdata")));
extern s32 D_L01_001D8E18_0048DE38[2];
__asm__(".extern D_L01_001D8E18_0048DE38, 8");
extern f32 gui_screen_width_l01_us;
extern u8 pause_options_gui_table_us[];
extern void pause_options_image_loader_start(void);
extern void func_00389920(s32);
extern s32 func_0037DF98(s32);
extern s32 func_00389D18(s32, s32, f32);
extern f32 func_003BEB48(f32, f32, f32);
extern void func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_003E3A80(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E29B8(s32, s32);
extern s32 func_003E34A0(s32, s32, s32);
extern void gui_table_create_pause(void *);
extern s32 func_003E2DE0(s32, s32);
extern void *func_003AED40(s32);
extern s32 func_003E31A8(s32, s32);
extern void pause_options_menu_list_create(void);
extern void pause_options_refresh_toggle_labels(void);
extern void gui_element_set_visible(s32, s32);
extern s32 func_003E3250(s32, s32, s32);
extern s32 gui_context_index(void);
extern s32 func_003B46F0(s32);
extern void list_widget_select_row(void *, s32);

void pause_options_start_us(void) {
    s32 i;
    s32 s;
    f32 x;
    f32 r;
    f32 lo, hi;
    f32 a, b;

    D_L01_001D8E50_0048DE38 = 0;
    lo = 0.0f;
    hi = 0.49f;
    a = 6.0f;
    b = 11.0f;
    for (i = 0; i < 4; i++) {
        D_L01_001D8E28_0048DE38[i] = -1;
    }
    pause_options_image_loader_start();
    func_00389920(0);
    x = (f32)func_00389D18(func_0037DF98(0x107), -1, 1.2f) / gui_screen_width_l01_us;
    if (hi < x) x = hi;
    x = (x - lo) / (hi - lo);
    r = func_003BEB48(a, b, x);
    if (b < r) r = b;
    else if (r < a) r = a;
    func_003B3DB8(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, func_0037DF98(0x107), 0xD0006, 0x124, 0xD0007, 0xCD5, r);
    func_003E3A80(0xD0009, func_0037DF98(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    func_003E29B8(0xD0009, 1);
    func_003E3A80(0xD000A, func_0037DF98(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    func_003E29B8(0xD000A, 1);
    func_003E34A0(0xD000B, 0xD0009, 0xD000A);
    gui_table_create_pause(pause_options_gui_table_us);
    func_003E2DE0(0x11, 0x1C0000);
    func_003E31A8(0x1C0003, (s32)func_003AED40(0));
    pause_options_menu_list_create();
    pause_options_refresh_toggle_labels();
    gui_element_set_visible(0x1C0003, 0);
    func_003E3250(0x1C0003, 1, 10);
    s = func_003B46F0(gui_context_index());
    list_widget_select_row((void *)s, D_L01_001D8E18_0048DE38[gui_context_index()]);
}
/* localdecomp:end func_L01_0048DE38 */
