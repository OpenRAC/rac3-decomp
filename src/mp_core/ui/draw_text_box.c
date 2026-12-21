#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_draw_centered_text(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 p);
extern void mp_init_prompt_box(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_text_box */
extern s32 mp_font_index;
extern void mp_select_font(s32);
extern void mp_init_text_box(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void mp_layout_text_box(void *, f32, f32, s32, char *, s32, unsigned long);

/* mp_draw_text_box: Draw up to length bytes of text in colour inside the rectangle at x and y
   using font 1. Restore the previous font and return the layout height. */
s32 mp_draw_text_box(s32 x, s32 y, s32 width, s32 height, s32 colour, char *text, s32 length) {
    s16 box[12];
    s32 savedFont = mp_font_index;
    mp_select_font(1);
    mp_init_text_box(box, y, y + height, x, x + width, x, y, 16, 0);
    mp_layout_text_box(box, 1.0f, 1.0f, colour, text, length, 0x80000000UL);
    mp_select_font(savedFont);
    return box[7];
}
/* localdecomp:end mp_draw_text_box */

LINKER_REMNANT("asm/mp_core/remnants", func_00282FC0);

/* localdecomp:start mp_draw_centered_label */
extern void mp_font_print(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* mp_draw_centered_label: Centre a uniformly scaled label at x with its top at y. Use the
   supplied colour, text and byte limit for the menu row. */
void mp_draw_centered_label(s32 x, s32 y, s32 colour, s32 text, s32 length, f32 scale) {
    mp_font_print((f32)x, (f32)y, scale, scale, colour, text, length, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end mp_draw_centered_label */

LINKER_REMNANT("asm/mp_core/remnants", func_00283028);

/* localdecomp:start mp_draw_centered_text */
extern void mp_font_print(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* mp_draw_centered_text: Draw text centred at x with its top at y, using colour and uniform
   scale. A negative length reads through to NUL. */
void mp_draw_centered_text(s32 x, s32 y, s32 colour, s32 text, s32 length, f32 scale) {
    mp_font_print((f32)x, (f32)y, scale, scale, colour, text, length, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end mp_draw_centered_text */

/* localdecomp:start mp_draw_right_label */
extern s32 mp_font_index;
extern void mp_select_font(s32);
extern void mp_font_print(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* mp_draw_right_label: Right align the specified text at x and y in font 1 using colour and the
   given byte limit. Restore the old font. */
void mp_draw_right_label(s32 x, s32 y, s32 colour, s32 text, s32 length) {
    s32 savedFont;
    savedFont = mp_font_index;
    mp_select_font(1);
    mp_font_print((f32)x, (f32)y, 1.0f, 1.0f, colour, text, length, 2, 0, 0x80000000, 0.0f, 0.0f);
    mp_select_font(savedFont);
}
/* localdecomp:end mp_draw_right_label */

/* localdecomp:start mp_draw_left_text */
extern void mp_font_print(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* mp_draw_left_text: Draw up to length bytes of text in colour from x and y at the same scale
   on both axes. */
void mp_draw_left_text(s32 colour, s32 text, s32 length, f32 x, f32 y, f32 scale) {
    mp_font_print(x, y, scale, scale, colour, text, length, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end mp_draw_left_text */

LINKER_REMNANT("asm/mp_core/remnants", func_00283180);
extern void mp_init_text_box(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

/* localdecomp:start mp_init_prompt_box */
/* mp_init_prompt_box: Pass the prompt's bounds, anchor, line height and flags to the text box
   initializer. */
void mp_init_prompt_box(s16 *box, s32 top, s32 bottom, s32 left, s32 right, s32 x, s32 y, s32 lineHeight, s32 flags)
{
    mp_init_text_box(box, top, bottom, left, right, x, y, lineHeight, flags);
}
/* localdecomp:end mp_init_prompt_box */
LINKER_REMNANT("asm/mp_core/remnants", func_002831C0);

/* localdecomp:start func_00283220 */
/* mp_read_multibyte_character: Read a legacy UTF-8 sequence in text at the supplied cursor and
   advance it. Return the signed 16-bit result, substituting '?' for invalid lead lengths 1 and
   7. */
s32 func_00283220(u8 *text, s32 *cursor)
{
    s32 leadOnes;
    s16 prefix;
    u32 lead;
    s32 value = 0;

    leadOnes = 0;
    lead = text[*cursor];
    if (lead & 0x80) {
        prefix = lead;
        do {
            leadOnes++;
        } while ((prefix << leadOnes) & 0x80);
    }
    /* This reader also handles the old five- and six-byte forms. */
    switch (leadOnes) {
    case 0:
        value = text[*cursor] & 0x7F;
        *cursor += 1;
        break;
    case 2:
        value = ((text[*cursor] & 0x1F) << 6) | (text[*cursor + 1] & 0x3F);
        *cursor += 2;
        break;
    case 3:
        value = ((text[*cursor] & 0x0F) << 12) | ((text[*cursor + 1] << 6) & 0x3F) | (text[*cursor + 2] & 0x3F);
        *cursor += 3;
        break;
    case 4:
        value = (((text[*cursor] & 0x0F) << 18) | ((text[*cursor + 1] << 12) & 0x3F) | ((text[*cursor + 2] << 6) & 0x3F) | (text[*cursor + 3] & 0x3F)) & 0x1FFFFF;
        *cursor += 4;
        break;
    case 5:
        value = (((text[*cursor] & 0x0F) << 24) | ((text[*cursor + 1] << 18) & 0x3F) | ((text[*cursor + 2] << 12) & 0x3F) | ((text[*cursor + 3] << 6) & 0x3F) | (text[*cursor + 4] & 0x3F)) & 0x3FFFFFF;
        *cursor += 5;
        break;
    case 6:
        value = ((text[*cursor] << 30) | ((text[*cursor + 1] << 24) & 0x3F) | ((text[*cursor + 2] << 18) & 0x3F) | ((text[*cursor + 3] << 12) & 0x3F) | ((text[*cursor + 4] << 6) & 0x3F) | (text[*cursor + 5] & 0x3F)) & 0x7FFFFFFF;
        *cursor += 6;
        break;
    case 1:
    case 7:
        value = '?';
        *cursor += 1;
        break;
    }
    return (s16)value;
}
/* localdecomp:end func_00283220 */
LINKER_REMNANT("asm/mp_core/remnants", func_002833B0);
