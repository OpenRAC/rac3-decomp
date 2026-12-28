#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/*
 * NTSC-U version of `pause_screen_start_mp` in src/levels/shared/ui/pause_screen_start_mp.c.
 * Constants changed from PAL to NTSC-U: 8 -> 10.
 */
/* localdecomp:start func_L39_005E3E18 */

extern MpPauseElement camera_options_elements[];
extern s32 D_L39_00243CDC[2];
extern f32 mp_text_screen_width_us;
extern s32 D_001D8458_sda_005E3E18 __attribute__((section(".sdata")));
__asm__(".extern D_001D8458_sda_005E3E18, 4");
extern s32 D_001D8430_sda_005E3E18[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8430_sda_005E3E18, 8");

extern s32 gui_context_index(void);
extern void mp_text_buffer_clear(s32);
extern void mp_screen_fade_set(s32, s32);
extern void func_L01_0047AC50_005E3E18(void);
extern void func_00389920(s32);
extern s32 text_get_us(s32);
extern s32 font_string_width_us(f32, s32, s32);
extern f32 lerp_us(f32, f32, f32);
extern void gui_frame_build_mp(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_table_create_pause(void *);
extern s32 gui_slot_assign_us(s32, s32);
extern void mp_pause_list_setup(void);
extern void mp_option_rows_refresh_us(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern s32 list_widget_get_us(s32);
extern void list_widget_select_row(void *, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* Sets up a menu screen: clears four slots, computes a scale from a text width using lerp, and
 * calls `gui_frame_build_mp` with a list of widget ids, then initialises each entry of a table. */
void pause_screen_start_mp_us(void) {
    s32 i;
    s32 j;
    s32 *q;
    f32 x;
    f32 r;
    f32 lo = 0.0f;
    f32 hi = 0.49f;
    f32 a6 = 6.0f;
    f32 b11 = 11.0f;
    MpPauseElement *p;

    mp_text_buffer_clear(gui_context_index());
    mp_screen_fade_set(gui_context_index(), 1);
    D_001D8458_sda_005E3E18 = 0;
    for (j = 3, q = D_L39_00243CDC; j >= 0; j--) {
        *q-- = -1;
    }
    func_L01_0047AC50_005E3E18();
    func_00389920(0);
    x = (f32)font_string_width_us(1.2f, text_get_us(0x107), -1) / mp_text_screen_width_us;
    if (hi < x) {
        x = hi;
    }
    x = (x - lo) / (hi - lo);
    r = lerp_us(a6, b11, x);
    if (b11 < r) {
        r = b11;
    } else if (r < a6) {
        r = a6;
    }
    gui_frame_build_mp(0x10, r, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                      text_get_us(0x107), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5);
    p = camera_options_elements;
    gui_table_create_pause(p);
    gui_slot_assign_us(0x11, 0x1C0000);
    for (; p->element_id != 0; p++) {
        gui_element_set_flags(p->element_id, 0x2000, 1);
    }
    mp_pause_list_setup();
    mp_option_rows_refresh_us();
    gui_element_set_visible(0x1C0003, 0);
    gui_sprite_set_fade_frames_by_id_us(0x1C0003, 1, 10);
    i = list_widget_get_us(gui_context_index());
    list_widget_select_row((void *)i, D_001D8430_sda_005E3E18[gui_context_index()]);
}
/* localdecomp:end func_L39_005E3E18 */
