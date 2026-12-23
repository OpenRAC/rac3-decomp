#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/network/draw_framed_message.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AC1D8 */
typedef struct {
    s16 h0, h2, h4, h6, h8, hA, hC, hE, h10;
    u16 flags;
    s16 h14, h16, h18, h1A;
} TextPrintArea;
extern char framed_message_format_split_icons_1_break[], framed_message_format_split_icons_2_breaks[], framed_message_format_joined_icons_1_break[], framed_message_format_joined_icons_2_breaks[], framed_message_format_icon_1_break[], framed_message_format_icon_2_breaks[], framed_message_format_text_only[];
extern s32 libc_sprintf();
extern void font1_text_box_draw();
extern void text_box_draw_shadowed_2();
extern void text_box_draw();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void draw_box_frame(s32, s32, s32, f32, f32, f32, f32);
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
                if (single_spacer != 0) libc_sprintf(message, framed_message_format_split_icons_1_break, text, 1, icon1, 1, icon2);
                else libc_sprintf(message, framed_message_format_split_icons_2_breaks, text, 1, 1, icon1, 1, icon2);
            } else {
                if (single_spacer != 0) libc_sprintf(message, framed_message_format_joined_icons_1_break, text, 1, icon1, icon2);
                else libc_sprintf(message, framed_message_format_joined_icons_2_breaks, text, 1, 1, icon1, icon2);
            }
        } else {
            if (single_spacer != 0) libc_sprintf(message, framed_message_format_icon_1_break, text, 1, icon1);
            else libc_sprintf(message, framed_message_format_icon_2_breaks, text, 1, 1, icon1);
        }
    } else {
        libc_sprintf(message, framed_message_format_text_only, text);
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
/* localdecomp:end func_003AC1D8 */
