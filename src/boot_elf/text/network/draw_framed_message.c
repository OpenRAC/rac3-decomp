#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/draw_framed_message.h"
#include "structs/ui_types.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3ABF50.c's earlier functions (tools/port_from_us.py) */
void assert_fail(void *, s32, void *);
void assert_fail(void *, s32, void *);
extern u8 D_001D8370[], D_001D8380[];

extern char message_two_icon_spaced_format[], message_two_icon_spaced_gap_format[], message_two_icon_format[], message_two_icon_gap_format[], message_one_icon_format[], message_one_icon_gap_format[], message_plain_format[];
extern s32 libc_sprintf();
extern void font1_text_box_draw();
extern void text_box_draw_shadowed_2();
extern void text_box_draw();
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void draw_box_frame(s32, s32, s32, f32, f32, f32, f32);
/* localdecomp:start func_003AC590 */
/* Draws a centered-on-request message in a framed, shaded box. The string is built from `text`
   and up to two special characters `icon1` and `icon2` (probably button icons), measured with
   trial text passes, then drawn with a drop shadow; `mode` picks one of three text routines. */
void draw_framed_message(s32 gui, DrawFramedMessageTextPrintArea *layout, s32 a2, s32 text, s32 mode, s32 center_vertically, s32 a6, s32 single_spacer, s32 icon1, s32 icon2, u8 two_icon_spacers) {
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
#ifdef VERSION_KR
    layout->unk_0E += 8;
#endif
    if (center_vertically != 0) {
        s32 c = (*(s32 *)CORE_ADDRESS(0x1D4BC4) - layout->unk_0E) >> 1;
        layout->unk_00 = c;
        layout->unk_02 = layout->unk_00 + layout->unk_0E;
        layout->unk_0A = c + (layout->unk_0E >> 1);
    }
    switch (mode) {
    case 0: font1_text_box_draw(layout, a2, message, a6); break;
    case 1: ((void (*)(void *, s32, void *, s32, unsigned long, f32, f32))text_box_draw)(layout, a2, message, a6, 0x80000000UL, 1.0f, 1.0f); break;
    case 2: text_box_draw_shadowed_2(layout, a2, message, a6); break;
    }
    dx = (layout->unk_0C >> 1) + 10;
    dy = (layout->unk_0E >> 1) + 5;
    layout->flags &= ~4;
    cx = layout->unk_08;
    cy = layout->unk_0A;
    top = cy - dy;
    left = cx - dx;
    right = cx + dx;
    bottom = cy + dy;
#ifdef VERSION_KR
    right += 10;
    left -= 10;
#endif
    draw_rounded_box(top, bottom, left, right, 0x60, 0x600E5092);
    draw_box_frame(gui, 0x60, 0x332299DE, top, bottom, left, right);
    layout->unk_18 = 2;
    layout->flags |= 0x20;
    layout->unk_1A = 2;
    switch (mode) {
    case 0: font1_text_box_draw(layout, a2, message, a6); break;
    case 1: ((void (*)(void *, s32, void *, s32, unsigned long, f32, f32))text_box_draw)(layout, a2, message, a6, 0x80000000UL, 1.0f, 1.0f); break;
    case 2: text_box_draw_shadowed_2(layout, a2, message, a6); break;
    }
    layout->flags = saved_flags;
}
/* localdecomp:end func_003AC590 */
