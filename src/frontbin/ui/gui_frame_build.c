#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_frame_build.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_get(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B9298 */
__asm__(".extern D_001D8BA0, 4");
__asm__(".extern D_001D8BA4, 4");
__asm__(".extern D_001D8BA8, 4");
__asm__(".extern D_001D8BAC, 4");
__asm__(".extern D_001D8BB0, 4");
__asm__(".extern D_001D8BB4, 4");
__asm__(".extern D_001D8B60, 8");
extern f32 gui_frame_x, gui_frame_y, gui_frame_width, gui_frame_height, gui_frame_border_width, gui_frame_border_height;
extern f32 gui_frame_deco_x[2];
extern f32 gui_frame_deco_y[];
extern f32 gui_frame_deco_width[];
extern f32 gui_frame_deco_height[];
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
/* Builds a GUI frame on a layer: four images, a panel, a title, a border, up to two footer texts
   and four small decoration panels, all under root_id. A title string overrides default_angle
   and the title scale. Returns 1 if every step succeeded. */
s32 gui_frame_build(s32 layer, s32 root_id, s32 image33_id, s32 image34_id, s32 image35_id, s32 image36_id, s32 panel_id, s32 title_id, f32 default_angle, s32 border_id, s32 title,
                  s32 left_id, s32 left_text_id, s32 right_id, s32 right_text_id) {
    f32 title_scale;
    f32 angle;
    s32 ok, i;
    long base; s32 id;
    angle = default_angle;
    font_select(0);
    title_scale = 1.0f;
    gui_title_fit(title, &title_scale, &angle);
    ok = gui_container_create(root_id) != 0;
    { s32 t = gui_model_create(image35_id, 0x35, 0x331465B7, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = gui_model_create(image36_id, 0x36, 0x802299DE, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = gui_model_create(image33_id, 0x33, 0x332299DE, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = gui_model_create(image34_id, 0x34, 0x332299DE, gui_frame_x, gui_frame_y, 1.0f, 1.0f, angle) != 0; ok = ok & t; }
    { s32 t = gui_sprite_create(panel_id, 0x331465B7, 0, gui_frame_x, gui_frame_y, gui_frame_width, gui_frame_height) != 0; ok = ok & t; }
    { s32 t = gui_outline_create(border_id, 0x332299DE, gui_frame_x, gui_frame_y, gui_frame_width, gui_frame_height, gui_frame_border_width, gui_frame_border_height) != 0; ok = ok & t; }
    { s32 t = gui_container_add_six(root_id, image33_id, image34_id, image35_id, image36_id, panel_id, border_id) != 0; ok = ok & t; }
    { s32 t = gui_text_create(title_id, title, 0x8066CCFF, 0.5f, 0.0745f, title_scale, title_scale) != 0; ok = ok & t; }
    { s32 t = gui_container_add(root_id, title_id) != 0; ok = ok & t; }
    { s32 t = gui_element_set_flags_by_id(title_id, 0x40, 1) != 0; ok = ok & t; }
    if (left_id != 0) {
        { s32 t = gui_text_create(left_id, left_text_id ? text_get(left_text_id) : 0, 0x8066CCFF, 0.1675f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = gui_element_set_flags_by_id(left_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = gui_container_add(root_id, left_id) != 0; ok = ok & t; }
    }
    if (right_id != 0) {
        { s32 t = gui_text_create(right_id, right_text_id ? text_get(right_text_id) : 0, 0x8066CCFF, 0.8325f, 0.932f, 0.9f, 0.9f) != 0; ok = ok & t; }
        { s32 t = gui_element_set_flags_by_id(right_id, 0x40, 1) != 0; ok = ok & t; }
        { s32 t = gui_container_add(root_id, right_id) != 0; ok = ok & t; }
    }
    base = 0x590000;
    for (i = 0; i < 4; i++) {
        id = i + (s32)base;
        { s32 t = gui_sprite_create(id, 0x332299DE, 0, gui_frame_deco_x[i * 4], gui_frame_deco_y[i * 4], gui_frame_deco_width[i * 4], gui_frame_deco_height[i * 4]) != 0; ok = ok & t; }
        { s32 t = gui_sprite_set_sprite_by_id(id, 0xED5A) != 0; ok = ok & t; }
        { s32 t = gui_container_add(root_id, id) != 0; ok = ok & t; }
    }
    {
        s32 t = gui_slot_assign(layer, root_id) != 0;
        return ok & t;
    }
}
/* localdecomp:end func_003B9298 */
