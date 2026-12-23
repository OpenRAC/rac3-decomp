#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_screen_start_mp.h"

/* localdecomp:start func_L39_005E6388 */
typedef struct MpPauseElement {
    s32 id;
    u8 pad4[0x2C];
} MpPauseElement;

extern MpPauseElement pause_screen_mp_elements[];
extern s32 D_L39_00243B74[2];
extern f32 mp_text_screen_width;
extern s32 D_001D8470_sda __attribute__((section(".sdata")));
__asm__(".extern D_001D8470_sda, 4");
extern s32 D_001D8448_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8448_sda, 8");

extern s32 gui_context_index(void);
extern void mp_text_buffer_clear(s32);
extern void mp_screen_fade_set(s32, s32);
extern void pause_menu_root_stop(void);
extern void font_select(s32);
extern s32 text_get(s32);
extern s32 font_string_width(f32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern s32 gui_frame_build_mp(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_table_create_pause(void *);
extern s32 gui_slot_assign(s32, s32);
extern void mp_pause_list_setup(void);
extern void mp_option_rows_refresh(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern s32 list_widget_get(s32);
extern void list_widget_select_row(void *, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* Start callback of a multiplayer menu (probably the in-game pause menu): clears its state,
   builds the titled frame with the title scale and angle fitted to the text width, creates the
   menu's elements and fills its option list with the last selected row. */
void pause_screen_start_mp(void) {
    s32 list;
    s32 j;
    s32 *slot;
    f32 title_fit;
    f32 angle;
    f32 min_width = 0.0f;
    f32 max_width = 0.49f;
    f32 min_angle = 6.0f;
    f32 max_angle = 11.0f;
    MpPauseElement *element;

    mp_text_buffer_clear(gui_context_index());
    mp_screen_fade_set(gui_context_index(), 1);
    D_001D8470_sda = 0;
    for (j = 3, slot = D_L39_00243B74; j >= 0; j--) {
        *slot-- = -1;
    }
    pause_menu_root_stop();
    font_select(0);
    title_fit = (f32)font_string_width(1.2f, text_get(0x107), -1) / mp_text_screen_width;
    if (max_width < title_fit) {
        title_fit = max_width;
    }
    title_fit = (title_fit - min_width) / (max_width - min_width);
    angle = lerp(min_angle, max_angle, title_fit);
    if (max_angle < angle) {
        angle = max_angle;
    } else if (angle < min_angle) {
        angle = min_angle;
    }
    gui_frame_build_mp(0x10, angle, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                      text_get(0x107), 0xD0006, 0x124, 0xD0007, 0xCD5);
    element = pause_screen_mp_elements;
    gui_table_create_pause(element);
    gui_slot_assign(0x11, 0x1C0000);
    for (; element->id != 0; element++) {
        gui_element_set_flags(element->id, 0x2000, 1);
    }
    mp_pause_list_setup();
    mp_option_rows_refresh();
    gui_element_set_visible(0x1C0003, 0);
    gui_sprite_set_fade_frames_by_id(0x1C0003, 1, 8);
    list = list_widget_get(gui_context_index());
    list_widget_select_row((void *)list, D_001D8448_sda[gui_context_index()]);
}
/* localdecomp:end func_L39_005E6388 */
