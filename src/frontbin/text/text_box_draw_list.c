#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_box_draw_list.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00390388 */
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 fl; s16 h14, h16, h18, h1A; } TextPrintArea;
typedef struct { s16 key; s8 val; u8 end; } FontKerningPair;
extern s32 game_mode;
extern u8 font_preserve_colours, font_colour_codes_enabled, font_pixel_snap_enabled;
extern s32 text_box_layout_cache_mode;
extern s32 font_text_colors[2];
extern s32 text_box_cached_line_count;
extern u16 text_box_cached_line_starts[4], text_box_cached_line_ends[4], text_box_cached_line_colors[4], text_box_cached_line_widths[4];
extern s32 current_font_tables_0038B1E8;
extern s32 font_current_kerning;
extern s32 front_screen_width_0038B1E8, front_screen_height_0038B1E8;
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_string_width_0038B1E8(u8 *, s32, f32);
extern void font_draw_string_0038B1E8(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 h12; s16 h14, h16; } TextListBox;
typedef struct { u32 w0, w1; } FontGlyph;
extern s32 game_mode;
extern u8 font_preserve_colours;
extern s32 font_text_colors[2];
extern s32 text_box_selected_color[];
extern s32 front_screen_width[];
extern s32 front_screen_height[];
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_string_width_00390388(u8 *, s32, f32);
extern void font_draw_string_00390388(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 game_mode;
extern u8 font_preserve_colours;
__asm__(".extern D_001D5B41, 1");
extern s32 font_text_colors[2];
__asm__(".extern D_001D5B48, 8");
extern s32 text_box_selected_color[];
extern s32 *current_font_tables[];
extern s32 front_screen_width[];
extern s32 front_screen_height[];
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern s32 font_string_width_00390388(u8 *, s32, f32);
extern void font_draw_string_00390388(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* Word-wraps the string_count strings in strs one after another into the text box and draws the
   lines. String selected is drawn in selected_color and the rest in color; the position of a
   selected line is returned through out_x and out_y. */
void text_box_draw_list(TextListBox *box, long color, u8 **strs, s32 string_count, s16 selected, long selected_color, s32 *out_x, s32 *out_y, f32 scale) {
    s16 line_start[80];
    s16 line_end[80];
    s16 line_color[80];
    u8 *line_str[80];
    s32 code, next_code;
    s32 chars_left;
    s32 first;
    s32 line_count;
    s32 j;
    f32 quarter_scale, wrap_width;

    if (game_mode != 1 && !(box->h12 & 0x10)) {
        packet_set_scissor(box->h4, box->h6 - 1, box->h0, box->h2 - 1);
    }
    first = 1;
    font_preserve_colours = 1;
    chars_left = -1;
    quarter_scale = scale * 0.25f;
    if (((u8)box->h12 ^ 1) & 1) {
        wrap_width = (f32)(box->h6 - box->h8);
    } else {
        s32 r = box->h6 - box->h8;
        s32 l = box->h8 - box->h4;
        if (r < l) l = r;
        wrap_width = (f32)l;
        wrap_width *= 2.0f;
    }
    j = 0;
    do {
        line_count = 0;
        for (; j < string_count; j++) {
            u8 *s = strs[j];
            s32 pos = 0;
            while (s[pos] != 0 && line_count < 0x4F) {
                s32 k = line_count;
                s32 brk;
                f32 w;
                line_str[k] = s;
                line_start[k] = pos;
                {
                    s16 *cp = line_color + k;
                    if (selected < 0 || selected != j) *cp = 0;
                    else *cp = 5;
                }
                w = 0.0f;
                brk = pos;
                while (w < wrap_width) {
                    u8 c = s[pos];
                    if (c == 0x20 || c < 0x10 || c == 0x2F) brk = pos;
                    if (s[pos] < 2) break;
                    pos += font_decode_char(s, pos, &code);
                    {
                        FontGlyph *g = (FontGlyph *)(code * 8 + (u32)current_font_tables[0]);
                        if (g->w1 & 0x1F800000) {
                            f32 f = (f32)(s32)(((g->w0 >> 25) + 2) & 0xFC) * quarter_scale;
                            if (first) first = 0;
                            else w -= f;
                            w += (f32)((((FontGlyph *)current_font_tables[0])[code].w1 >> 23) & 0x3F) * scale;
                            font_decode_char(s, pos + 1, &next_code);
                            if (next_code >= 0x10) {
                                w += (f32)(((((FontGlyph *)current_font_tables[0])[code].w1 >> 29) + 2) & 0xFC) * 0.25f * scale;
                            }
                        }
                    }
                    pos++;
                }
                line_end[k] = brk;
                if ((s16)brk == line_start[k]) line_end[k] = pos;
                pos = line_end[k];
                if (s[pos] == 0x20 || s[pos] < 0x10) line_end[k]--;
                line_count++;
                if (s[pos] == 0) break;
                pos++;
                if (pos == chars_left) break;
            }
        }
    } while (0);
    {
        s32 y, i;
        {
            s32 t = line_count * box->h10;
            box->hC = 0;
            box->hE = t;
            y = box->hA;
            if (box->h12 & 2) y -= t >> 1;
        }
        for (i = 0; i < line_count; i++) {
            if (y + box->h10 >= box->h0 && box->h2 >= y) {
                s32 len = line_end[i] - line_start[i] + 1;
                s32 line_width;
                if (chars_left > 0 && chars_left < len) len = chars_left;
                line_width = font_string_width_00390388(line_str[i] + line_start[i], len, 1.0f);
                if (box->hC < line_width) box->hC = line_width;
                if (!(box->h12 & 4)) {
                    u16 fl;
                    font_text_colors[0] = color;
                    text_box_selected_color[0] = selected_color;
                    fl = box->h12;
                    if (fl & 8) {
                        f32 x, yy;
                        u16 hx;
                        if (fl & 1) {
                            x = (f32)(box->h8 - (line_width >> 1)) + (f32)box->h14 * 0.0625f;
                            hx = box->h8;
                        } else {
                            x = (f32)box->h8 + (f32)box->h14 * 0.0625f;
                            hx = box->h8;
                        }
                        yy = (f32)y + (f32)box->h16 * 0.0625f;
                        if (line_color[i] == 5) {
                            *out_x = (s16)hx;
                            *out_y = (s32)yy + (s32)((f32)box->h10 * 0.5f - 0.5f);
                        }
                        font_draw_string_00390388(x, yy, font_text_colors[line_color[i]], line_str[i] + line_start[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                    } else {
                        if (fl & 1) {
                            font_draw_string_00390388((f32)(box->h8 - (line_width >> 1)), (f32)y, font_text_colors[line_color[i]], line_str[i] + line_start[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        } else {
                            font_draw_string_00390388((f32)box->h8, (f32)y, font_text_colors[line_color[i]], line_str[i] + line_start[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        }
                        if (line_color[i] == 5) {
                            *out_x = box->h8;
                            *out_y = y + (s32)((f32)box->h10 * 0.5f - 0.5f);
                        }
                    }
                }
                if (chars_left > 0) {
                    chars_left -= len;
                    if (chars_left <= 0) break;
                }
            }
            y += box->h10;
        }
    }
    font_preserve_colours = 0;
    if (game_mode != 1 && !(box->h12 & 0x10)) {
        packet_set_scissor(0, front_screen_width[0] - 1, 0, front_screen_height[0] - 1);
    }
}
/* localdecomp:end func_00390388 */
