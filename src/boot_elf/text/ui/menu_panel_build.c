#include "common.h"
#include "version.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B8DF0.c's earlier functions */
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);

extern f32 menu_panel_x, menu_panel_y, menu_panel_width, menu_panel_height, menu_panel_border_x, menu_panel_border_y;
extern f32 menu_panel_bar_x[2];
extern f32 menu_panel_bar_y[];
extern f32 menu_panel_bar_width[];
extern f32 menu_panel_bar_height[];
extern void gui_title_fit(s32, void *, void *);
extern s32 gui_container_create(s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003B9650 */
#ifdef VERSION_ASIA
extern s32 func_003823D0(s32);
__asm__(".extern gui_frame_x, 4");
__asm__(".extern gui_frame_y, 4");
__asm__(".extern gui_frame_width, 4");
__asm__(".extern gui_frame_height, 4");
__asm__(".extern gui_frame_border_width, 4");
__asm__(".extern gui_frame_border_height, 4");
__asm__(".extern gui_frame_deco_x, 8");
extern f32 gui_frame_x, gui_frame_y, gui_frame_width, gui_frame_height, gui_frame_border_width, gui_frame_border_height;
extern f32 gui_frame_deco_x[2];
extern f32 gui_frame_deco_y[];
extern f32 gui_frame_deco_width[];
extern f32 gui_frame_deco_height[];
extern void func_0038E530(s32);
extern void func_003BB348(s32, void *, void *);
extern s32 func_003B5418(s32);
extern s32 func_003E92A8(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E94F0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8F50(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E8700(s32, s32);
extern s32 gui_text_set_flag_by_id(s32, s32, s32);
s32 gui_frame_build(s32 layer, s32 root_id, s32 image33_id, s32 image34_id, s32 image35_id, s32 image36_id, s32 panel_id, s32 title_id, f32 default_angle, s32 border_id, s32 title,
                  s32 left_id, s32 left_text_id, s32 right_id, s32 right_text_id) {
    f32 title_scale;
    f32 angle;
    s32 ok, i;
    long base; s32 id;
    angle = default_angle;
    func_0038E530(0);
    title_scale = 1.0f;
    func_003BB348(title, &title_scale, &angle);
    ok = func_003B5418(root_id) != 0;
    { s32 t = func_003E92A8(image35_id, 0x35, 0x331465B7, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E92A8(image36_id, 0x36, 0x802299DE, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E92A8(image33_id, 0x33, 0x332299DE, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E92A8(image34_id, 0x34, 0x332299DE, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = func_003E94F0(panel_id, 0x331465B7, 0, gui_frame_x, gui_frame_y, gui_frame_width, gui_frame_height) != 0; ok = ok & t; }
    { s32 t = func_003E9628(border_id, 0x332299DE, gui_frame_x, gui_frame_y, gui_frame_width, gui_frame_height, gui_frame_border_width, gui_frame_border_height) != 0; ok = ok & t; }
    { s32 t = func_003E8F50(root_id, image33_id, image34_id, image35_id, image36_id, panel_id, border_id) != 0; ok = ok & t; }
    { s32 t = func_003E93A0(title_id, title, 0x8066CCFF, 0.5f, 0.0745f, title_scale, title_scale) != 0; ok = ok & t; }
    { s32 t = func_003E89E8(root_id, title_id) != 0; ok = ok & t; }
    { s32 t = func_003E7BF0(title_id, 0x40, 1) != 0; ok = ok & t; }
    { s32 t = gui_text_set_flag_by_id(title_id, 2, 0) != 0; ok = ok & t; }
    if (left_id != 0) {
        { s32 t = func_003E93A0(left_id, left_text_id ? func_003823D0(left_text_id) : 0, 0x8066CCFF, 0.1675f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_003E7BF0(left_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = func_003E89E8(root_id, left_id) != 0; ok = ok & t; }
    }
    if (right_id != 0) {
        { s32 t = func_003E93A0(right_id, right_text_id ? func_003823D0(right_text_id) : 0, 0x8066CCFF, 0.8325f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = func_003E7BF0(right_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = func_003E89E8(root_id, right_id) != 0; ok = ok & t; }
    }
    base = 0x590000;
    for (i = 0; i < 4; i++) {
        id = i + base;
        { s32 t = func_003E94F0(id, 0x332299DE, 0, gui_frame_deco_x[i * 4], gui_frame_deco_y[i * 4], gui_frame_deco_width[i * 4], gui_frame_deco_height[i * 4]) != 0; ok = ok & t; }
        { s32 t = func_003E8200(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = func_003E89E8(root_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = func_003E8700(layer, root_id) != 0;
        return ok & t;
    }
}
#else
__asm__(".extern D_001D8BA0, 4");
__asm__(".extern D_001D8BA4, 4");
__asm__(".extern D_001D8BA8, 4");
__asm__(".extern D_001D8BAC, 4");
__asm__(".extern D_001D8BB0, 4");
__asm__(".extern D_001D8BB4, 4");
__asm__(".extern D_001D8B60, 8");
extern void font_select(s32);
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
        id = i + base;
        { s32 t = gui_sprite_create(id, 0x332299DE, 0, menu_panel_bar_x[i * 4], menu_panel_bar_y[i * 4], menu_panel_bar_width[i * 4], menu_panel_bar_height[i * 4]) != 0; ok = ok & t; }
        { s32 t = gui_sprite_set_sprite_by_id(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = gui_container_add(panel_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = gui_slot_assign(parent_id, panel_id) != 0;
        return ok & t;
    }
}
#endif
/* localdecomp:end func_003B9650 */
