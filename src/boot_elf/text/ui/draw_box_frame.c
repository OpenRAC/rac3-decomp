#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/draw_box_frame.h"
#include "structs/globals_render.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3ABF50.c's earlier functions (tools/port_from_us.py) */
void assert_fail(void *, s32, void *);
void assert_fail(void *, s32, void *);
extern s32 hud_gui;
extern u8 D_001D8370[], D_001D8380[];
extern char message_two_icon_spaced_format[], message_two_icon_spaced_gap_format[], message_two_icon_format[], message_two_icon_gap_format[], message_one_icon_format[], message_one_icon_gap_format[], message_plain_format[];
extern void draw_box_frame(s32, s32, s32, f32, f32, f32, f32);

extern struct RenderViewState render_view_state;
extern s32 current_view_index;
extern s32 widget3d_get_aspect_correction();
extern void widget3d_set_aspect_correction(s32);
extern s32 gui_get_aspect_mode();
extern void view_projection_setup();
extern void widget3d_draw_scaled(s32, f32, f32, s32, f32, f32, f32);
/* localdecomp:start func_003AC9F0 */
/* Draws the border of a box from the GUI's widget models: four corner pieces and four edges
   stretched to fit the rectangle (top, bottom, left, right), tinted `alpha`/`rgb`. The view's
   field of view is changed while drawing and then restored. */
void draw_box_frame(s32 gui, s32 alpha, s32 rgb, f32 top, f32 bottom, f32 left, f32 right)
{
    extern s32 widget3d_get_aspect_correction();
    extern void widget3d_set_aspect_correction(s32);
    extern s32 gui_get_aspect_mode();
    extern void view_projection_setup();
    extern void widget3d_draw_scaled(s32, f32, f32, s32, f32, f32, f32);
    s32 saved_correction = widget3d_get_aspect_correction();
    f32 saved_fov, stretch, scale, edge_left_x, edge_right_x, one, neg;
    s32 *models;
    widget3d_set_aspect_correction(0);
    if (hud_gui) {
        saved_fov = render_view_state.fov;
        render_view_state.fov = 0.6200000047683716f;
        one = 1.0f;
        view_projection_setup();
        scale = one;
        stretch = (bottom - top - 26.0f) / 112.0f;
        stretch = stretch * 0.3110000193119049f + 0.03750000149011612f;
        if (gui_get_aspect_mode() == 1) scale = 0.8999999761581421f;
        models = (s32 *)((u8 *)gui + 0x5100);
        neg = -1.0f;
        alpha <<= 24;
        alpha |= rgb;
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (current_view_index << 2)), left, top, alpha, neg, scale, stretch);
        edge_left_x = left + 16.0f;
        models = (s32 *)((u8 *)models + (current_view_index << 2));
        widget3d_draw_scaled(*models, right, top, alpha, one, scale, stretch);
        edge_right_x = right - 16.0f;
        stretch = (right - left - 150.0f) / 306.0f;
        stretch = stretch * 0.43300002813339233f + 0.10199999809265137f;
        models = (s32 *)((u8 *)gui + 0x5110);
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (current_view_index << 2)), edge_left_x, top, alpha, neg, one, stretch);
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (current_view_index << 2)), edge_right_x, top, alpha, one, one, stretch);
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (current_view_index << 2)), edge_left_x, bottom, alpha, neg, neg, stretch);
        models = (s32 *)((u8 *)models + (current_view_index << 2));
        widget3d_draw_scaled(*models, edge_right_x, bottom, alpha, one, neg, stretch);
        render_view_state.fov = saved_fov;
        view_projection_setup();
        widget3d_set_aspect_correction(saved_correction);
    }
}
/* localdecomp:end func_003AC9F0 */
