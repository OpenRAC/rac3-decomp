#include "common.h"
#include "version.h"
#include "names/us/mp_core.h"
#include "structs/text_types.h"
#include "structs/mp_ui_types.h"

/* NTSC-U version of func_00282470 (src/mp_core/ui/text_box.c): `fitted` starts at 0 where PAL reads `mp_fit_text_box` (NTSC-U's `mp_draw_loading_tip_us` no longer sets that flag) */

extern void mp_layout_text_box_us(void *arg, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long arg6);

/* localdecomp:start func_U_002824B0 */
#ifdef VERSION_ASIA
__asm__(".extern text_box_keep_width, 4");
extern u8 text_box_keep_width;

extern s32 font_decode_char_us(u8 *p, s32 off, s32 *out);
extern s32 font_string_width_us(u8 *, s32, f32);
extern void font_draw_string_us(f32 x, f32 y, s32 a, s32 b, s32 c, f32 sx, f32 sy, s32 d, s32 e, f32 f, f32 g, unsigned long h);
extern void sound_volume_us(s32, s32, s32, s32);

extern s32 D_L39_002412A8;
extern s32 D_L39_00240480, D_L39_00240484, screen_center_x_mp_us, screen_center_y_mp_us;
__asm__(".extern D_L39_00240480, 16");
__asm__(".extern D_L39_00240484, 16");
__asm__(".extern screen_center_x_mp_us, 16");
__asm__(".extern screen_center_y_mp_us, 16");
extern s32 font_current_glyphs_mp_us;
__asm__(".extern font_current_glyphs_mp_us, 16");
extern u8 *font_current_kerning_mp_us;
__asm__(".extern font_current_kerning_mp_us, 16");
extern s32 font_window_cached_line_count_us;
extern s16 font_window_cached_line_starts_us[] __attribute__((section(".sdata")));
__asm__(".extern font_window_cached_line_starts_us, 24");
extern s16 D_L39_0024BBC0_002824B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024BBC0_002824B0, 24");
extern s16 font_window_cached_line_colors_us[] __attribute__((section(".sdata")));
__asm__(".extern font_window_cached_line_colors_us, 24");
extern s16 font_window_cached_line_widths_us[] __attribute__((section(".sdata")));
__asm__(".extern font_window_cached_line_widths_us, 24");
extern u8 D_001D7118_sda_002824B0;
__asm__(".extern D_001D7118_sda_002824B0, 1");
extern u8 D_001D7119_sda_002824B0;
__asm__(".extern D_001D7119_sda_002824B0, 1");
extern u8 D_001D711A_sda_002824B0;
__asm__(".extern D_001D711A_sda_002824B0, 1");
extern s32 D_001D7120_sda_002824B0[] __attribute__((section(".sdata")));
__asm__(".extern D_001D7120_sda_002824B0, 4");
extern s32 D_001D7140_sda_002824B0;
__asm__(".extern D_001D7140_sda_002824B0, 4");

void mp_layout_text_box_us(void *box, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long scale) {
    FontPrintWindow *s = box;
    u8 *str = text;
    s16 starts[504];
    s16 ends[504];
    s16 colors[504];
    s32 idx;
    s32 idx2;
    f32 q;
    f32 kern;
    s32 width;
    s32 fitted;
    s32 tried;
    s32 width0;
    s32 nlines;
    s32 col;
    f32 lastx;
    s32 done;
    s32 first = 1;
    s32 k;
    s32 j;
    s32 m;
    s32 y;

    q = sx * 0.25f;
    kern = 0.0f;
    idx = 0;
    if (D_L39_002412A8 != 1 && !(s->flags & 0x10)) {
        s32 a = (s32)((f32)screen_center_x_mp_us - (f32)D_L39_00240480 * 0.5f);
        s32 b = (s32)((f32)screen_center_y_mp_us - (f32)D_L39_00240484 * 0.5f);
        sound_volume_us(s->left + a, s->right - 1 + a, s->top + b, s->bottom - 1 + b);
    }
    D_001D7119_sda_002824B0 = 1;
    if ((u8)(s->flags ^ 1) & 1) {
        width = s->right - s->x;
    } else {
        s32 r = s->right - s->x;
        s32 l = s->x - s->left;
        if (r < l) l = r;
        width = l * 2;
    }
    nlines = 0;
    col = 0;
    fitted = ASIA_OR(text_box_keep_width, 0);
    tried = 0;
    width0 = width;
    lastx = 0.0f;
    while (D_001D7140_sda_002824B0 != 2) {
        s32 ok;
        s32 i;
        nlines = 0;
        ok = 1;
        first = 1;
        for (i = 0; ok && i != len; i++) {
            if (str[i] == 0) {
                ok = 0;
            } else if (nlines >= 499) {
                ok = 0;
            } else {
                f32 x;
                s32 brk;
                s32 cont;
                s32 next;
                starts[nlines] = i;
                next = nlines + 1;
                colors[nlines] = col;
                x = 0.0f;
                brk = i;
                cont = 1;
                while (x < (f32)width) {
                    u8 c;
#ifdef VERSION_KR
                    if (str[i] == ' ' || str[i] < 0x10) {
                        brk = i;
                        first = 1;
                    }
#else
                    if (str[i] == ' ' || str[i] < 0x10) brk = i;
#endif
                    if (D_001D711A_sda_002824B0 != 0 && (u8)(str[i] - 8) < 8) col = str[i] - 8;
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
                        i += font_decode_char_us(str, i, &idx);
                        e = (FontGlyph *)(idx * 8 + font_current_glyphs_mp_us);
                        if (e->metrics & 0x1F800000) {
                            f32 b = (f32)(s32)(((e->page_and_kerning >> 25) + 2) & 0xFC) * q;
                            f32 adv = (kern + (f32)(((e->metrics >> 29) + 2) & 0xFC)) * q + (f32)((e->metrics >> 23) & 0x3F) * sx;
                            f32 w = (f32)((e->metrics >> 23) & 0x3F) * sx;
                            if (first) {
                                first = 0;
                            } else {
                                x -= b;
                            }
                            if (i != len) {
                                font_decode_char_us(str, i + 1, &idx2);
                                nx = idx2;
                                if (nx != 0) {
                                    x += adv + kern;
                                    if (e->page_and_kerning & 0xFFF0) {
                                        FontKerningPair *kp = (FontKerningPair *)(font_current_kerning_mp_us + ((e->page_and_kerning >> 2) & 0x3FFC));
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
                                        kern = kern * q;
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
                if (D_001D711A_sda_002824B0 != 0 && (f32)width <= x) {
                    if (idx >= 8) {
                        if (idx <= 15) col = idx - 8;
                    }
                }
                ends[nlines] = brk;
                if (ends[nlines] == starts[nlines]) {
                    if (x < (f32)width) {
                        ends[nlines] = i;
                    } else if (ends[nlines] + 1 < i) {
                        ends[nlines] = i - 2;
                    } else if (ends[nlines] < i) {
                        ends[nlines] = i - 1;
                    } else {
                        ends[nlines] = i;
                    }
                }
                i = ends[nlines];
                if (str[i] == ' ' || str[i] < 0x10) ends[nlines]--;
                nlines = next;
                lastx = x;
            }
        }
        done = 0;
        if (fitted == 0 && nlines >= 2) {
            if (tried == 0) {
                if (lastx < (f32)(width >> 2)) {
                    tried = nlines;
                    done = 1;
                    width -= (width - (s32)lastx) / (nlines + 1);
                }
            } else if (tried < nlines) {
                done = 1;
                width = width0;
                fitted = 1;
            }
        }
        if (!done) break;
    }
    if (D_001D7140_sda_002824B0 != 0) {
        if (D_001D7140_sda_002824B0 == 1) {
            font_window_cached_line_count_us = nlines;
            for (j = 0; j < nlines && j < 12; j++) {
                font_window_cached_line_starts_us[j] = starts[j];
                D_L39_0024BBC0_002824B0[j] = ends[j];
                font_window_cached_line_colors_us[j] = colors[j];
            }
        } else {
            nlines = font_window_cached_line_count_us;
            for (m = 0; m < nlines && m < 12; m++) {
                starts[m] = font_window_cached_line_starts_us[m];
                ends[m] = D_L39_0024BBC0_002824B0[m];
                colors[m] = font_window_cached_line_colors_us[m];
            }
        }
    }
    s->maxw = 0;
    s->height = nlines * s->lineh;
    y = s->y;
    if (s->flags & 2) y -= s->height >> 1;
    for (k = 0; k < nlines; k++, y += s->lineh) {
        s32 n;
        s32 w;
        if (y + s->lineh < s->top) continue;
        if (s->bottom < y) break;
        n = ends[k] - starts[k] + 1;
        if (len > 0 && len < n) n = len;
        w = 0;
        if (D_001D7140_sda_002824B0 != 2) w = font_string_width_us(str + starts[k], n, sx);
        if (D_001D7140_sda_002824B0 != 0) {
            if (D_001D7140_sda_002824B0 == 1) {
                font_window_cached_line_widths_us[k] = w;
            } else {
                w = font_window_cached_line_widths_us[k];
            }
        }
        if (s->maxw < w) s->maxw = w;
        if (!(s->flags & 4)) {
            f32 fx;
            f32 fy;
            u16 fl;
            u8 saved;
            D_001D7120_sda_002824B0[0] = color;
            fy = (f32)y;
            fl = s->flags;
            fx = (f32)s->x;
            if (fl & 1) fx -= (f32)(w >> 1);
            saved = D_001D7118_sda_002824B0;
            if (fl & 8) {
                fx += (f32)s->dx * 0.0625f;
                fy += (f32)s->dy * 0.0625f;
                D_001D7118_sda_002824B0 = 0;
            }
            font_draw_string_us(fx, fy, D_001D7120_sda_002824B0[colors[k]], (s32)(str + starts[k]), n, sx, sy, 0, (s->flags >> 5) & 1,
                          (f32)s->unk_18, (f32)s->unk_1A, scale);
            D_001D7118_sda_002824B0 = saved;
        }
        if (len > 0) {
            len -= n;
            if (len <= 0) break;
        }
    }
    D_001D7119_sda_002824B0 = 0;
    if (D_L39_002412A8 != 1 && !(s->flags & 0x10)) {
        sound_volume_us(0, D_L39_00240480 - 1, 0, D_L39_00240484 - 1);
    }
    D_001D7140_sda_002824B0 = 0;
}
#else

extern s32 func_U_00280D30(u8 *p, s32 off, s32 *out);
extern s32 func_U_00280FE0(u8 *, s32, f32);
extern void func_U_00281280(f32 x, f32 y, s32 a, s32 b, s32 c, f32 sx, f32 sy, s32 d, s32 e, f32 f, f32 g, unsigned long h);
extern void func_U_002991F8(s32, s32, s32, s32);

extern s32 D_U_002412A8;
extern s32 mp_screen_width_us, mp_screen_height_us, D_U_00240488, D_U_0024048C;
__asm__(".extern D_U_00240480, 16");
__asm__(".extern D_U_00240484, 16");
__asm__(".extern D_U_00240488, 16");
__asm__(".extern D_U_0024048C, 16");
extern s32 D_U_002415CC;
__asm__(".extern D_U_002415CC, 16");
extern u8 *D_U_002415D0;
__asm__(".extern D_U_002415D0, 16");
extern s32 D_U_00244420;
extern s16 D_U_00244428[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244428, 24");
extern s16 D_U_00244440[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244440, 24");
extern s16 D_U_00244458[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244458, 24");
extern s16 D_U_00244470[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244470, 24");
extern u8 D_U_00241E70;
__asm__(".extern D_U_00241E70, 1");
extern u8 D_U_00241E71;
__asm__(".extern D_U_00241E71, 1");
extern u8 D_U_00241E72;
__asm__(".extern D_U_00241E72, 1");
extern s32 D_U_00241E78[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00241E78, 4");
extern s32 D_U_00241E98;
__asm__(".extern D_U_00241E98, 4");

/* Record the fitted size and draw visible lines with the text and shadow colours unless measuring
   only. */
void mp_layout_text_box_us(void *text_box, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long arg6) {
    FontPrintWindow *s = text_box;
    u8 *str = text;
    s16 starts[504];
    s16 ends[504];
    s16 colors[504];
    s32 idx;
    s32 idx2;
    f32 q;
    f32 kern;
    s32 width;
    s32 fitted;
    s32 tried;
    s32 width0;
    s32 nlines;
    s32 col;
    f32 lastx;
    s32 done;
    s32 first = 1;
    s32 k;
    s32 j;
    s32 m;
    s32 y;

    q = sx * 0.25f;
    kern = 0.0f;
    idx = 0;
    if (D_U_002412A8 != 1 && !(s->flags & 0x10)) {
        s32 a = (s32)((f32)D_U_00240488 - (f32)mp_screen_width_us * 0.5f);
        s32 b = (s32)((f32)D_U_0024048C - (f32)mp_screen_height_us * 0.5f);
        func_U_002991F8(s->left + a, s->right - 1 + a, s->top + b, s->bottom - 1 + b);
    }
    D_U_00241E71 = 1;
    if ((u8)(s->flags ^ 1) & 1) {
        width = s->right - s->x;
    } else {
        s32 r = s->right - s->x;
        s32 l = s->x - s->left;
        if (r < l) l = r;
        width = l * 2;
    }
    nlines = 0;
    col = 0;
    fitted = 0;
    tried = 0;
    width0 = width;
    lastx = 0.0f;
    while (D_U_00241E98 != 2) {
        s32 ok;
        s32 i;
        nlines = 0;
        ok = 1;
        first = 1;
        for (i = 0; ok && i != len; i++) {
            if (str[i] == 0) {
                ok = 0;
            } else if (nlines >= 499) {
                ok = 0;
            } else {
                f32 x;
                s32 brk;
                s32 cont;
                s32 next;
                starts[nlines] = i;
                next = nlines + 1;
                colors[nlines] = col;
                x = 0.0f;
                brk = i;
                cont = 1;
                while (x < (f32)width) {
                    u8 c;
#ifdef VERSION_KR
                    if (str[i] == ' ' || str[i] < 0x10) {
                        brk = i;
                        first = 1;
                    }
#else
                    if (str[i] == ' ' || str[i] < 0x10) brk = i;
#endif
                    if (D_U_00241E72 != 0 && (u8)(str[i] - 8) < 8) col = str[i] - 8;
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
                        i += func_U_00280D30(str, i, &idx);
                        e = (FontGlyph *)(idx * 8 + D_U_002415CC);
                        if (e->metrics & 0x1F800000) {
                            f32 b = (f32)(s32)(((e->page_and_kerning >> 25) + 2) & 0xFC) * q;
                            f32 adv = (kern + (f32)(((e->metrics >> 29) + 2) & 0xFC)) * q + (f32)((e->metrics >> 23) & 0x3F) * sx;
                            f32 w = (f32)((e->metrics >> 23) & 0x3F) * sx;
                            if (first) {
                                first = 0;
                            } else {
                                x -= b;
                            }
                            if (i != len) {
                                func_U_00280D30(str, i + 1, &idx2);
                                nx = idx2;
                                if (nx != 0) {
                                    x += adv + kern;
                                    if (e->page_and_kerning & 0xFFF0) {
                                        FontKerningPair *kp = (FontKerningPair *)(D_U_002415D0 + ((e->page_and_kerning >> 2) & 0x3FFC));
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
                                        kern = kern * q;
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
                if (D_U_00241E72 != 0 && (f32)width <= x) {
                    if (idx >= 8) {
                        if (idx <= 15) col = idx - 8;
                    }
                }
                ends[nlines] = brk;
                if (ends[nlines] == starts[nlines]) {
                    if (x < (f32)width) {
                        ends[nlines] = i;
                    } else if (ends[nlines] + 1 < i) {
                        ends[nlines] = i - 2;
                    } else if (ends[nlines] < i) {
                        ends[nlines] = i - 1;
                    } else {
                        ends[nlines] = i;
                    }
                }
                i = ends[nlines];
                if (str[i] == ' ' || str[i] < 0x10) ends[nlines]--;
                nlines = next;
                lastx = x;
            }
        }
        done = 0;
        if (fitted == 0 && nlines >= 2) {
            if (tried == 0) {
                if (lastx < (f32)(width >> 2)) {
                    tried = nlines;
                    done = 1;
                    width -= (width - (s32)lastx) / (nlines + 1);
                }
            } else if (tried < nlines) {
                done = 1;
                width = width0;
                fitted = 1;
            }
        }
        if (!done) break;
    }
    if (D_U_00241E98 != 0) {
        if (D_U_00241E98 == 1) {
            D_U_00244420 = nlines;
            for (j = 0; j < nlines && j < 12; j++) {
                D_U_00244428[j] = starts[j];
                D_U_00244440[j] = ends[j];
                D_U_00244458[j] = colors[j];
            }
        } else {
            nlines = D_U_00244420;
            for (m = 0; m < nlines && m < 12; m++) {
                starts[m] = D_U_00244428[m];
                ends[m] = D_U_00244440[m];
                colors[m] = D_U_00244458[m];
            }
        }
    }
    s->maxw = 0;
    s->height = nlines * s->lineh;
    y = s->y;
    if (s->flags & 2) y -= s->height >> 1;
    for (k = 0; k < nlines; k++, y += s->lineh) {
        s32 n;
        s32 w;
        if (y + s->lineh < s->top) continue;
        if (s->bottom < y) break;
        n = ends[k] - starts[k] + 1;
        if (len > 0 && len < n) n = len;
        w = 0;
        if (D_U_00241E98 != 2) w = func_U_00280FE0(str + starts[k], n, sx);
        if (D_U_00241E98 != 0) {
            if (D_U_00241E98 == 1) {
                D_U_00244470[k] = w;
            } else {
                w = D_U_00244470[k];
            }
        }
        if (s->maxw < w) s->maxw = w;
        if (!(s->flags & 4)) {
            f32 fx;
            f32 fy;
            u16 fl;
            u8 saved;
            D_U_00241E78[0] = color;
            fy = (f32)y;
            fl = s->flags;
            fx = (f32)s->x;
            if (fl & 1) fx -= (f32)(w >> 1);
            saved = D_U_00241E70;
            if (fl & 8) {
                fx += (f32)s->dx * 0.0625f;
                fy += (f32)s->dy * 0.0625f;
                D_U_00241E70 = 0;
            }
            func_U_00281280(fx, fy, D_U_00241E78[colors[k]], (s32)(str + starts[k]), n, sx, sy, 0, (s->flags >> 5) & 1,
                          (f32)s->unk_18, (f32)s->unk_1A, arg6);
            D_U_00241E70 = saved;
        }
        if (len > 0) {
            len -= n;
            if (len <= 0) break;
        }
    }
    D_U_00241E71 = 0;
    if (D_U_002412A8 != 1 && !(s->flags & 0x10)) {
        func_U_002991F8(0, mp_screen_width_us - 1, 0, mp_screen_height_us - 1);
    }
    D_U_00241E98 = 0;
}
#endif
/* localdecomp:end func_U_002824B0 */
