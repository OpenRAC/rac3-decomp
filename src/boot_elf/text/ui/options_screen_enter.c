#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/options_screen_enter.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void *image_loader_get(s32);
extern void *image_loader_get();
extern void options_screen_build();
/* --- end of declarations from other files --- */


extern s32 options_preview_row;
extern s32 options_screen_state;
extern u8 options_screen_layout[];
extern f32 gui_screen_width;
extern void options_load_images();
extern void font_select(s32);
extern s32 text_get();
extern s32 font_string_width(f32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern void gui_build_from_table();
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern void options_build_list();
/* localdecomp:start func_003B55D8 */
/* the copy of func_003B5220 */
__asm__(".extern D_001D89BC, 4");
__asm__(".extern D_001D89E4, 4");
extern void options_refresh_values(void);
/* Enter callback of the options screen: resets the selection and popup state, sets up the
   preview player, builds the frame and layout, shrinks the title if text 0x107 is too wide, then
   fills the option list. */
void options_screen_build(void) {
    s32 title_shrunk = 0;
    f32 max_width = 0.49f;
    f32 scale = 0.0f;
    f32 base = 0.0f;
    f32 min_frame_width = 6.0f;
    f32 max_frame_width = 11.0f;
    f32 title_width, frame_width;
    options_preview_row = -1;
    options_screen_state = 0;
    options_load_images();
    font_select(0);
    title_width = (f32)font_string_width(1.2f, text_get(0x107), -1) / gui_screen_width;
    if (max_width < title_width) {
        title_shrunk = 1;
        scale = 0.588000059f / title_width;
        title_width = max_width;
    }
    frame_width = lerp(min_frame_width, max_frame_width, (title_width - base) / max_width);
    if (max_frame_width < frame_width) frame_width = max_frame_width;
    else if (frame_width < min_frame_width) frame_width = min_frame_width;
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, frame_width, 0xD0008, text_get(0x107), 0xD0006, 0xFF, 0xD0007, 0xCD5);
    if (title_shrunk) gui_element_set_size_by_id(0xD0005, scale, scale);
    gui_build_from_table(options_screen_layout);
    gui_text_create(0x1C0004, text_get(0x1EBD), 0x8066CCFF, 0.5f, 0.932f, 0.9f, 0.9f);
    gui_element_set_alignment(0x1C0004, 3, 3);
    gui_element_set_flags_by_id(0x1C0004, 0x2040, 1);
    gui_container_add(0x1C0000, 0x1C0004);
    gui_slot_assign(0x11, 0x1C0000);
    gui_element_set_visible_by_id(0x1C0003, 0);
    gui_sprite_set_image_loader_by_id(0x1C0003, image_loader_get(0));
    gui_sprite_set_sprite_by_id(0x1C0003, 5);
    gui_sprite_set_fade_frames_by_id(0x1C0003, 1, 8);
    options_build_list();
    options_refresh_values();
}
/* localdecomp:end func_003B55D8 */
