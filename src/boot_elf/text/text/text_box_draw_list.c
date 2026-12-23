#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/text/text_box_draw_list.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern s32 *font_current_glyphs[];
extern u8 font_colour_codes_enabled;

typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 fl; s16 h14, h16, h18, h1A; } TextPrintArea;
typedef struct { s16 key; s8 val; u8 end; } FontKerningPair;
extern s32 game_mode;
extern u8 font_preserve_colours, font_colour_codes_enabled, font_pixel_snap_enabled;
extern s32 text_box_layout_cache_mode;
extern s32 font_text_colors[2];
extern s32 text_box_cached_line_count;
extern u16 text_box_cached_line_starts[4], text_box_cached_line_ends[4], text_box_cached_line_colors[4], text_box_cached_line_widths[4];
extern s32 font_current_glyphs_0038FD40;
extern s32 font_current_kerning;
extern s32 screen_width_0038FD40, screen_height_0038FD40;
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_string_width_0038FD40(u8 *, s32, f32);
extern void font_draw_string_0038FD40(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 h12; s16 h14, h16; } TextListBox;
typedef struct { u32 w0, w1; } FontGlyph;
extern s32 game_mode;
extern u8 font_preserve_colours;
extern s32 font_text_colors[2];
extern s32 text_box_selected_color[];
extern s32 screen_width[];
extern s32 screen_height[];
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_string_width_00390768(u8 *, s32, f32);
extern void font_draw_string_00390768(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* localdecomp:start func_00390768 */
extern s32 game_mode_00390768 __attribute__((section(".data")));
__asm__(".extern D_001D5B41, 1");
__asm__(".extern D_001D5B48, 8");
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
/* Draws a list of strings, word-wrapped, inside a text box, with the selected one in
   selected_color. Writes the position of the selected entry to selected_x and selected_y
   (probably for a cursor). */
void text_box_draw_list(TextListBox *box, long color, u8 **strings, s32 count, s16 selected, long selected_color, s32 *selected_x, s32 *selected_y, f32 scale) {
    s16 line_starts[80];
    s16 line_ends[80];
    s16 line_colors[80];
    u8 *line_text[80];
    s32 code, next_code;
    s32 chars_left;
    s32 first;
    s32 line_count;
    s32 item;
    f32 quarter_scale, wrap_width;

    if (game_mode_00390768 != 1 && !(box->h12 & 0x10)) {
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
    item = 0;
    do {
        line_count = 0;
        for (; item < count; item++) {
            u8 *s = strings[item];
            s32 pos = 0;
            while (s[pos] != 0 && line_count < 0x4F) {
                s32 k = line_count;
                s32 last_break;
                f32 line_width;
                line_text[k] = s;
                line_starts[k] = pos;
                {
                    s16 *cp = line_colors + k;
                    if (selected < 0) *cp = 0;
                    else if (selected != item) *cp = 0;
                    else *cp = 5;
                }
                line_width = 0.0f;
                last_break = pos;
                while (line_width < wrap_width) {
                    u8 c = s[pos];
                    if (c == 0x20 || c < 0x10 || c == 0x2F) last_break = pos;
                    if (s[pos] < 2) break;
                    pos += font_decode_char(s, pos, &code);
                    if (((FontGlyph *)font_current_glyphs[0])[code].w1 & 0x1F800000) {
                        f32 f = (f32)(s32)(((((FontGlyph *)font_current_glyphs[0])[code].w0 >> 25) + 2) & 0xFC) * quarter_scale;
                        if (first) first = 0;
                        else line_width -= f;
                        line_width += (f32)((((FontGlyph *)font_current_glyphs[0])[code].w1 >> 23) & 0x3F) * scale;
                        font_decode_char(s, pos + 1, &next_code);
                        if (next_code >= 0x10) {
                            line_width += (f32)(((((FontGlyph *)font_current_glyphs[0])[code].w1 >> 29) + 2) & 0xFC) * 0.25f * scale;
                        }
                    }
                    pos++;
                }
                line_ends[k] = last_break;
                if (line_ends[k] == line_starts[k]) line_ends[k] = pos;
                pos = line_ends[k];
                if (s[pos] == 0x20 || s[pos] < 0x10) line_ends[k]--;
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
                s32 len = line_ends[i] - line_starts[i] + 1;
                s32 text_width;
                if (chars_left > 0 && chars_left < len) len = chars_left;
                text_width = font_string_width_00390768(line_text[i] + line_starts[i], len, 1.0f);
                if (box->hC < text_width) box->hC = text_width;
                if (!(box->h12 & 4)) {
                    u16 fl;
                    font_text_colors[0] = color;
                    text_box_selected_color[0] = selected_color;
                    fl = box->h12;
                    if (fl & 8) {
                        f32 x, yy;
                        if (fl & 1) {
                            x = (f32)(box->h8 - (text_width >> 1)) + (f32)box->h14 * 0.0625f;
                        } else {
                            x = (f32)box->h8 + (f32)box->h14 * 0.0625f;
                        }
                        yy = (f32)y + (f32)box->h16 * 0.0625f;
                        if (line_colors[i] == 5) {
                            *selected_x = box->h8;
                            *selected_y = (s32)yy + (s32)((f32)box->h10 * 0.5f - 0.5f);
                        }
                        font_draw_string_00390768(x, yy, font_text_colors[line_colors[i]], line_text[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                    } else {
                        if (fl & 1) {
                            font_draw_string_00390768((f32)(box->h8 - (text_width >> 1)), (f32)y, font_text_colors[line_colors[i]], line_text[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        } else {
                            font_draw_string_00390768((f32)box->h8, (f32)y, font_text_colors[line_colors[i]], line_text[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        }
                        if (line_colors[i] == 5) {
                            *selected_x = box->h8;
                            *selected_y = y + (s32)((f32)box->h10 * 0.5f - 0.5f);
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
    if (game_mode_00390768 != 1 && !(box->h12 & 0x10)) {
        packet_set_scissor(0, screen_width[0] - 1, 0, screen_height[0] - 1);
    }
}
/* localdecomp:end func_00390768 */
