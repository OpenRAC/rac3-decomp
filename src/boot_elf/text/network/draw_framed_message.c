#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/draw_framed_message.h"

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
extern void widget3d_fix_up();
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
    u16 flags;
    s16 h14, h16, h18, h1A;
} TextPrintArea;
extern char message_two_icon_spaced_format[], message_two_icon_spaced_gap_format[], message_two_icon_format[], message_two_icon_gap_format[], message_one_icon_format[], message_one_icon_gap_format[], message_plain_format[];
extern s32 libc_sprintf();
extern void font1_text_box_draw();
extern void text_box_draw_shadowed_2();
extern void text_box_draw();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void draw_box_frame(s32, s32, s32, f32, f32, f32, f32);
/* localdecomp:start func_003AC590 */
extern void text_box_draw();
/* Draws a centered-on-request message in a framed, shaded box. The string is built from `text`
   and up to two special characters `icon1` and `icon2` (probably button icons), measured with
   trial text passes, then drawn with a drop shadow; `mode` picks one of three text routines. */
void draw_framed_message(s32 gui, TextPrintArea *layout, s32 a2, s32 text, s32 mode, s32 center_vertically, s32 a6, s32 single_spacer, s32 icon1, s32 icon2, u8 two_icon_spacers) {
    char message[0x200];
    s32 saved_flags = (s16)layout->flags;
    s32 dx, dy, left, right, top, bottom, cx, cy;
    layout->flags |= 3;
    if (icon1 != 0) {
        if (icon2 != 0) {
            if (two_icon_spacers != 0) {
                if (single_spacer != 0) libc_sprintf(message, message_two_icon_spaced_format, text, 1, icon1, 1, icon2);
                else libc_sprintf(message, message_two_icon_spaced_gap_format, text, 1, 1, icon1, 1, icon2);
            } else {
                if (single_spacer != 0) libc_sprintf(message, message_two_icon_format, text, 1, icon1, icon2);
                else libc_sprintf(message, message_two_icon_gap_format, text, 1, 1, icon1, icon2);
            }
        } else {
            if (single_spacer != 0) libc_sprintf(message, message_one_icon_format, text, 1, icon1);
            else libc_sprintf(message, message_one_icon_gap_format, text, 1, 1, icon1);
        }
    } else {
        libc_sprintf(message, message_plain_format, text);
    }
    layout->flags |= 4;
    switch (mode) {
    case 0: font1_text_box_draw(layout, a2, message, a6); break;
    case 1: ((void (*)(void *, s32, void *, s32, unsigned long, f32, f32))text_box_draw)(layout, a2, message, a6, 0x80000000UL, 1.0f, 1.0f); break;
    case 2: text_box_draw_shadowed_2(layout, a2, message, a6); break;
    }
    if (center_vertically != 0) {
        s32 c = (*(s32 *)0x1D4BC4 - layout->hE) >> 1;
        layout->h0 = c;
        layout->h2 = layout->h0 + layout->hE;
        layout->hA = c + (layout->hE >> 1);
    }
    switch (mode) {
    case 0: font1_text_box_draw(layout, a2, message, a6); break;
    case 1: ((void (*)(void *, s32, void *, s32, unsigned long, f32, f32))text_box_draw)(layout, a2, message, a6, 0x80000000UL, 1.0f, 1.0f); break;
    case 2: text_box_draw_shadowed_2(layout, a2, message, a6); break;
    }
    dx = (layout->hC >> 1) + 10;
    dy = (layout->hE >> 1) + 5;
    layout->flags &= ~4;
    cx = layout->h8;
    cy = layout->hA;
    top = cy - dy;
    left = cx - dx;
    right = cx + dx;
    bottom = cy + dy;
    draw_rounded_box(top, bottom, left, right, 0x60, 0x600E5092);
    draw_box_frame(gui, 0x60, 0x332299DE, top, bottom, left, right);
    layout->h18 = 2;
    layout->flags |= 0x20;
    layout->h1A = 2;
    switch (mode) {
    case 0: font1_text_box_draw(layout, a2, message, a6); break;
    case 1: ((void (*)(void *, s32, void *, s32, unsigned long, f32, f32))text_box_draw)(layout, a2, message, a6, 0x80000000UL, 1.0f, 1.0f); break;
    case 2: text_box_draw_shadowed_2(layout, a2, message, a6); break;
    }
    layout->flags = saved_flags;
}
/* localdecomp:end func_003AC590 */
