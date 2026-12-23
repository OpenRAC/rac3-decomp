#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern s32 D_001D55C8;
extern u8 D_001D5B42;
extern s32 func_0038E928(u8 *str, s32 len, f32 scale);

/* localdecomp:start func_0038FDF8 */
/* from the NTSC decomp's func_0038FD40 */
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 fl; s16 h14, h16, h18, h1A; } O_0038FDF8;
typedef struct { s16 key; s8 val; u8 end; } K_0038FDF8;
typedef struct { u32 w0, w4; } G_0038FDF8;
/* Ps2EeAs uses $gp for these only if it knows their size before the first use. */
__asm__(".extern D_001D5B40, 1");
__asm__(".extern D_001D5B41, 1");
__asm__(".extern D_001D5B42, 1");
__asm__(".extern D_001D5B48, 8");
__asm__(".extern D_001D5B68, 4");
__asm__(".extern D_001D5B6C, 1");
extern s32 D_001D5B94;
extern u8 D_001D5B40, D_001D5B41, D_001D5B42, D_001D5B6C;
extern s32 D_001D5B48[2];
extern s32 D_001D5B68;
extern s32 D_001D9C80;
extern u16 D_001D9C88_0038FDF8[12] __attribute__((section(".sdata")));
extern u16 D_001D9CA0_0038FDF8[12] __attribute__((section(".sdata")));
extern u16 D_001D9CB8_0038FDF8[12] __attribute__((section(".sdata")));
extern s16 D_001D9CD0_0038FDF8[12] __attribute__((section(".sdata")));
extern G_0038FDF8 *D_001D55C4_0038FDF8;
extern s32 D_001D55C8;
extern s32 D_001D4BC0_0038FDF8, D_001D4BC4_0038FDF8;
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern void func_003A98B8(s32, s32, s32, s32);
extern s32 func_0038E928(u8 *str, s32 len, f32 scale);
extern void func_0038EBC8_0038FDF8(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
static __inline__ s32 kern_0038FDF8(K_0038FDF8 *k, s32 c) {
    if (k != 0) {
        for (; k->end == 0; k++) {
            if (k->key == c) return k->val;
        }
    }
    return 0;
}
/* Word-wraps a string into a text box and draws it line by line, storing the measured width and
   height in the box. Box flags: 1 center horizontally, 2 center vertically, 4 measure only, 8
   apply sub-pixel offset, 0x10 no scissor, 0x20 shadow. D_001D5B68 set to 1 saves the line
   layout and 2 reuses it. */
void func_0038FDF8(s32 box, long color, s32 str, s32 len, unsigned long shadow_color, s32 a5, f32 scale, f32 scale_y) {
    O_0038FDF8 *text_box_fields = (O_0038FDF8 *)box;
    u8 *text = (u8 *)str;
    s16 line_starts[0x50], line_ends[0x50], line_colors[0x50];
    s32 code, next_code;
    s32 no_balance, narrowed_lines, full_width, next;
    s32 line_count, pos, wrap_width;
    s32 last_break;
    u8 first_glyph, more_text, retry;
    s32 color_index, line;
    f32 last_line_width, glyph_width, advance, pen_x, kern, q;
    first_glyph = 1;
    q = scale * 0.25f;
    kern = 0.0f;
    code = 0;
    if (D_001D5B94 != 1 && !(text_box_fields->fl & 0x10)) func_003A98B8(text_box_fields->h4, text_box_fields->h6 - 1, text_box_fields->h0, text_box_fields->h2 + 3);
    D_001D5B41 = 1;
    if (((u8)text_box_fields->fl ^ 1) & 1) {
        wrap_width = text_box_fields->h6 - text_box_fields->h8;
    } else {
        s32 right = text_box_fields->h6 - text_box_fields->h8;
        s32 left = text_box_fields->h8 - text_box_fields->h4;
        if (right < left) left = right;
        wrap_width = left * 2;
    }
    line_count = 0;
    color_index = 0;
    no_balance = D_001D5B6C;
    narrowed_lines = 0;
    last_line_width = 0.0f;
    full_width = wrap_width;
    if (D_001D5B68 != 2) {
        do {
            line_count = 0;
            more_text = 1;
            first_glyph = 1;
            pos = 0;
            while (more_text != 0 && pos != len) {
                if (text[pos] == 0 || line_count >= 0x4F) {
                    more_text = 0;
                } else {
                    s32 more_line;
                    pen_x = 0.0f;
                    line = line_count;
                    line_starts[line] = pos;
                    next = line_count + 1;
                    line_colors[line] = color_index;
                    last_break = pos;
                    more_line = 1;
                    while (more_line != 0 && pen_x < (f32)wrap_width) {
                        if (text[pos] == 0x20 || text[pos] < 0x10) last_break = pos;
                        if (D_001D5B42 != 0 && (u8)(text[pos] - 8) < 8) color_index = text[pos] - 8;
                        if (text[pos] == 0) {
                            more_text = 0;
                            more_line = 0;
                            pos--;
                        } else if (text[pos] == 1) {
                            more_line = 0;
                            pos--;
                        } else {
                            G_0038FDF8 *g;
                            pos += func_0038E488(text, pos, &code);
                            g = (G_0038FDF8 *)((code << 3) + (s32)D_001D55C4_0038FDF8);
                            if (g->w4 & 0x1F800000) {
                                f32 lead = (f32)(s32)(((g->w0 >> 25) + 2) & 0xFC) * q;
                                advance = (kern + (f32)(((g->w4 >> 29) + 2) & 0xFC)) * q + (f32)((g->w4 >> 23) & 0x3F) * scale;
                                glyph_width = (f32)((g->w4 >> 23) & 0x3F) * scale;
                                if (first_glyph) first_glyph = 0;
                                else pen_x -= lead;
                                if (pos != len && (func_0038E488(text, pos + 1, &next_code), next_code != 0)) {
                                    u32 e0 = g->w0;
                                    pen_x += advance + kern;
                                    if (e0 & 0xFFF0) {
                                        K_0038FDF8 *k = (K_0038FDF8 *)((u8 *)D_001D55C8 + ((e0 >> 2) & 0x3FFC));
                                        kern = (f32)kern_0038FDF8(k, next_code);
                                        kern *= q;
                                    } else {
                                        kern = 0.0f;
                                    }
                                } else {
                                    pen_x += glyph_width;
                                }
                            }
                        }
                        pos++;
                    }
                    if (D_001D5B42 != 0 && (f32)wrap_width <= pen_x) {
                        if (code >= 8) { if (code <= 15) color_index = code - 8; }
                    }
                    line_ends[line] = last_break;
                    if ((s16)last_break == line_starts[line]) {
                        if (pen_x < (f32)wrap_width) line_ends[line] = pos;
                        else if ((s16)last_break + 1 < pos) line_ends[line] = pos - 2;
                        else if ((s16)last_break < pos) line_ends[line] = pos - 1;
                        else line_ends[line] = pos;
                    }
                    pos = line_ends[line];
                    if (text[pos] == 0x20 || text[pos] < 0x10) line_ends[line]--;
                    line_count = next;
                    last_line_width = pen_x;
                }
                pos++;
            }
            /* If the last of two or more lines is very short, wrap again slightly narrower to
               even out the lines; go back to full width if that adds a line. */
            retry = 0;
            if (no_balance == 0 && line_count >= 2) {
                if (narrowed_lines == 0) {
                    f32 quarter = (f32)(wrap_width >> 2);
                    if (last_line_width < quarter) {
                        narrowed_lines = line_count;
                        retry = 1;
                        wrap_width = wrap_width - (wrap_width - (s32)last_line_width) / (line_count + 1);
                    }
                } else if (narrowed_lines < line_count) {
                    retry = 1;
                    wrap_width = full_width;
                    no_balance = 1;
                }
            }
            if (retry == 0) break;
            if (D_001D5B68 == 2) break;
        } while (1);
    }
    if (D_001D5B68 != 0) {
        if (D_001D5B68 == 1) {
            s32 i;
            D_001D9C80 = line_count;
            for (i = 0; i < line_count && i < 12; i++) {
                D_001D9C88_0038FDF8[i] = line_starts[i];
                D_001D9CA0_0038FDF8[i] = line_ends[i];
                D_001D9CB8_0038FDF8[i] = line_colors[i];
            }
        } else {
            s32 i;
            line_count = D_001D9C80;
            for (i = 0; i < line_count && i < 12; i++) {
                line_starts[i] = D_001D9C88_0038FDF8[i];
                line_ends[i] = D_001D9CA0_0038FDF8[i];
                line_colors[i] = D_001D9CB8_0038FDF8[i];
            }
        }
    }
    {
        s32 i, char_count, line_width, y;
        text_box_fields->hC = 0;
        y = text_box_fields->hA;
        text_box_fields->hE = line_count * text_box_fields->h10;
        if (text_box_fields->fl & 2) y -= (s16)text_box_fields->hE >> 1;
        for (i = 0; i < line_count; i++, y += text_box_fields->h10) {
            if (y + text_box_fields->h10 < text_box_fields->h0) continue;
            if (text_box_fields->h2 < y) break;
            char_count = line_ends[i] - line_starts[i] + 1;
            if (len > 0 && len < char_count) char_count = len;
            line_width = 0;
            if (D_001D5B68 != 2) line_width = func_0038E928(text + line_starts[i], char_count, scale);
            if (D_001D5B68 != 0) {
                if (D_001D5B68 == 1) D_001D9CD0_0038FDF8[i] = line_width;
                else line_width = D_001D9CD0_0038FDF8[i];
            }
            if (text_box_fields->hC < line_width) text_box_fields->hC = line_width;
            if (!(text_box_fields->fl & 4)) {
                f32 draw_x, draw_y;
                u8 saved_snap;
                D_001D5B48[0] = (s32)color;
                draw_y = (f32)y;
                draw_x = (f32)text_box_fields->h8;
                if (text_box_fields->fl & 1) draw_x -= (f32)(line_width >> 1);
                saved_snap = D_001D5B40;
                if (text_box_fields->fl & 8) {
                    draw_x += (f32)text_box_fields->h14 * 0.0625f;
                    draw_y += (f32)text_box_fields->h16 * 0.0625f;
                    D_001D5B40 = 0;
                }
                func_0038EBC8_0038FDF8(draw_x, draw_y, D_001D5B48[line_colors[i]], text + line_starts[i], char_count, scale, scale_y, 0, (text_box_fields->fl >> 5) & 1, shadow_color, (f32)text_box_fields->h18, (f32)text_box_fields->h1A);
                D_001D5B40 = saved_snap;
            }
            if (len > 0) {
                len -= char_count;
                if (len <= 0) break;
            }
        }
    }
    D_001D5B41 = 0;
    if (D_001D5B94 != 1 && !(text_box_fields->fl & 0x10)) func_003A98B8(0, D_001D4BC0_0038FDF8 - 1, 0, D_001D4BC4_0038FDF8 - 1);
    D_001D5B68 = 0;
}
/* localdecomp:end func_0038FDF8 */
