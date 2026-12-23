#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/draw_box_frame.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 widget_get_color(void *);
extern void draw_box_frame(s32, s32, s32, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

typedef struct { u8 p0[0xB0]; f32 fB0; } S_225980_3A7090;
extern S_225980_3A7090 front_render_view;
extern s32 gui_memory_map;
extern s32 front_view_index;
extern s32 widget3d_get_aspect_correction();
extern void widget3d_set_aspect_correction(s32);
extern s32 gui_get_aspect_mode();
extern void view_projection_setup();
extern void widget3d_draw_scaled(s32, f32, f32, s32, f32, f32, f32);
/* localdecomp:start func_003AC638 */
/* `draw_box_frame`: from the boot_elf twin func_003AC9F0, callees renamed through the pairs table; its in-body externs dropped (3ABD38.c declares them all at file scope). */
/* Draws the border of a box from the GUI's widget models: four corner pieces and four edges
   stretched to fit the rectangle (top, bottom, left, right), tinted `alpha`/`rgb`. The view's
   field of view is changed while drawing and then restored. */
void draw_box_frame(s32 gui, s32 alpha, s32 rgb, f32 top, f32 bottom, f32 left, f32 right)
{
    s32 saved_correction = widget3d_get_aspect_correction();
    f32 saved_fov, stretch, scale, edge_left_x, edge_right_x, one, neg;
    s32 *models;
    widget3d_set_aspect_correction(0);
    if (gui_memory_map) {
        saved_fov = front_render_view.fB0;
        front_render_view.fB0 = 0.6200000047683716f;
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
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (front_view_index << 2)), left, top, alpha, neg, scale, stretch);
        edge_left_x = left + 16.0f;
        models = (s32 *)((u8 *)models + (front_view_index << 2));
        widget3d_draw_scaled(*models, right, top, alpha, one, scale, stretch);
        edge_right_x = right - 16.0f;
        stretch = (right - left - 150.0f) / 306.0f;
        stretch = stretch * 0.43300002813339233f + 0.10199999809265137f;
        models = (s32 *)((u8 *)gui + 0x5110);
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (front_view_index << 2)), edge_left_x, top, alpha, neg, one, stretch);
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (front_view_index << 2)), edge_right_x, top, alpha, one, one, stretch);
        widget3d_draw_scaled(*(s32 *)((u8 *)models + (front_view_index << 2)), edge_left_x, bottom, alpha, neg, neg, stretch);
        models = (s32 *)((u8 *)models + (front_view_index << 2));
        widget3d_draw_scaled(*models, edge_right_x, bottom, alpha, one, neg, stretch);
        front_render_view.fB0 = saved_fov;
        view_projection_setup();
        widget3d_set_aspect_correction(saved_correction);
    }
}
/* localdecomp:end func_003AC638 */

LINKER_REMNANT("asm/remnants", func_003AC928);

/* localdecomp:start func_003AC940 */
/* Does nothing. */
s32 message_box_post_update() {
}
/* localdecomp:end func_003AC940 */

typedef struct { s32 *p0; s32 *visibility; u8 *fill_color; s32 *text_color; u8 sub10[0x178]; s32 half_width, half_height, line_count; u8 p194[4]; s32 show_frames, f19C, f1A0, style; f32 f1A8; u8 p1AC[4]; f32 f1B0; s32 text_width; } GuiMessageBoxFade;
extern f32 D_001D8434_003AC948;
extern f32 D_001D8438_003AC948;
extern void widget3d_set_anim_time(void *, f32);
/* localdecomp:start func_003AC948 */
__asm__(".extern D_001D8434_003AC948, 4");
__asm__(".extern D_001D8438_003AC948, 4");
/* Per-frame update of a message box: fades its alpha in while frames remain and out otherwise,
   applies it to all its colors, and for styles 0 and 1 recomputes the box size and stretches the
   frame pieces to match. */
s32 message_box_update(void *box_ptr) {
    GuiMessageBoxFade *box = box_ptr;
    s32 frames_left = box->show_frames;
    s32 alpha = box->fill_color[3];
    u8 *bracket;
    u8 *top_piece;
    s32 alpha_bits;
    if (frames_left > 0) {
        alpha = alpha + 9;
        alpha = (alpha >= 0x81) ? 0x80 : alpha;
        box->show_frames = frames_left - 1;
    } else {
        alpha = alpha - 9;
        alpha = (alpha <= -1) ? 0 : alpha;
    }
    if (alpha == 0) {
        *box->visibility = 0;
    } else {
        f32 k14 = 14.0f;
        f32 k23 = 23.5f;
        f32 g = 0.0f;
        f32 zero;
        alpha_bits = alpha << 24;
        bracket = (u8 *)box + 0x10;
        top_piece = (u8 *)box + 0x4C;
        { s32 *r = (s32 *)box->fill_color; *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = box->text_color; *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = (s32 *)widget_get_color(bracket); *r = (*r & 0xFFFFFF) | alpha_bits; }
        { s32 *r = (s32 *)widget_get_color(top_piece); *r = (*r & 0xFFFFFF) | alpha_bits; }
        switch (box->style) {
        case 0: {
            s32 x;
            f32 f;
            zero = g;
            x = (box->text_width >> 1) + 8;
            box->f19C = 8;
            box->f1A0 = 6;
            box->half_height = ((box->line_count * 0x10) >> 1) + 6;
            box->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; widget3d_set_anim_time(top_piece, k + 0.005f); }
            f = D_001D8434_003AC948;
            if (zero < f) {
                widget3d_set_anim_time(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            widget3d_set_anim_time(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003AC948;
            if (zero <= f) {
                widget3d_set_anim_time(bracket, f);
            }
            box->f1B0 = g * 306.0f + k23;
            break;
        }
        case 1: {
            s32 x;
            f32 f;
            zero = g;
            x = (box->text_width >> 1) + 8;
            box->f19C = 8;
            box->f1A0 = 6;
            box->half_height = ((box->line_count * 0x10) >> 1) + 6;
            box->half_width = x;
            { f32 k; f32 t = ((f32)x - 40.0f) / 202.0f; k = 0.5675f; k *= t; widget3d_set_anim_time(top_piece, k + 0.005f); }
            f = D_001D8434_003AC948;
            if (zero < f) {
                widget3d_set_anim_time(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            widget3d_set_anim_time(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003AC948;
            if (zero <= f) {
                widget3d_set_anim_time(bracket, f);
            }
            box->f1B0 = g * 306.0f + k23;
            break;
        }
        case 2:
            break;
        }
    }
}
/* localdecomp:end func_003AC948 */
