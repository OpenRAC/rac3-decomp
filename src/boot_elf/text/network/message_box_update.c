#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/message_box_update.h"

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

LINKER_REMNANT("asm/boot_elf/remnants", func_003ACCE0);

/* localdecomp:start func_003ACCF8 */
/* Does nothing. */
s32 message_box_post_update() {
}
/* localdecomp:end func_003ACCF8 */

typedef struct { s32 *p0; s32 *visibility; u8 *fill_color; s32 *text_color; u8 sub10[0x178]; s32 half_width, half_height, line_count; u8 p194[4]; s32 show_frames, f19C, f1A0, style; f32 f1A8; u8 p1AC[4]; f32 f1B0; s32 text_width; } GuiMessageBoxFade;
extern f32 D_001D8434_003ACD00;
extern f32 D_001D8438_003ACD00;
extern void widget3d_set_anim_time(void *, f32);
/* localdecomp:start func_003ACD00 */
__asm__(".extern D_001D8434_003ACD00, 4");
__asm__(".extern D_001D8438_003ACD00, 4");
extern void widget3d_set_anim_time(void *, f32);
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
    s32 style;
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
        style = box->style;
        switch (style) {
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
            f = D_001D8434_003ACD00;
            if (zero < f) {
                widget3d_set_anim_time(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            widget3d_set_anim_time(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003ACD00;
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
            f = D_001D8434_003ACD00;
            if (zero < f) {
                widget3d_set_anim_time(top_piece, f);
            }
            g = ((f32)box->half_height - k14) / 152.0f;
            widget3d_set_anim_time(bracket, g * 0.85f + 0.03f);
            f = D_001D8438_003ACD00;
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
/* localdecomp:end func_003ACD00 */

/* localdecomp:start func_003ACF70 */
/* Does nothing (the update for message boxes of kind 2). */
s32 message_box_update_kind2() {
}
/* localdecomp:end func_003ACF70 */

/* localdecomp:start func_003ACF78 */
extern s32 message_box_update(void *);

/* Updates a visible message box according to its kind (+0x1A8). */
void message_box_tick(void *box) {
    s32 kind;

    if (*(*(f32 **)((u8 *)(box) + 4)) != 0.0f) {
        kind = (*(s32 *)((u8 *)(box) + 0x1A8));
        switch (kind) {                          /* irregular */
        case 0:
            message_box_update(box);
            break;
        case 2:
            message_box_update_kind2(box);
            break;
        }
        message_box_post_update(box);
    }
}
/* localdecomp:end func_003ACF78 */
