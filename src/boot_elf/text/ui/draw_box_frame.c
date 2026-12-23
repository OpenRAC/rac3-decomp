#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/draw_box_frame.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3ABF50.c's earlier functions (tools/port_from_us.py) */
extern void kprintf();
extern void *widget3d_fix_up();
extern char widget3d_parse_begin_message[];
extern char widget3d_parse_count_format[];
extern char widget3d_parse_end_message[];
extern s32 widget3d_archive_model_count;
typedef struct { s32 k, v; } WidgetArchiveEntry;
void assert_fail(void *, s32, void *);
extern u8 D_001D82D8[];
extern u8 D_001D82F8[];
typedef struct { s32 f0; s32 f4; u32 f8; s32 fC; s32 f10; s32 f14; } S_003A6888;
void assert_fail(void *, s32, void *);
extern u8 D_001D82D8[];
extern u8 D_001D8320[];
typedef struct { u8 *base; u32 size; s32 elem; u32 used; s32 count; void **free; } WidgetBlockPool;
extern u8 *widget3d_construct_front(u8 *);
typedef struct {
    s32 *p0; s32 *p4; s32 *p8; s32 *pC;
    u8 sub10[0x3C]; u8 sub4C[0x3C]; u8 b88; u8 pad89[0x188 - 0x89];
    s32 f188, f18C, f190; u8 pad194[4]; s32 f198; u8 pad19C[8];
    s32 f1A4, f1A8, f1AC; u8 pad1B0[4]; s32 f1B4; u8 f1B8[0x78];
} GuiMessageBox;
extern s32 hud_gui;
extern u8 D_001D8370[], D_001D8380[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void widget3d_init();
extern void widget3d_set_model(u8 *, u8 *, s32);
extern void widget3d_set_anim_time(void *, f32);
extern void widget_set_visible(void *, s32);
extern s32 widget_get_color(void *);
typedef struct {
    s16 h0, h2, h4, h6, h8, hA, hC, hE, h10;
    u16 h12;
    s16 h14, h16, h18, h1A;
} W_3A6C30;
extern char message_two_icon_spaced_format[], message_two_icon_spaced_gap_format[], message_two_icon_format[], message_two_icon_gap_format[], message_one_icon_format[], message_one_icon_gap_format[], message_plain_format[];
extern s32 libc_sprintf();
extern void font1_text_box_draw();
extern void text_box_draw_shadowed_2();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void draw_box_frame(s32, s32, s32, f32, f32, f32, f32);

typedef struct { u8 p0[0xB0]; f32 fB0; } S_225980_3A7090;
extern S_225980_3A7090 render_view_state;
extern s32 hud_gui;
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
        saved_fov = render_view_state.fB0;
        render_view_state.fB0 = 0.6200000047683716f;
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
        render_view_state.fB0 = saved_fov;
        view_projection_setup();
        widget3d_set_aspect_correction(saved_correction);
    }
}
/* localdecomp:end func_003AC9F0 */
