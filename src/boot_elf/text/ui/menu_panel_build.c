#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/menu_panel_build.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B8DF0.c's earlier functions */
extern s32 level_sound_play(s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
extern void front_end_idle_reset(void);
extern void gui_draw_framed_message(void *, u32, void *, s32, s32, s32, s32, void *, void *, s32);

extern f32 menu_panel_x, menu_panel_y, menu_panel_width, menu_panel_height, menu_panel_border_x, menu_panel_border_y;
extern f32 menu_panel_bar_x[2];
extern f32 menu_panel_bar_y[];
extern f32 menu_panel_bar_width[];
extern f32 menu_panel_bar_height[];
extern void gui_title_fit(s32, void *, void *);
extern s32 gui_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_slot_assign(s32, s32);
/* localdecomp:start func_003B9650 */
__asm__(".extern D_001D8BA0, 4");
__asm__(".extern D_001D8BA4, 4");
__asm__(".extern D_001D8BA8, 4");
__asm__(".extern D_001D8BAC, 4");
__asm__(".extern D_001D8BB0, 4");
__asm__(".extern D_001D8BB4, 4");
__asm__(".extern D_001D8B60, 8");
extern f32 menu_panel_x, menu_panel_y, menu_panel_width, menu_panel_height, menu_panel_border_x, menu_panel_border_y;
extern f32 menu_panel_bar_x[2];
extern f32 menu_panel_bar_y[];
extern f32 menu_panel_bar_width[];
extern f32 menu_panel_bar_height[];
extern void font_select(s32);
extern void gui_title_fit(s32, void *, void *);
extern s32 gui_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_slot_assign(s32, s32);
/* Builds a framed panel under parent: four frame images, a backing box, a title string (its
   scale fitted to the text width), optional left and right button labels and four more boxes
   from the table at `menu_panel_bar_x`, all added to panel. Returns nonzero only if every widget call
   succeeded. */
s32 gui_frame_build(s32 parent_id, s32 panel_id, s32 image2_id, s32 image3_id, s32 image0_id, s32 image1_id, s32 box_id, s32 title_id, f32 f, s32 rect_id, s32 title_text,
                  s32 left_label_id, s32 left_string, s32 right_label_id, s32 right_string) {
    f32 title_scale;
    f32 image_value;
    s32 ok, i;
    long base; s32 id;
    image_value = f;
    font_select(0);
    title_scale = 1.0f;
    gui_title_fit(title_text, &title_scale, &image_value);
    ok = gui_container_create(panel_id) != 0;
    { s32 t = gui_model_create(image0_id, 0x35, 0x331465B7, menu_panel_x, menu_panel_y, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = gui_model_create(image1_id, 0x36, 0x802299DE, menu_panel_x, menu_panel_y, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = gui_model_create(image2_id, 0x33, 0x332299DE, menu_panel_x, menu_panel_y, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = gui_model_create(image3_id, 0x34, 0x332299DE, menu_panel_x, menu_panel_y, 1.0f, 1.0f, image_value) != 0; ok = ok & t; }
    { s32 t = gui_sprite_create(box_id, 0x331465B7, 0, menu_panel_x, menu_panel_y, menu_panel_width, menu_panel_height) != 0; ok = ok & t; }
    { s32 t = gui_outline_create(rect_id, 0x332299DE, menu_panel_x, menu_panel_y, menu_panel_width, menu_panel_height, menu_panel_border_x, menu_panel_border_y) != 0; ok = ok & t; }
    { s32 t = gui_container_add_six(panel_id, image2_id, image3_id, image0_id, image1_id, box_id, rect_id) != 0; ok = ok & t; }
    { s32 t = gui_text_create(title_id, title_text, 0x8066CCFF, 0.5f, 0.0745f, title_scale, title_scale) != 0; ok = ok & t; }
    { s32 t = gui_container_add(panel_id, title_id) != 0; ok = ok & t; }
    { s32 t = gui_element_set_flags_by_id(title_id, 0x40, 1) != 0; ok = ok & t; }
    if (left_label_id != 0) {
        { s32 t = gui_text_create(left_label_id, left_string ? text_get(left_string) : 0, 0x8066CCFF, 0.1675f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = gui_element_set_flags_by_id(left_label_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = gui_container_add(panel_id, left_label_id) != 0; ok = ok & t; }
    }
    if (right_label_id != 0) {
        { s32 t = gui_text_create(right_label_id, right_string ? text_get(right_string) : 0, 0x8066CCFF, 0.8325f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = gui_element_set_flags_by_id(right_label_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = gui_container_add(panel_id, right_label_id) != 0; ok = ok & t; }
    }
    base = 0x590000;
    for (i = 0; i < 4; i++) {
        id = i + (s32)base;
        { s32 t = gui_sprite_create(id, 0x332299DE, 0, menu_panel_bar_x[i * 4], menu_panel_bar_y[i * 4], menu_panel_bar_width[i * 4], menu_panel_bar_height[i * 4]) != 0; ok = ok & t; }
        { s32 t = gui_sprite_set_sprite_by_id(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = gui_container_add(panel_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = gui_slot_assign(parent_id, panel_id) != 0;
        return ok & t;
    }
}
/* localdecomp:end func_003B9650 */
