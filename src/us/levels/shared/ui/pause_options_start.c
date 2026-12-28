#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U version of `pause_options_start`. Constants changed from PAL to NTSC-U: 8 -> 10. */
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
extern s32 text_get_us(s32);
extern s32 font_string_width_us(s32, s32, f32);
extern f32 lerp_us(f32, f32, f32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font_us(s32, s32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern void gui_table_create_pause(void *);
extern s32 gui_slot_assign_us(s32, s32);
extern void *image_loader_get_us(s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, s32);
extern void pause_options_menu_list_create(void);
extern void pause_options_refresh_toggle_labels(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern s32 gui_context_index(void);
extern s32 list_widget_get_us(s32);
extern void list_widget_select_row(void *, s32);

/* Start callback of the pause options menu: creates its image loader, fits the title, builds the
   frame, elements and list, and restores this context's selected row. */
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
    x = (f32)font_string_width_us(text_get_us(0x107), -1, 1.2f) / gui_screen_width_l01_us;
    if (hi < x) x = hi;
    x = (x - lo) / (hi - lo);
    r = lerp_us(a, b, x);
    if (b < r) r = b;
    else if (r < a) r = a;
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get_us(0x107), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, r);
    gui_text_create_us(0xD0009, text_get_us(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD0009, 1);
    gui_text_create_us(0xD000A, text_get_us(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font_us(0xD000A, 1);
    gui_container_add_two_us(0xD000B, 0xD0009, 0xD000A);
    gui_table_create_pause(pause_options_gui_table_us);
    gui_slot_assign_us(0x11, 0x1C0000);
    gui_sprite_set_image_loader_by_id_us(0x1C0003, (s32)image_loader_get_us(0));
    pause_options_menu_list_create();
    pause_options_refresh_toggle_labels();
    gui_element_set_visible(0x1C0003, 0);
    gui_sprite_set_fade_frames_by_id_us(0x1C0003, 1, 10);
    s = list_widget_get_us(gui_context_index());
    list_widget_select_row((void *)s, D_L01_001D8E18_0048DE38[gui_context_index()]);
}
/* localdecomp:end func_L01_0048DE38 */
