#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/text/font_print_window_mp.h"
#include "structs/text_types.h"

/* localdecomp:start func_L39_00593468 */
typedef struct {
    s16 top;         /* 0x00 */
    s16 bottom;      /* 0x02 */
    s16 left;        /* 0x04 */
    s16 right;       /* 0x06 */
    s16 x;           /* 0x08 */
    s16 y;           /* 0x0A */
    s16 widest_line; /* 0x0C */
    s16 height;      /* 0x0E */
    s16 line_height; /* 0x10 */
    u16 flags;       /* 0x12 */
    s16 dx;          /* 0x14 */
    s16 dy;          /* 0x16 */
    s16 shadow_dx;   /* 0x18 */
    s16 shadow_dy;   /* 0x1A */
} FontPrintWindow;

extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern s32 font_string_width(u8 *, s32, f32);
extern void font_draw_string(f32 x, f32 y, s32 a, s32 b, s32 c, f32 sx, f32 sy, s32 d, s32 e, f32 f, f32 g, unsigned long h);
extern void packet_set_scissor(s32, s32, s32, s32);

extern s32 mp_current_mode;
extern s32 screen_width_l39, screen_height_l39, screen_center_x_mp, screen_center_y_mp;
__asm__(".extern D_L39_00240300, 16");
__asm__(".extern D_L39_00240304, 16");
__asm__(".extern D_L39_00240308, 16");
__asm__(".extern D_L39_0024030C, 16");
extern s32 font_current_glyphs_mp;
__asm__(".extern D_L39_0024144C, 16");
extern u8 *font_current_kerning_mp;
__asm__(".extern D_L39_00241450, 16");
extern s32 font_window_cached_line_count;
extern s16 font_window_cached_line_starts[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAA8, 24");
extern s16 font_window_cached_line_ends[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAC0, 24");
extern s16 font_window_cached_line_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAD8, 24");
extern s16 font_window_cached_line_widths[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BAF0, 24");
extern u8 D_001D7118_sda;
__asm__(".extern D_001D7118_sda, 1");
extern u8 D_001D7119_sda;
__asm__(".extern D_001D7119_sda, 1");
extern u8 D_001D711A_sda;
__asm__(".extern D_001D711A_sda, 1");
extern s32 D_001D7120_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D7120_sda, 4");
extern s32 font_window_layout_cache_mode;
__asm__(".extern D_001D7140_sda, 4");
extern u8 D_001D7144_sda;
__asm__(".extern D_001D7144_sda, 1");

/* Prints word-wrapped text in a window: up to len characters, with per-line color codes,
   optional centering and shadow. It narrows the wrap width once to even out a short last line,
   and records the widest line and total height in the window. `font_window_layout_cache_mode` selects caching the
   layout (1) or reusing it (2). */
void font_print_window_mp(void *window, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long shadow_color) {
    FontPrintWindow *window_data = window;
    u8 *str = text;
    s16 line_starts[504];
    s16 line_ends[504];
    s16 line_colors[504];
    s32 glyph;
    s32 next_glyph;
    f32 quarter_scale;
    f32 kern;
    s32 wrap_width;
    s32 balance_done;
    s32 lines_before_balance;
    s32 full_width;
    s32 line_count;
    s32 color_index;
    f32 last_line_width;
    s32 rewrap;
    s32 first = 1;
    s32 k;
    s32 j;
    s32 m;
    s32 y;

    quarter_scale = sx * 0.25f;
    kern = 0.0f;
    glyph = 0;
    if (mp_current_mode != 1 && !(window_data->flags & 0x10)) {
        s32 a = (s32)((f32)screen_center_x_mp - (f32)screen_width_l39 * 0.5f);
        s32 b = (s32)((f32)screen_center_y_mp - (f32)screen_height_l39 * 0.5f);
        packet_set_scissor(window_data->left + a, window_data->right - 1 + a, window_data->top + b, window_data->bottom - 1 + b);
    }
    D_001D7119_sda = 1;
    if ((u8)(window_data->flags ^ 1) & 1) {
        wrap_width = window_data->right - window_data->x;
    } else {
        s32 r = window_data->right - window_data->x;
        s32 l = window_data->x - window_data->left;
        if (r < l) l = r;
        wrap_width = l * 2;
    }
    balance_done = D_001D7144_sda;
    lines_before_balance = 0;
    full_width = wrap_width;
    line_count = 0;
    color_index = 0;
    last_line_width = 0.0f;
    while (font_window_layout_cache_mode != 2) {
        s32 ok;
        s32 i;
        line_count = 0;
        ok = 1;
        first = 1;
        for (i = 0; ok && i != len; i++) {
            if (str[i] == 0) {
                ok = 0;
            } else if (line_count >= 499) {
                ok = 0;
            } else {
                f32 x;
                s32 brk;
                s32 cont;
                s32 next;
                line_starts[line_count] = i;
                next = line_count + 1;
                line_colors[line_count] = color_index;
                x = 0.0f;
                brk = i;
                cont = 1;
                while (x < (f32)wrap_width) {
                    u8 c;
                    if (str[i] == ' ' || str[i] < 0x10) brk = i;
                    if (D_001D711A_sda != 0 && (u8)(str[i] - 8) < 8) color_index = str[i] - 8;
                    c = str[i];
                    if (c == 0) {
                        ok = 0;
                        cont = 0;
                        i--;
                    } else if (c == 1) {
                        cont = 0;
                        i--;
                    } else {
                        FontGlyph *e;
                        s32 nx;
                        i += font_decode_char(str, i, &glyph);
                        e = (FontGlyph *)(glyph * 8 + font_current_glyphs_mp);
                        if (e->metrics & 0x1F800000) {
                            f32 b = (f32)(s32)(((e->page_and_kerning >> 25) + 2) & 0xFC) * quarter_scale;
                            f32 adv = (kern + (f32)(((e->metrics >> 29) + 2) & 0xFC)) * quarter_scale + (f32)((e->metrics >> 23) & 0x3F) * sx;
                            f32 w = (f32)((e->metrics >> 23) & 0x3F) * sx;
                            if (first) {
                                first = 0;
                            } else {
                                x -= b;
                            }
                            if (i != len) {
                                font_decode_char(str, i + 1, &next_glyph);
                                nx = next_glyph;
                                if (nx != 0) {
                                    x += adv + kern;
                                    if (e->page_and_kerning & 0xFFF0) {
                                        FontKerningPair *kp = (FontKerningPair *)(font_current_kerning_mp + ((e->page_and_kerning >> 2) & 0x3FFC));
                                        s32 r;
                                        if (kp != 0) {
                                            s32 j2;
                                            for (j2 = 0; kp[j2].end == 0; j2++) {
                                                if (kp[j2].ch == nx) {
                                                    r = kp[j2].adj;
                                                    goto found;
                                                }
                                            }
                                        }
                                        r = 0;
                                    found:
                                        kern = (f32)r;
                                        kern = kern * quarter_scale;
                                    } else {
                                        kern = 0.0f;
                                    }
                                } else {
                                    x += w;
                                }
                            } else {
                                x += w;
                            }
                        }
                    }
                    i++;
                    if (!cont) break;
                }
                if (D_001D711A_sda != 0 && (f32)wrap_width <= x) {
                    if (glyph >= 8) {
                        if (glyph <= 15) color_index = glyph - 8;
                    }
                }
                line_ends[line_count] = brk;
                if (line_ends[line_count] == line_starts[line_count]) {
                    if (x < (f32)wrap_width) {
                        line_ends[line_count] = i;
                    } else if (line_ends[line_count] + 1 < i) {
                        line_ends[line_count] = i - 2;
                    } else if (line_ends[line_count] < i) {
                        line_ends[line_count] = i - 1;
                    } else {
                        line_ends[line_count] = i;
                    }
                }
                i = line_ends[line_count];
                if (str[i] == ' ' || str[i] < 0x10) line_ends[line_count]--;
                line_count = next;
                last_line_width = x;
            }
        }
        rewrap = 0;
        if (balance_done == 0 && line_count >= 2) {
            if (lines_before_balance == 0) {
                if (last_line_width < (f32)(wrap_width >> 2)) {
                    lines_before_balance = line_count;
                    rewrap = 1;
                    wrap_width -= (wrap_width - (s32)last_line_width) / (line_count + 1);
                }
            } else if (lines_before_balance < line_count) {
                rewrap = 1;
                wrap_width = full_width;
                balance_done = 1;
            }
        }
        if (!rewrap) break;
    }
    if (font_window_layout_cache_mode != 0) {
        if (font_window_layout_cache_mode == 1) {
            font_window_cached_line_count = line_count;
            for (j = 0; j < line_count && j < 12; j++) {
                font_window_cached_line_starts[j] = line_starts[j];
                font_window_cached_line_ends[j] = line_ends[j];
                font_window_cached_line_colors[j] = line_colors[j];
            }
        } else {
            line_count = font_window_cached_line_count;
            for (m = 0; m < line_count && m < 12; m++) {
                line_starts[m] = font_window_cached_line_starts[m];
                line_ends[m] = font_window_cached_line_ends[m];
                line_colors[m] = font_window_cached_line_colors[m];
            }
        }
    }
    window_data->widest_line = 0;
    window_data->height = line_count * window_data->line_height;
    y = window_data->y;
    if (window_data->flags & 2) y -= window_data->height >> 1;
    for (k = 0; k < line_count; k++, y += window_data->line_height) {
        s32 n;
        s32 w;
        if (y + window_data->line_height < window_data->top) continue;
        if (window_data->bottom < y) break;
        n = line_ends[k] - line_starts[k] + 1;
        if (len > 0 && len < n) n = len;
        w = 0;
        if (font_window_layout_cache_mode != 2) w = font_string_width(str + line_starts[k], n, sx);
        if (font_window_layout_cache_mode != 0) {
            if (font_window_layout_cache_mode == 1) {
                font_window_cached_line_widths[k] = w;
            } else {
                w = font_window_cached_line_widths[k];
            }
        }
        if (window_data->widest_line < w) window_data->widest_line = w;
        if (!(window_data->flags & 4)) {
            f32 fx;
            f32 fy;
            u16 fl;
            u8 saved;
            D_001D7120_sda[0] = color;
            fy = (f32)y;
            fl = window_data->flags;
            fx = (f32)window_data->x;
            if (fl & 1) fx -= (f32)(w >> 1);
            saved = D_001D7118_sda;
            if (fl & 8) {
                fx += (f32)window_data->dx * 0.0625f;
                fy += (f32)window_data->dy * 0.0625f;
                D_001D7118_sda = 0;
            }
            font_draw_string(fx, fy, D_001D7120_sda[line_colors[k]], (s32)(str + line_starts[k]), n, sx, sy, 0, (window_data->flags >> 5) & 1,
                          (f32)window_data->shadow_dx, (f32)window_data->shadow_dy, shadow_color);
            D_001D7118_sda = saved;
        }
        if (len > 0) {
            len -= n;
            if (len <= 0) break;
        }
    }
    D_001D7119_sda = 0;
    if (mp_current_mode != 1 && !(window_data->flags & 0x10)) {
        packet_set_scissor(0, screen_width_l39 - 1, 0, screen_height_l39 - 1);
    }
    font_window_layout_cache_mode = 0;
}
/* localdecomp:end func_L39_00593468 */

/* localdecomp:start func_L39_00593E40 */
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
} B_00593E40;
typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 w1;
} G_00593E40;
extern s32 font_list_selected_color_mp;
__asm__(".extern D_L39_00242844, 16");
__asm__(".extern D_001D7120_sda, 8");
__asm__(".extern D_001D7119_sda, 1");
/* Prints a list of strings, each word-wrapped, one below the other in a window, with entry
   number selected in highlight color 5. Returns the position of that line through selected_x and
   selected_y. */
void font_print_list_mp(B_00593E40 *window, f32 scale, long color, u8 **items, s32 item_count, s16 selected, long cb, s32 *selected_x, s32 *selected_y) {
    s16 line_starts[500];
    s16 line_ends[500];
    s16 line_colors[500];
    u8 *lines[500];
    s32 glyph, next_glyph;
    s32 char_limit;
    s32 first;
    s32 line_count;
    s32 j;
    f32 quarter, wrap_width;

    if (mp_current_mode != 1 && !(window->unk_12 & 0x10)) {
        packet_set_scissor(window->unk_04, window->unk_06 - 1, window->unk_00, window->unk_02 - 1);
    }
    first = 1;
    D_001D7119_sda = 1;
    char_limit = -1;
    quarter = scale * 0.25f;
    if ((*(u8 *)&window->unk_12 ^ 1) & 1) {
        wrap_width = (f32)(window->unk_06 - window->unk_08);
    } else {
        s32 r = window->unk_06 - window->unk_08;
        s32 l = window->unk_08 - window->unk_04;
        if (r < l) l = r;
        wrap_width = (f32)l;
        wrap_width *= 2.0f;
    }
    j = 0;
    do {
        line_count = 0;
        for (; j < item_count; j++) {
            u8 *s = items[j];
            s32 pos = 0;
            while (s[pos] != 0 && line_count < 0x1F3) {
                s32 k = line_count;
                s32 brk;
                f32 w;
                lines[k] = s;
                line_starts[k] = pos;
                {
                    s16 *cp = line_colors + k;
                    if (selected < 0) *cp = 0;
                    else if (selected != j) *cp = 0;
                    else *cp = 5;
                }
                w = 0.0f;
                brk = pos;
                while (w < wrap_width) {
                    u8 c = s[pos];
                    if (c == 0x20 || c < 0x10 || c == 0x2F) brk = pos;
                    if (s[pos] < 2) break;
                    pos += font_decode_char(s, pos, &glyph);
                    {
                        if (((G_00593E40 *)font_current_glyphs_mp)[glyph].w1 & 0x1F800000) {
                            f32 f = (f32)(s32)(((((G_00593E40 *)font_current_glyphs_mp)[glyph].unk_00 >> 25) + 2) & 0xFC) * quarter;
                            if (first) first = 0;
                            else w -= f;
                            w += (f32)((((G_00593E40 *)font_current_glyphs_mp)[glyph].w1 >> 23) & 0x3F) * scale;
                            font_decode_char(s, pos + 1, &next_glyph);
                            if (next_glyph >= 0x10) {
                                w += (f32)(((((G_00593E40 *)font_current_glyphs_mp)[glyph].w1 >> 29) + 2) & 0xFC) * 0.25f * scale;
                            }
                        }
                    }
                    pos++;
                }
                line_ends[k] = brk;
                if ((s16)brk == line_starts[k]) line_ends[k] = pos;
                pos = line_ends[k];
                if (s[pos] == 0x20 || s[pos] < 0x10) line_ends[k]--;
                line_count++;
                if (s[pos] == 0) break;
                pos++;
                if (pos == char_limit) break;
            }
        }
    } while (0);
    {
        s32 y, i;
        {
            s32 t = line_count * window->unk_10;
            window->unk_0C = 0;
            window->unk_0E = t;
            y = window->unk_0A;
            if (window->unk_12 & 2) y -= t >> 1;
        }
        for (i = 0; i < line_count; i++) {
            if (y + window->unk_10 >= window->unk_00 && window->unk_02 >= y) {
                s32 len = line_ends[i] - line_starts[i] + 1;
                s32 wpx;
                if (char_limit > 0 && char_limit < len) len = char_limit;
                wpx = font_string_width(lines[i] + line_starts[i], len, 1.0f);
                if (window->unk_0C < wpx) window->unk_0C = wpx;
                if (!(window->unk_12 & 4)) {
                    u16 fl;
                    font_list_selected_color_mp = cb;
                    D_001D7120_sda[0] = color;
                    fl = window->unk_12;
                    if (fl & 8) {
                        f32 x, yy;
                        u16 hx;
                        if (fl & 1) {
                            x = (f32)(window->unk_08 - (wpx >> 1)) + (f32)window->unk_14 * 0.0625f;
                            hx = window->unk_08;
                        } else {
                            x = (f32)window->unk_08 + (f32)window->unk_14 * 0.0625f;
                            hx = window->unk_08;
                        }
                        yy = (f32)y + (f32)window->unk_16 * 0.0625f;
                        if (line_colors[i] == 5) {
                            *selected_x = (s16)hx;
                            *selected_y = (s32)yy + (s32)((f32)window->unk_10 * 0.5f - 0.5f);
                        }
                        ((void (*)(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32))font_draw_string)(x, yy, D_001D7120_sda[line_colors[i]], lines[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                    } else {
                        if (fl & 1) {
                            ((void (*)(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32))font_draw_string)((f32)(window->unk_08 - (wpx >> 1)), (f32)y, D_001D7120_sda[line_colors[i]], lines[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        } else {
                            ((void (*)(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32))font_draw_string)((f32)window->unk_08, (f32)y, D_001D7120_sda[line_colors[i]], lines[i] + line_starts[i], len, scale, scale, 0, 0, 0x80000000UL, 0.0f, 0.0f);
                        }
                        if (line_colors[i] == 5) {
                            *selected_x = window->unk_08;
                            *selected_y = y + (s32)((f32)window->unk_10 * 0.5f - 0.5f);
                        }
                    }
                }
                if (char_limit > 0) {
                    char_limit -= len;
                    if (char_limit <= 0) break;
                }
            }
            y += window->unk_10;
        }
    }
    D_001D7119_sda = 0;
    if (mp_current_mode != 1 && !(window->unk_12 & 0x10)) {
        packet_set_scissor(0, screen_width_l39 - 1, 0, screen_height_l39 - 1);
    }
}
/* localdecomp:end func_L39_00593E40 */
