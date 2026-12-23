#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_box_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void text_box_draw(s32, long, s32, s32, unsigned long, s32, f32, f32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038FA18 */
/* the copy of func_0038FDF8 */
/* from the NTSC decomp's func_0038FD40 */
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 fl; s16 h14, h16, h18, h1A; } TextPrintArea;
typedef struct { s16 key; s8 val; u8 end; } FontKerningPair;
typedef struct { u32 w0, w4; } FontGlyph;
/* Ps2EeAs uses $gp for these only if it knows their size before the first use. */
__asm__(".extern D_001D5B40, 1");
__asm__(".extern D_001D5B41, 1");
__asm__(".extern D_001D5B42, 1");
__asm__(".extern D_001D5B48, 8");
__asm__(".extern D_001D5B68, 4");
__asm__(".extern D_001D5B6C, 1");
extern s32 game_mode;
extern u8 font_pixel_snap_enabled, font_preserve_colours, font_colour_codes_enabled, text_box_rewrap_disabled;
extern s32 font_text_colors[2];
extern s32 text_box_layout_cache_mode;
extern s32 text_box_cached_line_count;
extern u16 text_box_cached_line_starts[12] __attribute__((section(".sdata")));
extern u16 text_box_cached_line_ends[12] __attribute__((section(".sdata")));
extern u16 text_box_cached_line_colors[12] __attribute__((section(".sdata")));
extern s16 text_box_cached_line_widths[12] __attribute__((section(".sdata")));
extern FontGlyph *current_font_tables;
extern s32 font_current_kerning;
extern s32 front_screen_width, front_screen_height;
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_string_width(u8 *str, s32 len, f32 scale);
extern void font_draw_string(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* Returns the kerning adjustment listed for character c in the kerning list k, or 0 when k is
   null or has no entry for it. */
static __inline__ s32 kern_0038FA18(FontKerningPair *pairs, s32 next_code) {
    if (pairs != 0) {
        for (; pairs->end == 0; pairs++) {
            if (pairs->key == next_code) return pairs->val;
        }
    }
    return 0;
}
/* Word-wraps str into the text box and draws it, recording the widest line and total height in
   the box. Flags: 1 center horizontally, 2 center vertically, 4 measure only, 8 sub-pixel
   offset, 0x10 no scissor, 0x20 drop shadow. `text_box_layout_cache_mode` 1 saves the layout and 2 reuses it; a
   short last line makes it wrap again narrower. */
void text_box_draw(s32 box_ptr, long color, s32 str, s32 length, unsigned long shadow_color, s32 a5, f32 scale_x, f32 scale_y) {
    TextPrintArea *textbox = (TextPrintArea *)box_ptr;
    u8 *text = (u8 *)str;
    s16 line_start[0x50], line_end[0x50], line_color[0x50];
    s32 glyph_code, next_code;
    s32 keep, squeezed_lines, full_width, next;
    s32 lines, pos, wrap_width;
    s32 break_pos;
    u8 first, cont, rewrap;
    s32 color_index, ln;
    f32 last_width, adv, adv_k, x, kern, quarter_scale;
    first = 1;
    quarter_scale = scale_x * 0.25f;
    kern = 0.0f;
    glyph_code = 0;
    if (game_mode != 1 && !(textbox->fl & 0x10)) packet_set_scissor(textbox->h4, textbox->h6 - 1, textbox->h0, textbox->h2 + 3);
    font_preserve_colours = 1;
    if (((u8)textbox->fl ^ 1) & 1) {
        wrap_width = textbox->h6 - textbox->h8;
    } else {
        s32 right = textbox->h6 - textbox->h8;
        s32 left = textbox->h8 - textbox->h4;
        if (right < left) left = right;
        wrap_width = left * 2;
    }
    lines = 0;
    color_index = 0;
    keep = text_box_rewrap_disabled;
    squeezed_lines = 0;
    last_width = 0.0f;
    full_width = wrap_width;
    if (text_box_layout_cache_mode != 2) {
        do {
            lines = 0;
            cont = 1;
            first = 1;
            pos = 0;
            while (cont != 0 && pos != length) {
                if (text[pos] == 0 || lines >= 0x4F) {
                    cont = 0;
                } else {
                    s32 go;
                    x = 0.0f;
                    ln = lines;
                    line_start[ln] = pos;
                    next = lines + 1;
                    line_color[ln] = color_index;
                    break_pos = pos;
                    go = 1;
                    while (go != 0 && x < (f32)wrap_width) {
                        if (text[pos] == 0x20 || text[pos] < 0x10) break_pos = pos;
                        if (font_colour_codes_enabled != 0 && (u8)(text[pos] - 8) < 8) color_index = text[pos] - 8;
                        if (text[pos] == 0) {
                            cont = 0;
                            go = 0;
                            pos--;
                        } else if (text[pos] == 1) {
                            go = 0;
                            pos--;
                        } else {
                            FontGlyph *g;
                            pos += font_decode_char(text, pos, &glyph_code);
                            g = (FontGlyph *)((glyph_code << 3) + (s32)current_font_tables);
                            if (g->w4 & 0x1F800000) {
                                f32 lead = (f32)(s32)(((g->w0 >> 25) + 2) & 0xFC) * quarter_scale;
                                adv_k = (kern + (f32)(((g->w4 >> 29) + 2) & 0xFC)) * quarter_scale + (f32)((g->w4 >> 23) & 0x3F) * scale_x;
                                adv = (f32)((g->w4 >> 23) & 0x3F) * scale_x;
                                if (first) first = 0;
                                else x -= lead;
                                if (pos != length && (font_decode_char(text, pos + 1, &next_code), next_code != 0)) {
                                    u32 e0 = g->w0;
                                    x += adv_k + kern;
                                    if (e0 & 0xFFF0) {
                                        FontKerningPair *k = (FontKerningPair *)((u8 *)font_current_kerning + ((e0 >> 2) & 0x3FFC));
                                        kern = (f32)kern_0038FA18(k, next_code);
                                        kern *= quarter_scale;
                                    } else {
                                        kern = 0.0f;
                                    }
                                } else {
                                    x += adv;
                                }
                            }
                        }
                        pos++;
                    }
                    if (font_colour_codes_enabled != 0 && (f32)wrap_width <= x) {
                        if (glyph_code >= 8) { if (glyph_code <= 15) color_index = glyph_code - 8; }
                    }
                    line_end[ln] = break_pos;
                    if ((s16)break_pos == line_start[ln]) {
                        if (x < (f32)wrap_width) line_end[ln] = pos;
                        else if ((s16)break_pos + 1 < pos) line_end[ln] = pos - 2;
                        else if ((s16)break_pos < pos) line_end[ln] = pos - 1;
                        else line_end[ln] = pos;
                    }
                    pos = line_end[ln];
                    if (text[pos] == 0x20 || text[pos] < 0x10) line_end[ln]--;
                    lines = next;
                    last_width = x;
                }
                pos++;
            }
            rewrap = 0;
            if (keep == 0 && lines >= 2) {
                if (squeezed_lines == 0) {
                    f32 quarter = (f32)(wrap_width >> 2);
                    if (last_width < quarter) {
                        squeezed_lines = lines;
                        rewrap = 1;
                        wrap_width = wrap_width - (wrap_width - (s32)last_width) / (lines + 1);
                    }
                } else if (squeezed_lines < lines) {
                    rewrap = 1;
                    wrap_width = full_width;
                    keep = 1;
                }
            }
            if (rewrap == 0) break;
            if (text_box_layout_cache_mode == 2) break;
        } while (1);
    }
    if (text_box_layout_cache_mode != 0) {
        if (text_box_layout_cache_mode == 1) {
            s32 i;
            text_box_cached_line_count = lines;
            for (i = 0; i < lines && i < 12; i++) {
                text_box_cached_line_starts[i] = line_start[i];
                text_box_cached_line_ends[i] = line_end[i];
                text_box_cached_line_colors[i] = line_color[i];
            }
        } else {
            s32 i;
            lines = text_box_cached_line_count;
            for (i = 0; i < lines && i < 12; i++) {
                line_start[i] = text_box_cached_line_starts[i];
                line_end[i] = text_box_cached_line_ends[i];
                line_color[i] = text_box_cached_line_colors[i];
            }
        }
    }
    {
        s32 i, n, lw, y;
        textbox->hC = 0;
        y = textbox->hA;
        textbox->hE = lines * textbox->h10;
        if (textbox->fl & 2) y -= (s16)textbox->hE >> 1;
        for (i = 0; i < lines; i++, y += textbox->h10) {
            if (y + textbox->h10 < textbox->h0) continue;
            if (textbox->h2 < y) break;
            n = line_end[i] - line_start[i] + 1;
            if (length > 0 && length < n) n = length;
            lw = 0;
            if (text_box_layout_cache_mode != 2) lw = font_string_width(text + line_start[i], n, scale_x);
            if (text_box_layout_cache_mode != 0) {
                if (text_box_layout_cache_mode == 1) text_box_cached_line_widths[i] = lw;
                else lw = text_box_cached_line_widths[i];
            }
            if (textbox->hC < lw) textbox->hC = lw;
            if (!(textbox->fl & 4)) {
                f32 fx, fy;
                u8 save;
                font_text_colors[0] = (s32)color;
                fy = (f32)y;
                fx = (f32)textbox->h8;
                if (textbox->fl & 1) fx -= (f32)(lw >> 1);
                save = font_pixel_snap_enabled;
                if (textbox->fl & 8) {
                    fx += (f32)textbox->h14 * 0.0625f;
                    fy += (f32)textbox->h16 * 0.0625f;
                    font_pixel_snap_enabled = 0;
                }
                font_draw_string(fx, fy, font_text_colors[line_color[i]], text + line_start[i], n, scale_x, scale_y, 0, (textbox->fl >> 5) & 1, shadow_color, (f32)textbox->h18, (f32)textbox->h1A);
                font_pixel_snap_enabled = save;
            }
            if (length > 0) {
                length -= n;
                if (length <= 0) break;
            }
        }
    }
    font_preserve_colours = 0;
    if (game_mode != 1 && !(textbox->fl & 0x10)) packet_set_scissor(0, front_screen_width - 1, 0, front_screen_height - 1);
    text_box_layout_cache_mode = 0;
}
/* localdecomp:end func_0038FA18 */
