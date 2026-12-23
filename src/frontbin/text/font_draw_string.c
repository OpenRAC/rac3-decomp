#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_draw_string.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern u8 font_colour_codes_enabled;
typedef struct { u32 w0; u32 w4; } FontGlyph;
typedef struct { s16 ch; s8 adj; u8 end; } FontKerningPair;
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E7E8 */
__asm__(".extern D_001D5B40, 1");
__asm__(".extern D_001D5B41, 1");
__asm__(".extern D_001D5B48, 8");
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001DA050, 4");
extern u8 font_pixel_snap_enabled;
extern u8 font_preserve_colours;
extern s32 font_text_colors[2];
extern s32 *font_active_pages;
extern s32 *font_active_palettes;
extern u8 *front_dma_cursor;
typedef struct { s16 w, h; } FontPageDim;
typedef struct { u8 pad[0x10]; u8 pg[16][2]; u8 pad2[0x10]; u8 fmt[16]; FontPageDim dim[16]; } FontHeaderPages;
extern FontHeaderPages *font_current_header;
extern FontGlyph *current_font_tables;
extern u8 *font_current_kerning;
extern void font_textures_upload(void);
extern s32 font_string_height(u8 *str, s32 len, f32 scale);
extern s32 font_string_width(u8 *str, s32 len, f32 scale);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern unsigned long make_tex0(s32, s32, s32, s32, s32);
extern u8 *front_dma_cursor_0038E7E8;
__asm__(".extern D_001DA050_0038E7E8, 16");
typedef unsigned int U128_0038E7E8 __attribute__((mode(TI)));
extern U128_0038E7E8 font_quad_giftag;
extern s32 draw_font_sprite(s32, s32, s32, s32, long, long, s32, f32, f32, f32, f32);
extern s32 draw_font_sprite_shadowed(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, long, long, long, s32);

/* Draws up to len characters of str at (x, y) with scales sx and sy. align picks the anchor
   point: 0 top left, 1 top center, 2 top right, 3 middle left, 4 center, 5 middle right, 6
   bottom left, 7 bottom center, 8 bottom right. With shadow set, characters from code 0x21 get a
   drop shadow in color extra, offset by (fa, fb). Codes below 0x20 are drawn untinted with the
   text's opacity. */
void font_draw_string(f32 x, f32 y, f32 scale_x, f32 scale_y, unsigned long color, u8 *str, s32 len, s32 align, s32 shadow,
                   unsigned long shadow_color, f32 shadow_dx, f32 shadow_dy) {
    s32 code;
    s32 next_code;
    s32 i;
    s32 more;
    s32 first;
    s32 page;
    s32 sprites;
    s32 snap;
    s32 current_color;
    s32 w;
    s32 h;
    unsigned long tex;
    f32 quarter_scale_x;
    f32 quarter_scale_y;
    f32 kern;
    f32 advance;
    u8 *packet;
    FontGlyph *glyph;

    quarter_scale_x = scale_x * 0.25f;
    quarter_scale_y = scale_y * 0.25f;
    current_color = color;
    snap = 0;
    more = 1;
    first = 1;
    kern = 0.0f;
    page = -1;
    tex = 0;
    if (scale_x == 1.0f && scale_y == 1.0f && font_pixel_snap_enabled) {
        snap = 1;
    }
    font_textures_upload();
    packet_set_gs_register(0x47, 0x33001);
    if (font_preserve_colours == 0) {
        font_text_colors[0] = color;
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(font_string_width(str, len, scale_x) >> 1);
        break;
    case 2:
        x -= (f32)font_string_width(str, len, scale_x);
        break;
    case 3:
        y -= (f32)(font_string_height(str, len, scale_y) >> 1);
        break;
    case 4:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        x -= (f32)(w >> 1);
        y -= (f32)(h >> 1);
        break;
    case 5:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)(h >> 1);
        break;
    case 6:
        y -= (f32)font_string_height(str, len, scale_y);
        break;
    case 7:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        y -= (f32)h;
        x -= (f32)(w >> 1);
        break;
    case 8:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)h;
        break;
    }
    /* Leave room for the headers; they are filled in once the number of sprites is known. */
    packet = front_dma_cursor_0038E7E8;
    sprites = 0;
    front_dma_cursor = packet + 0x20;
    for (i = 0; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else if (str[i] >= 8 && str[i] < 16) {
            if (font_colour_codes_enabled) {
                current_color = (color & 0xFF000000) | (font_text_colors[str[i] - 8] & 0xFFFFFF);
            }
        } else if (str[i] == 0x20) {
            x += (f32)(((current_font_tables[0x20].w4 >> 29) + 2) & 0xFC) * quarter_scale_x
                + (f32)((current_font_tables[0x20].w4 >> 23) & 0x3F) * scale_x;
            kern = 0.0f;
        } else {
            f32 bearing;
            f32 glyph_width;
            f32 glyph_height;
            f32 y_offset;
            s32 t;
            s32 r;
            i += font_decode_char(str, i, &code);
            glyph = &current_font_tables[code];
            if (glyph->w4 & 0x1F800000) {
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
                    FontHeaderPages *tb;
                    s32 b0;
                    s32 b1;
                    page = (u16)glyph->w0 & 0xF;
                    tb = font_current_header;
                    b0 = tb->pg[page][0];
                    b1 = tb->pg[page][1];
                    tex = make_tex0(font_active_pages[b0], font_active_palettes[b1], tb->dim[b0].w, tb->dim[b0].h,
                                        tb->fmt[b0] == 0x14 ? 0x14 : 0x13);
                }
                glyph_width = (f32)((glyph->w4 >> 23) & 0x3F) * scale_x;
                glyph_height = (f32)((glyph->w4 >> 17) & 0x3F) * scale_y;
                bearing = (f32)(s32)(((glyph->w0 >> 25) + 2) & 0xFC) * quarter_scale_x;
                advance = (kern + (f32)(((glyph->w4 >> 29) + 2) & 0xFC)) * quarter_scale_x + (f32)((glyph->w4 >> 23) & 0x3F) * scale_x;
                t = glyph->w4 >> 9;
                t &= 0xFF;
                if (t < 0x80) {
                    y_offset = (f32)t * quarter_scale_y;
                } else {
                    y_offset = ((f32)t - 256.0f) * quarter_scale_y;
                }
                if (first == 0) {
                    x -= bearing;
                } else {
                    first = 0;
                }
                if (code >= 0x21 && shadow) {
                    r = draw_font_sprite_shadowed(x + kern, y + y_offset, glyph_width, glyph_height, shadow_dx, shadow_dy, (glyph->w0 >> 16) & 0x1FF, glyph->w4 & 0x1FF,
                                      (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F, color, shadow_color, tex, snap);
                    if (r) {
                        sprites += 2;
                    }
                } else {
                    r = draw_font_sprite((glyph->w0 >> 16) & 0x1FF, glyph->w4 & 0x1FF, (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F,
                                      color, tex, snap, x + kern, y + y_offset,
                                      glyph_width, glyph_height);
                    if (r) {
                        sprites += 1;
                    }
                }
                x += advance;
                kern = 0.0f;
                if ((glyph->w0 & 0xFFF0) && i != len) {
                    font_decode_char(str, i + 1, &next_code);
                    if (next_code != 0) {
                        FontKerningPair *k = (FontKerningPair *)(font_current_kerning + ((glyph->w0 >> 2) & 0x3FFC));
                        if (k != 0) {
                            s32 j;
                            for (j = 0; k[j].end == 0; j++) {
                                if (k[j].ch == next_code) { r = k[j].adj; goto done; }
                            }
                        }
                        r = 0;
                    done:
                        kern = (f32)r;
                        kern = kern * quarter_scale_x;
                    }
                }
            }
        }
    }
    if (sprites != 0) {
        u32 n = sprites * 6 + 1;
        ((u32 *)packet)[1] = 0;
        ((u32 *)packet)[2] = 0;
        ((u32 *)packet)[0] = n | 0x10000000;
        ((u32 *)packet)[3] = n | 0x50000000;
        *(U128_0038E7E8 *)(packet + 0x10) = font_quad_giftag;
        ((u32 *)packet)[4] = sprites | 0x8000;
        packet_set_gs_register(8, 5);
    } else {
        front_dma_cursor_0038E7E8 -= 0x20;
    }
}
/* localdecomp:end func_0038E7E8 */

/* localdecomp:start func_0038F078 */
typedef struct { s32 c[4]; } CornerColors;
typedef int Q_0038F078 __attribute__((mode(TI)));
extern u8 *front_dma_cursor_0038F078;
__asm__(".extern D_001DA050_0038F078, 16");
extern u8 font_gradient_giftag[];
extern s32 draw_font_sprite_gradient(f32, f32, f32, f32, s32, s32, s32, s32, void *, unsigned long, s32);

/* Like `font_draw_string` with a color per corner: colors holds four, and the array is overwritten
   while drawing. With shadow set, characters from code 0x21 are first drawn in shcol offset by
   (sdx, sdy). align picks the anchor point: 0 top left, 1 top center, 2 top right, 3 middle
   left, 4 center, 5 middle right, 6 bottom left, 7 bottom center, 8 bottom right. */
void font_draw_string_gradient(unsigned long *colors, u8 *str, s32 len, s32 align, s32 shadow, unsigned long shadow_color,
                   f32 x, f32 y, f32 scale_x, f32 scale_y, f32 shadow_dx, f32 shadow_dy) {
    CornerColors current_colors;
    CornerColors base;
    unsigned long shadow_colors[4];
    s32 code;
    s32 next_code;
    s32 more;
    s32 first;
    s32 page;
    unsigned long tex;
    s32 mode;
    s32 w, h;
    s32 i;
    s32 sprites;
    u8 *packet;
    FontGlyph *glyph;
    f32 quarter_scale_x, quarter_scale_y;
    f32 kern;
    f32 glyph_width, glyph_height, advance, bearing, y_offset, dx, dy;

    mode = 0;
    quarter_scale_x = scale_x * 0.25f;
    quarter_scale_y = scale_y * 0.25f;
    base.c[0] = colors[0];
    base.c[1] = colors[1];
    base.c[2] = colors[2];
    base.c[3] = colors[3];
    current_colors = base;
    more = 1;
    first = 1;
    kern = 0.0f;
    page = -1;
    tex = 0;
    shadow_colors[0] = shadow_color;
    shadow_colors[1] = shadow_color;
    shadow_colors[2] = shadow_color;
    shadow_colors[3] = shadow_color;
    if (scale_x == 1.0f && scale_y == 1.0f) {
        if (font_pixel_snap_enabled != 0) {
            mode = 1;
        } else {
            mode = 0;
        }
    }
    font_textures_upload();
    packet_set_gs_register(0x47, 0x33001);
    if (font_preserve_colours == 0) {
        font_text_colors[0] = colors[0];
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(font_string_width(str, len, scale_x) >> 1);
        break;
    case 2:
        x -= (f32)font_string_width(str, len, scale_x);
        break;
    case 3:
        y -= (f32)(font_string_height(str, len, scale_y) >> 1);
        break;
    case 4:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        x -= (f32)(w >> 1);
        y -= (f32)(h >> 1);
        break;
    case 5:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)(h >> 1);
        break;
    case 6:
        y -= (f32)font_string_height(str, len, scale_y);
        break;
    case 7:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        y -= (f32)h;
        x -= (f32)(w >> 1);
        break;
    case 8:
        w = font_string_width(str, len, scale_x);
        h = font_string_height(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)h;
        break;
    }
    packet = front_dma_cursor_0038F078;
    sprites = 0;
    front_dma_cursor = packet + 0x20;
    for (i = 0; more && i != len; i++) {

        if (str[i] == 0) {
            more = 0;
        } else if (str[i] >= 8 && str[i] <= 15) {
            if (font_colour_codes_enabled != 0) {
                s32 k;

                for (k = 0; k < 4; k++) {
                    current_colors.c[k] = (s32)(colors[k] & 0xFF000000) | (font_text_colors[str[i] - 8] & 0xFFFFFF);
                }
            }
        } else if (str[i] == 0x20) {
            x += (f32)(((current_font_tables[0x20].w4 >> 29) + 2) & 0xFC) * quarter_scale_x +
                 (f32)((current_font_tables[0x20].w4 >> 23) & 0x3F) * scale_x;
            kern = 0.0f;
        } else {
            i += font_decode_char(str, i, &code);
            glyph = &current_font_tables[code];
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
                    FontHeaderPages *font = font_current_header;
                    s32 a, b;

                    page = *(u16 *)glyph & 0xF;
                    a = font->pg[page][0];
                    b = font->pg[page][1];
                    tex = make_tex0(font_active_pages[a], font_active_palettes[b], font->dim[a].w, font->dim[a].h,
                                        font->fmt[a] == 0x14 ? 0x14 : 0x13);
                }
                glyph_width = (f32)((glyph->w4 >> 23) & 0x3F) * scale_x;
                glyph_height = (f32)((glyph->w4 >> 17) & 0x3F) * scale_y;
                bearing = (f32)(s32)(((glyph->w0 >> 25) + 2) & 0xFC) * quarter_scale_x;
                advance = (kern + (f32)(((glyph->w4 >> 29) + 2) & 0xFC)) * quarter_scale_x + (f32)((glyph->w4 >> 23) & 0x3F) * scale_x;
                {
                    s32 yo = glyph->w4 >> 9;

                    yo &= 0xFF;

                    if (yo < 0x80) {
                        y_offset = (f32)yo * quarter_scale_y;
                    } else {
                        y_offset = ((f32)yo - 256.0f) * quarter_scale_y;
                    }
                }
                if (first == 0) {
                    x -= bearing;
                } else {
                    first = 0;
                }
                dx = x + kern;
                dy = y + y_offset;
                if (code >= 0x21 && shadow != 0) {
                    if (draw_font_sprite_gradient(dx + shadow_dx, dy + shadow_dy, glyph_width, glyph_height, ((u16 *)glyph)[1] & 0x1FF, glyph->w4 & 0x1FF, (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F, shadow_colors, tex, mode)) {
                        sprites++;
                    }
                }
                x += advance;
                if (draw_font_sprite_gradient(dx, dy, glyph_width, glyph_height, ((u16 *)glyph)[1] & 0x1FF, glyph->w4 & 0x1FF, (glyph->w4 >> 23) & 0x3F, (glyph->w4 >> 17) & 0x3F, colors, tex, mode)) {
                    sprites++;
                }
                kern = 0.0f;
                if ((glyph->w0 & 0xFFF0) && i != len) {
                    font_decode_char(str, i + 1, &next_code);
                    if (next_code != 0) {
                        FontKerningPair *kk = (FontKerningPair *)(font_current_kerning + ((glyph->w0 >> 2) & 0x3FFC));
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
                        kern = kern * quarter_scale_x;
                    }
                }
            }
        }
    }
    if (sprites != 0) {
        *(u32 *)(packet + 0x0) = (sprites * 8 + 1) | 0x10000000;
        *(u32 *)(packet + 0x4) = 0;
        *(u32 *)(packet + 0x8) = 0;
        *(u32 *)(packet + 0xC) = (sprites * 8 + 1) | 0x50000000;
        *(Q_0038F078 *)(packet + 0x10) = *(Q_0038F078 *)font_gradient_giftag;
        *(u32 *)(packet + 0x10) = sprites | 0x8000;
        packet_set_gs_register(8, 5);
    } else {
        front_dma_cursor_0038F078 -= 0x20;
    }
}
/* localdecomp:end func_0038F078 */

/* localdecomp:start func_0038F9E0 */
/* Fills a text box record: the top, bottom, left and right bounds, the anchor point, the line
   height and the flags; the measured size and the offsets are cleared. */
void text_box_init(s16 *box, s32 top, s32 bottom, s32 left, s32 right, s32 anchor_x, s32 anchor_y, s32 line_height, s32 flags) {
    box[0] = top;
    box[1] = bottom;
    box[2] = left;
    box[3] = right;
    box[4] = anchor_x;
    box[5] = anchor_y;
    box[8] = line_height;
    box[9] = flags;
    box[6] = 0;
    box[7] = 0;
    box[10] = 0;
    box[11] = 0;
}
/* localdecomp:end func_0038F9E0 */
