#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004928C8 (src/levels/shared/L01_004928C8.c): 8 -> 10 */
extern void *func_003AED40(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 func_0037DF98(s32);
extern void pause_list_menu_start_us();

/* localdecomp:start func_L01_0048F0D0 */
extern s32 pause_list_menu_previous_selection_us;
__asm__(".extern D_L01_001D8E9C, 4");
extern s32 D_L01_001D8EA8_0048F0D0;
extern f32 gui_screen_width_l01_us;
extern u8 pause_list_menu_elements_us[];
extern void pause_list_menu_images_load(void);
extern void func_00389920(s32);
extern s32 func_0037DF98(s32);
extern s32 func_00389D18(s32, s32, f32);
extern f32 func_003BEB48(f32, f32, f32);
extern void func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_003E3A80(s32, s32, s32, f32, f32, f32, f32);
extern void func_003E29B8(s32, s32);
extern void func_003E30C8(s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void pause_menu_create_elements(void *);
extern void func_003E2DE0(s32, s32);
extern void func_003E31A8(s32, void *);
extern s32 gui_element_set_visible(s32, s32);
extern void func_003E3250(s32, s32, s32);
extern void pause_list_menu_list_create(void);

/* same shape as func_L01_0049D5E8 in L01_0049D5E8.c */
void pause_list_menu_start_us(void) {
    s32 scale = 0;
    f32 width;
    f32 ratio;
    f32 maxWidth = 0.49f;
    f32 low = 6.0f;
    f32 high = 11.0f;
    f32 zoom = 0.0f;
    f32 zero = 0.0f;
    pause_list_menu_previous_selection_us = -1;
    D_L01_001D8EA8_0048F0D0 = 0;
    pause_list_menu_images_load();
    func_00389920(0);
    ratio = (f32)func_00389D18(func_0037DF98(0x162), -1, 1.2f) / gui_screen_width_l01_us;
    if (ratio > maxWidth) {
        scale = 1;
        zoom = 0.58800006f / ratio;
        ratio = maxWidth;
    }
    width = func_003BEB48(low, high, (ratio - zero) / maxWidth);
    if (width > high) width = high;
    else if (width < low) width = low;
    func_003B3DB8(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, func_0037DF98(0x162), 0xD0006, 0x124, 0xD0007, 0xCD5, width);
    func_003E3A80(0xD0009, func_0037DF98(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    func_003E29B8(0xD0009, 1);
    func_003E30C8(0xD000B, 0xD0009);
    if (scale) gui_element_set_size(0xD0005, zoom, zoom);
    pause_menu_create_elements(pause_list_menu_elements_us);
    func_003E2DE0(0x11, 0x1C0000);
    func_003E31A8(0x1C0003, func_003AED40(0));
    gui_element_set_visible(0x1C0003, 0);
    func_003E3250(0x1C0003, 1, 10);
    pause_list_menu_list_create();
}
/* localdecomp:end func_L01_0048F0D0 */
