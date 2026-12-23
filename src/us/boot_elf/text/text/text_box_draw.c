#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_0038FDF8 (src/boot_elf/text/38FDF8.c): NTSC-U has no D_001D5B6C flag, so the line-squeeze retry starts with keep = 0; NTSC-U addresses */
/* localdecomp:start func_U_0038FD40 */
/* from the NTSC decomp's func_0038FD40 */
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; u16 fl; s16 h14, h16, h18, h1A; } TextPrintArea;
typedef struct { s16 key; s8 val; u8 end; } FontKerningPair;
typedef struct { u32 w0, w4; } FontGlyph;
/* Ps2EeAs uses $gp for these only if it knows their size before the first use. */
__asm__(".extern D_U_001D5B40, 1");
__asm__(".extern D_U_001D5B41, 1");
__asm__(".extern D_U_001D5B42, 1");
__asm__(".extern D_U_001D5B48, 8");
__asm__(".extern D_U_001D5B68, 4");
extern s32 game_mode_us;
extern u8 font_pixel_snap_enabled_us, font_preserve_colours_us, font_colour_codes_enabled_us;
extern s32 font_text_colors_us[2];
extern s32 text_box_layout_cache_mode_us;
extern s32 text_box_cached_line_count_us;
extern u16 D_U_001D9D08_0038FD40[12] __attribute__((section(".sdata")));
extern u16 D_U_001D9D20_0038FD40[12] __attribute__((section(".sdata")));
extern u16 D_U_001D9D38_0038FD40[12] __attribute__((section(".sdata")));
extern s16 D_U_001D9D50_0038FD40[12] __attribute__((section(".sdata")));
extern FontGlyph *D_001D55C4_0038FD40;
extern s32 font_current_kerning_us;
extern s32 D_001D4BC0_0038FD40, D_001D4BC4_0038FD40;
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 font_string_width(u8 *str, s32 len, f32 scale);
extern void func_U_0038EB10_0038FD40(f32, f32, s32, u8 *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
static __inline__ s32 kern_0038FD40(FontKerningPair *k, s32 c) {
    if (k != 0) {
        for (; k->end == 0; k++) {
            if (k->key == c) return k->val;
        }
    }
    return 0;
}
void text_box_draw_boot_us(s32 box, long color, s32 str, s32 len, unsigned long flags64, s32 a5, f32 scale, f32 scale2) {
    TextPrintArea *o = (TextPrintArea *)box;
    u8 *text = (u8 *)str;
    s16 st[0x50], en[0x50], sty[0x50];
    s32 code, ncode;
    s32 keep, squeezed, w_full, next;
    s32 lines, pos, w;
    s32 brk;
    u8 first, cont, retry;
    s32 style, ln;
    f32 last_x, adv, adv_k, x, kern, q;
    first = 1;
    q = scale * 0.25f;
    kern = 0.0f;
    code = 0;
    if (game_mode_us != 1 && !(o->fl & 0x10)) packet_set_scissor(o->h4, o->h6 - 1, o->h0, o->h2 + 3);
    font_preserve_colours_us = 1;
    if (((u8)o->fl ^ 1) & 1) {
        w = o->h6 - o->h8;
    } else {
        s32 right = o->h6 - o->h8;
        s32 left = o->h8 - o->h4;
        if (right < left) left = right;
        w = left * 2;
    }
    lines = 0;
    style = 0;
    keep = 0;
    squeezed = 0;
    last_x = 0.0f;
    w_full = w;
    if (text_box_layout_cache_mode_us != 2) {
        do {
            lines = 0;
            cont = 1;
            first = 1;
            pos = 0;
            while (cont != 0 && pos != len) {
                if (text[pos] == 0 || lines >= 0x4F) {
                    cont = 0;
                } else {
                    s32 go;
                    x = 0.0f;
                    ln = lines;
                    st[ln] = pos;
                    next = lines + 1;
                    sty[ln] = style;
                    brk = pos;
                    go = 1;
                    while (go != 0 && x < (f32)w) {
                        if (text[pos] == 0x20 || text[pos] < 0x10) brk = pos;
                        if (font_colour_codes_enabled_us != 0 && (u8)(text[pos] - 8) < 8) style = text[pos] - 8;
                        if (text[pos] == 0) {
                            cont = 0;
                            go = 0;
                            pos--;
                        } else if (text[pos] == 1) {
                            go = 0;
                            pos--;
                        } else {
                            FontGlyph *g;
                            pos += font_decode_char(text, pos, &code);
                            g = (FontGlyph *)((code << 3) + (s32)D_001D55C4_0038FD40);
                            if (g->w4 & 0x1F800000) {
                                f32 lead = (f32)(s32)(((g->w0 >> 25) + 2) & 0xFC) * q;
                                adv_k = (kern + (f32)(((g->w4 >> 29) + 2) & 0xFC)) * q + (f32)((g->w4 >> 23) & 0x3F) * scale;
                                adv = (f32)((g->w4 >> 23) & 0x3F) * scale;
                                if (first) first = 0;
                                else x -= lead;
                                if (pos != len && (font_decode_char(text, pos + 1, &ncode), ncode != 0)) {
                                    u32 e0 = g->w0;
                                    x += adv_k + kern;
                                    if (e0 & 0xFFF0) {
                                        FontKerningPair *k = (FontKerningPair *)((u8 *)font_current_kerning_us + ((e0 >> 2) & 0x3FFC));
                                        kern = (f32)kern_0038FD40(k, ncode);
                                        kern *= q;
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
                    if (font_colour_codes_enabled_us != 0 && (f32)w <= x) {
                        if (code >= 8) { if (code <= 15) style = code - 8; }
                    }
                    en[ln] = brk;
                    if ((s16)brk == st[ln]) {
                        if (x < (f32)w) en[ln] = pos;
                        else if ((s16)brk + 1 < pos) en[ln] = pos - 2;
                        else if ((s16)brk < pos) en[ln] = pos - 1;
                        else en[ln] = pos;
                    }
                    pos = en[ln];
                    if (text[pos] == 0x20 || text[pos] < 0x10) en[ln]--;
                    lines = next;
                    last_x = x;
                }
                pos++;
            }
            retry = 0;
            if (keep == 0 && lines >= 2) {
                if (squeezed == 0) {
                    f32 quarter = (f32)(w >> 2);
                    if (last_x < quarter) {
                        squeezed = lines;
                        retry = 1;
                        w = w - (w - (s32)last_x) / (lines + 1);
                    }
                } else if (squeezed < lines) {
                    retry = 1;
                    w = w_full;
                    keep = 1;
                }
            }
            if (retry == 0) break;
            if (text_box_layout_cache_mode_us == 2) break;
        } while (1);
    }
    if (text_box_layout_cache_mode_us != 0) {
        if (text_box_layout_cache_mode_us == 1) {
            s32 i;
            text_box_cached_line_count_us = lines;
            for (i = 0; i < lines && i < 12; i++) {
                D_U_001D9D08_0038FD40[i] = st[i];
                D_U_001D9D20_0038FD40[i] = en[i];
                D_U_001D9D38_0038FD40[i] = sty[i];
            }
        } else {
            s32 i;
            lines = text_box_cached_line_count_us;
            for (i = 0; i < lines && i < 12; i++) {
                st[i] = D_U_001D9D08_0038FD40[i];
                en[i] = D_U_001D9D20_0038FD40[i];
                sty[i] = D_U_001D9D38_0038FD40[i];
            }
        }
    }
    {
        s32 i, n, lw, y;
        o->hC = 0;
        y = o->hA;
        o->hE = lines * o->h10;
        if (o->fl & 2) y -= (s16)o->hE >> 1;
        for (i = 0; i < lines; i++, y += o->h10) {
            if (y + o->h10 < o->h0) continue;
            if (o->h2 < y) break;
            n = en[i] - st[i] + 1;
            if (len > 0 && len < n) n = len;
            lw = 0;
            if (text_box_layout_cache_mode_us != 2) lw = font_string_width(text + st[i], n, scale);
            if (text_box_layout_cache_mode_us != 0) {
                if (text_box_layout_cache_mode_us == 1) D_U_001D9D50_0038FD40[i] = lw;
                else lw = D_U_001D9D50_0038FD40[i];
            }
            if (o->hC < lw) o->hC = lw;
            if (!(o->fl & 4)) {
                f32 fx, fy;
                u8 save;
                font_text_colors_us[0] = (s32)color;
                fy = (f32)y;
                fx = (f32)o->h8;
                if (o->fl & 1) fx -= (f32)(lw >> 1);
                save = font_pixel_snap_enabled_us;
                if (o->fl & 8) {
                    fx += (f32)o->h14 * 0.0625f;
                    fy += (f32)o->h16 * 0.0625f;
                    font_pixel_snap_enabled_us = 0;
                }
                func_U_0038EB10_0038FD40(fx, fy, font_text_colors_us[sty[i]], text + st[i], n, scale, scale2, 0, (o->fl >> 5) & 1, flags64, (f32)o->h18, (f32)o->h1A);
                font_pixel_snap_enabled_us = save;
            }
            if (len > 0) {
                len -= n;
                if (len <= 0) break;
            }
        }
    }
    font_preserve_colours_us = 0;
    if (game_mode_us != 1 && !(o->fl & 0x10)) packet_set_scissor(0, D_001D4BC0_0038FD40 - 1, 0, D_001D4BC4_0038FD40 - 1);
    text_box_layout_cache_mode_us = 0;
}
/* localdecomp:end func_U_0038FD40 */
