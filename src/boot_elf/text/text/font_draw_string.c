#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern u8 D_001D5B42;
typedef struct { u32 w0; u32 w4; } E_389D18;
typedef struct { s16 ch; s8 adj; u8 end; } K_389D18;
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038EBC8 */
__asm__(".extern D_001D5B40, 1");
__asm__(".extern D_001D5B41, 1");
__asm__(".extern D_001D5B48, 8");
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001DA050, 4");
extern u8 D_001D5B40;
extern u8 D_001D5B41;
extern s32 D_001D5B48[2];
extern s32 *D_001D5B38;
extern s32 *D_001D5B3C;
extern u8 *D_001DA050;
typedef struct { s16 w, h; } FD_0038EBC8;
typedef struct { u8 pad[0x10]; u8 pg[16][2]; u8 pad2[0x10]; u8 fmt[16]; FD_0038EBC8 dim[16]; } T_0038EBC8;
extern T_0038EBC8 *D_001D55C0;
extern E_389D18 *D_001D55C4;
extern u8 *D_001D55C8;
extern void func_0038E2B0(void);
extern s32 func_0038E7A8(u8 *str, s32 len, f32 scale);
extern s32 func_0038E928(u8 *str, s32 len, f32 scale);
extern void func_003A97F8(s32, unsigned long);
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern unsigned long func_0038A0E0(s32, s32, s32, s32, s32);
extern u8 *D_001DA050_0038EBC8;
__asm__(".extern D_001DA050_0038EBC8, 16");
typedef unsigned int U128_0038EBC8 __attribute__((mode(TI)));
extern U128_0038EBC8 D_001D77D0;
extern s32 func_0038BA50(s32, s32, s32, s32, long, long, s32, f32, f32, f32, f32);
extern s32 func_0038BE10(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, long, long, long, s32);

/* Draws up to len bytes of a string with the current font. align picks the anchor at (x, y): 0
   top left, 1 center x, 2 right, 3 center y, 4 both centers, 5 right and center y, 6 bottom, 7
   center x and bottom, 8 bottom right. Bytes 8 to 15 switch color; with shadow set, non-symbol
   glyphs get a shadow at the given offset and color. */
void func_0038EBC8(f32 x, f32 y, f32 scale_x, f32 scale_y, unsigned long color, u8 *str, s32 len, s32 align, s32 shadow,
                   unsigned long shadow_color, f32 shadow_dx, f32 shadow_dy) {
    s32 code;
    s32 next_code;
    s32 i;
    s32 more;
    s32 first_glyph;
    s32 page;
    s32 quad_count;
    s32 snap;
    s32 current_color;
    s32 w;
    s32 h;
    unsigned long tex0;
    f32 quarter_x;
    f32 quarter_y;
    f32 kern;
    f32 advance;
    u8 *packet_start;
    E_389D18 *glyph;

    quarter_x = scale_x * 0.25f;
    quarter_y = scale_y * 0.25f;
    current_color = color;
    snap = 0;
    more = 1;
    first_glyph = 1;
    kern = 0.0f;
    page = -1;
    tex0 = 0;
    if (scale_x == 1.0f && scale_y == 1.0f && D_001D5B40) {
        snap = 1;
    }
    func_0038E2B0();
    func_003A97F8(0x47, 0x33001);
    if (D_001D5B41 == 0) {
        D_001D5B48[0] = color;
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(func_0038E928(str, len, scale_x) >> 1);
        break;
    case 2:
        x -= (f32)func_0038E928(str, len, scale_x);
        break;
    case 3:
        y -= (f32)(func_0038E7A8(str, len, scale_y) >> 1);
        break;
    case 4:
        w = func_0038E928(str, len, scale_x);
        h = func_0038E7A8(str, len, scale_y);
        x -= (f32)(w >> 1);
        y -= (f32)(h >> 1);
        break;
    case 5:
        w = func_0038E928(str, len, scale_x);
        h = func_0038E7A8(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)(h >> 1);
        break;
    case 6:
        y -= (f32)func_0038E7A8(str, len, scale_y);
        break;
    case 7:
        w = func_0038E928(str, len, scale_x);
        h = func_0038E7A8(str, len, scale_y);
        y -= (f32)h;
        x -= (f32)(w >> 1);
        break;
    case 8:
        w = func_0038E928(str, len, scale_x);
        h = func_0038E7A8(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)h;
        break;
    }
    packet_start = D_001DA050_0038EBC8;
    quad_count = 0;
    D_001DA050 = packet_start + 0x20;
    for (i = 0; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else if (str[i] >= 8 && str[i] < 16) {
            if (D_001D5B42) {
                current_color = (color & 0xFF000000) | (D_001D5B48[str[i] - 8] & 0xFFFFFF);
            }
        } else if (str[i] == 0x20) {
            x += (f32)(((D_001D55C4[0x20].w4 >> 29) + 2) & 0xFC) * quarter_x
                + (f32)((D_001D55C4[0x20].w4 >> 23) & 0x3F) * scale_x;
            kern = 0.0f;
        } else {
            f32 b;
            f32 glyph_width;
            f32 glyph_height;
            f32 y_offset;
            s32 t;
            s32 r;
            i += func_0038E488(str, i, &code);
            glyph = &D_001D55C4[code];
            if (glyph->w4 & 0x1F800000) {
                /* Codes below 0x20 are drawn untinted (gray 0xC0), keeping only the text alpha,
                   probably because they are icons. */
                if (code < 0x20) {
                    s32 a = (u32)current_color >> 24;
                    if (a >= 0x41) {
                        color = 0x80C0C0C0;
                    } else if (a > 0x20) {
                        a = (a - 0x20) * 3 + 0x20;
                        color = (a << 24) | 0xC0C0C0;
                    } else {
                        color = (current_color & 0xFF000000) | 0xC0C0C0;
                    }
                } else {
                    color = current_color;
                }
                if (((u16)glyph->w0 & 0xF) != page) {
                    T_0038EBC8 *font;
                    s32 tex_index;
                    s32 clut_index;
                    page = (u16)glyph->w0 & 0xF;
                    font = D_001D55C0;
                    tex_index = font->pg[page][0];
                    clut_index = font->pg[page][1];
                    tex0 = func_0038A0E0(D_001D5B38[tex_index], D_001D5B3C[clut_index], font->dim[tex_index].w, font->dim[tex_index].h,
                                        font->fmt[tex_index] == 0x14 ? 0x14 : 0x13);
                }
                glyph_width = (f32)((glyph->w4 >> 23) & 0x3F) * scale_x;
                glyph_height = (f32)((glyph->w4 >> 17) & 0x3F) * scale_y;
                b = (f32)(s32)(((glyph->w0 >> 25) + 2) & 0xFC) * quarter_x;
                advance = (kern + (f32)(((glyph->w4 >> 29) + 2) & 0xFC)) * quarter_x + (f32)((glyph->w4 >> 23) & 0x3F) * scale_x;
                t = glyph->w4 >> 9;
                t &= 0xFF;
                if (t < 0x80) {
                    y_offset = (f32)t * quarter_y;
                } else {
                    y_offset = ((f32)t - 256.0f) * quarter_y;
                }
                if (first_glyph == 0) {
                    x -= b;
                } else {
                    first_glyph = 0;
                }
                if (code >= 0x21 && shadow) {
                    r = func_0038BE10(x + kern, y + y_offset, glyph_width, glyph_height, shadow_dx, shadow_dy, (glyph->w0 >> 16) & 0x1FF, glyph->w4 & 0x1FF,
                                      (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F, color, shadow_color, tex0, snap);
                    if (r) {
                        quad_count += 2;
                    }
                } else {
                    r = func_0038BA50((glyph->w0 >> 16) & 0x1FF, glyph->w4 & 0x1FF, (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F,
                                      color, tex0, snap, x + kern, y + y_offset,
                                      glyph_width, glyph_height);
                    if (r) {
                        quad_count += 1;
                    }
                }
                x += advance;
                kern = 0.0f;
                if ((glyph->w0 & 0xFFF0) && i != len) {
                    func_0038E488(str, i + 1, &next_code);
                    if (next_code != 0) {
                        K_389D18 *k = (K_389D18 *)(D_001D55C8 + ((glyph->w0 >> 2) & 0x3FFC));
                        if (k != 0) {
                            s32 j;
                            for (j = 0; k[j].end == 0; j++) {
                                if (k[j].ch == next_code) { r = k[j].adj; goto done; }
                            }
                        }
                        r = 0;
                    done:
                        kern = (f32)r;
                        kern = kern * quarter_x;
                    }
                }
            }
        }
    }
    if (quad_count != 0) {
        u32 n = quad_count * 6 + 1;
        ((u32 *)packet_start)[1] = 0;
        ((u32 *)packet_start)[2] = 0;
        ((u32 *)packet_start)[0] = n | 0x10000000;
        ((u32 *)packet_start)[3] = n | 0x50000000;
        *(U128_0038EBC8 *)(packet_start + 0x10) = D_001D77D0;
        ((u32 *)packet_start)[4] = quad_count | 0x8000;
        func_003A97F8(8, 5);
    } else {
        D_001DA050_0038EBC8 -= 0x20;
    }
}
/* localdecomp:end func_0038EBC8 */

/* localdecomp:start func_0038F458 */
typedef struct { s32 c[4]; } C4_0038F458;
typedef int Q_0038F458 __attribute__((mode(TI)));
extern u8 *D_001DA050_0038F458;
__asm__(".extern D_001DA050_0038F458, 16");
extern u8 D_001D77E0[];
extern s32 func_0038BC30(f32, f32, f32, f32, s32, s32, s32, s32, void *, unsigned long, s32);

/* Like func_0038EBC8, but with a separate color for each of the four glyph corners. The colors
   array is used as scratch and is overwritten as the string is drawn. */
void func_0038F458(unsigned long *colors, u8 *str, s32 len, s32 align, s32 shadow, unsigned long shadow_color,
                   f32 x, f32 y, f32 scale, f32 scale_y, f32 shadow_dx, f32 shadow_dy) {
    C4_0038F458 current_colors;
    C4_0038F458 base_colors;
    unsigned long shadow_colors[4];
    s32 code;
    s32 next_code;
    s32 more;
    s32 first_glyph;
    s32 page;
    unsigned long tex0;
    s32 snap;
    s32 w, h;
    s32 i;
    s32 quad_count;
    u8 *packet_start;
    E_389D18 *glyph;
    f32 quarter_x, quarter_y;
    f32 kern;
    f32 glyph_width, glyph_height, advance, bearing, y_offset, draw_x, draw_y;

    snap = 0;
    quarter_x = scale * 0.25f;
    quarter_y = scale_y * 0.25f;
    base_colors.c[0] = colors[0];
    base_colors.c[1] = colors[1];
    base_colors.c[2] = colors[2];
    base_colors.c[3] = colors[3];
    current_colors = base_colors;
    more = 1;
    first_glyph = 1;
    kern = 0.0f;
    page = -1;
    tex0 = 0;
    shadow_colors[0] = shadow_color;
    shadow_colors[1] = shadow_color;
    shadow_colors[2] = shadow_color;
    shadow_colors[3] = shadow_color;
    if (scale == 1.0f && scale_y == 1.0f) {
        if (D_001D5B40 != 0) {
            snap = 1;
        } else {
            snap = 0;
        }
    }
    func_0038E2B0();
    func_003A97F8(0x47, 0x33001);
    if (D_001D5B41 == 0) {
        D_001D5B48[0] = colors[0];
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(func_0038E928(str, len, scale) >> 1);
        break;
    case 2:
        x -= (f32)func_0038E928(str, len, scale);
        break;
    case 3:
        y -= (f32)(func_0038E7A8(str, len, scale_y) >> 1);
        break;
    case 4:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale_y);
        x -= (f32)(w >> 1);
        y -= (f32)(h >> 1);
        break;
    case 5:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)(h >> 1);
        break;
    case 6:
        y -= (f32)func_0038E7A8(str, len, scale_y);
        break;
    case 7:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale_y);
        y -= (f32)h;
        x -= (f32)(w >> 1);
        break;
    case 8:
        w = func_0038E928(str, len, scale);
        h = func_0038E7A8(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)h;
        break;
    }
    packet_start = D_001DA050_0038F458;
    quad_count = 0;
    D_001DA050 = packet_start + 0x20;
    for (i = 0; more && i != len; i++) {

        if (str[i] == 0) {
            more = 0;
        } else if (str[i] >= 8 && str[i] <= 15) {
            if (D_001D5B42 != 0) {
                s32 k;

                for (k = 0; k < 4; k++) {
                    current_colors.c[k] = (s32)(colors[k] & 0xFF000000) | (D_001D5B48[str[i] - 8] & 0xFFFFFF);
                }
            }
        } else if (str[i] == 0x20) {
            x += (f32)(((D_001D55C4[0x20].w4 >> 29) + 2) & 0xFC) * quarter_x +
                 (f32)((D_001D55C4[0x20].w4 >> 23) & 0x3F) * scale;
            kern = 0.0f;
        } else {
            i += func_0038E488(str, i, &code);
            glyph = &D_001D55C4[code];
            if (glyph->w4 & 0x1F800000) {
                s32 k;

                if (code < 0x20) {
                    s32 k;

                    for (k = 0; k < 4; k++) {
                        s32 a = (u32)current_colors.c[k] >> 24;

                        if (a >= 0x41) {
                            colors[k] = 0x80C0C0C0;
                        } else if (a >= 0x21) {
                            a = (a - 0x20) * 3 + 0x20;
                            colors[k] = (s32)((a << 24) | 0xC0C0C0);
                        } else {
                            colors[k] = (u32)((current_colors.c[k] & 0xFF000000) | 0xC0C0C0);
                        }
                    }
                } else {
                    s32 k;

                    for (k = 0; k < 4; k++) {
                        colors[k] = current_colors.c[k];
                    }
                }
                if ((*(u16 *)glyph & 0xF) != page) {
                    T_0038EBC8 *font = D_001D55C0;
                    s32 a, b;

                    page = *(u16 *)glyph & 0xF;
                    a = font->pg[page][0];
                    b = font->pg[page][1];
                    tex0 = func_0038A0E0(D_001D5B38[a], D_001D5B3C[b], font->dim[a].w, font->dim[a].h,
                                        font->fmt[a] == 0x14 ? 0x14 : 0x13);
                }
                glyph_width = (f32)((glyph->w4 >> 23) & 0x3F) * scale;
                glyph_height = (f32)((glyph->w4 >> 17) & 0x3F) * scale_y;
                bearing = (f32)(s32)(((glyph->w0 >> 25) + 2) & 0xFC) * quarter_x;
                advance = (kern + (f32)(((glyph->w4 >> 29) + 2) & 0xFC)) * quarter_x + (f32)((glyph->w4 >> 23) & 0x3F) * scale;
                {
                    s32 yo = glyph->w4 >> 9;

                    yo &= 0xFF;

                    if (yo < 0x80) {
                        y_offset = (f32)yo * quarter_y;
                    } else {
                        y_offset = ((f32)yo - 256.0f) * quarter_y;
                    }
                }
                if (first_glyph == 0) {
                    x -= bearing;
                } else {
                    first_glyph = 0;
                }
                draw_x = x + kern;
                draw_y = y + y_offset;
                if (code >= 0x21 && shadow != 0) {
                    if (func_0038BC30(draw_x + shadow_dx, draw_y + shadow_dy, glyph_width, glyph_height, ((u16 *)glyph)[1] & 0x1FF, glyph->w4 & 0x1FF, (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F, shadow_colors, tex0, snap)) {
                        quad_count++;
                    }
                }
                x += advance;
                if (func_0038BC30(draw_x, draw_y, glyph_width, glyph_height, ((u16 *)glyph)[1] & 0x1FF, glyph->w4 & 0x1FF, (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F, colors, tex0, snap)) {
                    quad_count++;
                }
                kern = 0.0f;
                if ((glyph->w0 & 0xFFF0) && i != len) {
                    func_0038E488(str, i + 1, &next_code);
                    if (next_code != 0) {
                        K_389D18 *kk = (K_389D18 *)(D_001D55C8 + ((glyph->w0 >> 2) & 0x3FFC));
                        s32 r;

                        if (kk != 0) {
                            s32 j;
                            for (j = 0; kk[j].end == 0; j++) {
                                if (kk[j].ch == next_code) {
                                    r = kk[j].adj;
                                    goto done;
                                }
                            }
                        }
                        r = 0;
                    done:
                        kern = (f32)r;
                        kern = kern * quarter_x;
                    }
                }
            }
        }
    }
    if (quad_count != 0) {
        *(u32 *)(packet_start + 0x0) = (quad_count * 8 + 1) | 0x10000000;
        *(u32 *)(packet_start + 0x4) = 0;
        *(u32 *)(packet_start + 0x8) = 0;
        *(u32 *)(packet_start + 0xC) = (quad_count * 8 + 1) | 0x50000000;
        *(Q_0038F458 *)(packet_start + 0x10) = *(Q_0038F458 *)D_001D77E0;
        *(u32 *)(packet_start + 0x10) = quad_count | 0x8000;
        func_003A97F8(8, 5);
    } else {
        D_001DA050_0038F458 -= 0x20;
    }
}
/* localdecomp:end func_0038F458 */

/* localdecomp:start func_0038FDC0 */
/* Initializes a text box: top, bottom, left and right bounds, anchor point, line height and
   flags, with the measured size and offsets cleared. */
void func_0038FDC0(s16 *text_box, s32 top, s32 bottom, s32 left, s32 right, s32 anchor_x, s32 anchor_y, s32 line_height, s32 flags) {
    text_box[0] = top;
    text_box[1] = bottom;
    text_box[2] = left;
    text_box[3] = right;
    text_box[4] = anchor_x;
    text_box[5] = anchor_y;
    text_box[8] = line_height;
    text_box[9] = flags;
    text_box[6] = 0;
    text_box[7] = 0;
    text_box[10] = 0;
    text_box[11] = 0;
}
/* localdecomp:end func_0038FDC0 */
