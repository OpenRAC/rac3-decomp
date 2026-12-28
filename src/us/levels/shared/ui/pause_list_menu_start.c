#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U version of `pause_list_menu_start`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern void *image_loader_get_us(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 text_get_us(s32);
extern void pause_list_menu_start_us();

/* localdecomp:start func_L01_0048F0D0 */
extern s32 pause_list_menu_previous_selection_us;
__asm__(".extern D_L01_001D8E9C, 4");
extern s32 D_L01_001D8EA8_0048F0D0;
extern f32 gui_screen_width_l01_us;
extern u8 pause_list_menu_elements_us[];
extern void pause_list_menu_images_load(void);
extern void func_00389920(s32);
extern s32 font_string_width_us(s32, s32, f32);
extern f32 lerp_us(f32, f32, f32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create_us(s32, s32, s32, f32, f32, f32, f32);
extern void gui_element_set_font_us(s32, s32);
extern void gui_container_add_us(s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void pause_menu_create_elements(void *);
extern void gui_slot_assign_us(s32, s32);
extern void gui_sprite_set_image_loader_by_id_us(s32, void *);
extern void gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern void pause_list_menu_list_create(void);

/* same shape as `menu_1c4_start` in L01_0049D5E8.c */
void pause_list_menu_start_us(void) {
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
    pause_list_menu_previous_selection_us = -1;
    D_L01_001D8EA8_0048F0D0 = 0;
    pause_list_menu_images_load();
    func_00389920(0);
    ratio = (f32)font_string_width_us(text_get_us(0x162), -1, 1.2f) / gui_screen_width_l01_us;
    if (ratio > maxWidth) {
        scale = 1;
        zoom = 0.58800006f / ratio;
        ratio = maxWidth;
    }
    width = lerp_us(low, high, (ratio - zero) / maxWidth);
    if (width > high) width = high;
    else if (width < low) width = low;
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get_us(0x162), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, width);
    gui_text_create_us(0xD0009, text_get_us(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD0009, 1);
    gui_container_add_us(0xD000B, 0xD0009);
    if (scale) gui_element_set_size(0xD0005, zoom, zoom);
    pause_menu_create_elements(pause_list_menu_elements_us);
    gui_slot_assign_us(0x11, 0x1C0000);
    gui_sprite_set_image_loader_by_id_us(0x1C0003, image_loader_get_us(0));
    gui_element_set_visible(0x1C0003, 0);
    gui_sprite_set_fade_frames_by_id_us(0x1C0003, 1, 10);
    pause_list_menu_list_create();
}
/* localdecomp:end func_L01_0048F0D0 */
