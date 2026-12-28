#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/message_box_draw_text_box.h"
#include "structs/vector.h"
#include "structs/boot_elf_records.h"
#include "structs/network_types.h"
#include "structs/ui_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003ACFF0 */
extern Vec2f message_box_bracket_offset[];
extern Vec2f message_box_top_offset[];
extern f32 message_box_frame_scale;
extern GuiTextOffset message_box_text_offset_style1[];
extern GuiTextOffset message_box_text_offset_style0[];
extern s32 font_current_index;
extern void draw_gradient_rect(s32, s32, s32, s32, s32, u32 *);
extern void widget_set_position(void *, f32, f32, f32, f32);
extern void widget_set_size(void *, f32, f32, f32, f32);
extern void widget3d_widget_draw(void *);
extern void font_select(s32);
extern void font_draw_string(unsigned long, s32, s32, f32, f32, f32, f32, s32, s32, unsigned long, f32, f32);

/* Draws a message box: the shaded rectangle, the mirrored copies of the two frame pieces around
   its edges, and then its lines of text. */
void message_box_draw_text_box(void *box_ptr) {
    GuiMessageBoxDraw *box = box_ptr;
    u32 colors[4];
    Vec2f bracket_offset, top_offset;
    GuiTextOffset t1, t2;
    f32 scale;
    u32 c, alpha;
    s32 text_x, text_y, i, line_height;

    alpha = *box->color >> 24;
    if ((s32)alpha > 0x60) alpha = 0x60;
    c = *box->color & 0xFFFFFF;
    c |= alpha << 24;
    colors[0] = c;
    colors[1] = c;
    colors[2] = c;
    colors[3] = c;
    draw_gradient_rect(box->pos[0] - box->w, box->pos[1] - box->h, box->pos[0] + box->w + 2.0f, box->pos[1] + box->h, 0xFFFFF0, colors);
    bracket_offset = message_box_bracket_offset[0];
    top_offset = message_box_top_offset[0];
    scale = 1.0f;
    if (box->style == 0) scale = message_box_frame_scale;
    line_height = BY_VERSION(0x10, 0x10, 0x15);
    i = 0;
    widget_set_position(box->bracket, box->pos[0] - box->w - bracket_offset.x, box->pos[1] - box->h - bracket_offset.y, 0.0f, 0.0f);
    widget_set_size(box->bracket, -scale, scale, 0.0f, 0.0f);
    widget3d_widget_draw(box->bracket);
    widget_set_position(box->bracket, box->pos[0] + box->w + bracket_offset.x + 1.0f, box->pos[1] - box->h - bracket_offset.y, 0.0f, 0.0f);
    widget_set_size(box->bracket, scale, scale, 0.0f, 0.0f);
    widget3d_widget_draw(box->bracket);
    widget_set_position(box->top_piece, box->pos[0] + box->w + top_offset.x, box->pos[1] - box->h - top_offset.y, 0.0f, 0.0f);
    widget_set_size(box->top_piece, scale, scale, 0.0f, 0.0f);
    widget3d_widget_draw(box->top_piece);
    widget_set_position(box->top_piece, box->pos[0] - box->w - top_offset.x + 1.0f, box->pos[1] - box->h - top_offset.y, 0.0f, 0.0f);
    widget_set_size(box->top_piece, -scale, scale, 0.0f, 0.0f);
    widget3d_widget_draw(box->top_piece);
    widget_set_position(box->top_piece, box->pos[0] + box->w + top_offset.x, box->pos[1] - box->h - top_offset.y + box->unk_1B0, 0.0f, 0.0f);
    widget_set_size(box->top_piece, scale, -scale, 0.0f, 0.0f);
    widget3d_widget_draw(box->top_piece);
    widget_set_position(box->top_piece, box->pos[0] - box->w - top_offset.x + 1.0f, box->pos[1] - box->h - top_offset.y + box->unk_1B0, 0.0f, 0.0f);
    widget_set_size(box->top_piece, -scale, -scale, 0.0f, 0.0f);
    widget3d_widget_draw(box->top_piece);
    text_x = box->pos[0] - box->w + box->xoff;
    text_y = box->pos[1] - box->h;
    t1 = message_box_text_offset_style1[0];
    t2 = message_box_text_offset_style0[0];
    switch (box->style) {
    case 0:
        if (box->text[0] != 0) {
            for (; i < box->line_count; i++) {
                s32 old = font_current_index;
                font_select(1);
                font_draw_string(*box->font, box->text[i], -1, text_x + t2.c, text_y + t2.d + i * line_height, 1.0f, 1.0f, 0, 1, 0x80000000, 2.0f, 2.0f);
                font_select(old);
            }
        }
        break;
    case 1:
        if (box->text[0] != 0) {
            for (; i < box->line_count; i++) {
                font_select(1);
                font_draw_string(*box->font, box->text[i], -1, text_x + t1.c, text_y + t1.d + i * line_height + 2, 1.0f, 1.0f, 0, 1, 0x80000000, 2.0f, 2.0f);
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_003ACFF0 */

/* localdecomp:start func_003AD628 */
/* Does nothing (the draw routine for message boxes of kind 2). */
void message_box_draw_kind2(void *a) {
}
/* localdecomp:end func_003AD628 */

/* localdecomp:start func_003AD630 */
void view_projection_setup();
void message_box_draw_text_box(void *);
void message_box_draw_kind2(void *);
extern struct RenderViewState render_view_state[];

/* Draws a visible message box according to its kind, with the view's field of view set to 0.62
   while drawing. */
void front_message_box_draw(struct FrontMessageBox *box) {
    f32 saved_fov;
    s32 kind;

    if (*(*(f32 **)&box->unk_04) != 0.0f) {
        saved_fov = render_view_state->fov;
        render_view_state->fov = 0.62f;
        view_projection_setup();
        kind = (box->kind);
        switch (kind) {                          /* irregular */
        case 0:
            message_box_draw_text_box(box);
            break;
        case 2:
            message_box_draw_kind2(box);
            break;
        }
        render_view_state->fov = saved_fov;
        view_projection_setup();
    }
}
/* localdecomp:end func_003AD630 */
