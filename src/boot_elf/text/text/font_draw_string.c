#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/font_draw_string.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_ui.h"
#include "structs/text_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u8 font_colour_codes_enabled;
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038EBC8 */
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
extern u8 *packet_write_ptr;
extern FontHeaderPages *font_current_header;
extern struct FontCurrentGlyphs *font_current_glyphs;
extern u8 *font_current_kerning;
extern void font_textures_upload(void);
extern s32 font_string_height(u8 *str, s32 len, f32 scale);
extern s32 font_string_width(u8 *str, s32 len, f32 scale);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
extern unsigned long make_tex0(s32, s32, s32, s32, s32);
extern u8 *packet_write_ptr_0038EBC8;
__asm__(".extern D_001DA050_0038EBC8, 16");
typedef unsigned int U128_0038EBC8 __attribute__((mode(TI)));
extern U128_0038EBC8 font_quad_giftag;
extern s32 draw_font_sprite(s32, s32, s32, s32, long, long, s32, f32, f32, f32, f32);
extern s32 draw_font_sprite_shadowed(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, long, long, long, s32);

/* Draws up to len bytes of a string with the current font. align picks the anchor at (x, y): 0
   top left, 1 center x, 2 right, 3 center y, 4 both centers, 5 right and center y, 6 bottom, 7
   center x and bottom, 8 bottom right. Bytes 8 to 15 switch color; with shadow set, non-symbol
   glyphs get a shadow at the given offset and color. */
void font_draw_string(f32 x, f32 y, f32 scale_x, f32 scale_y, unsigned long color, u8 *str, s32 len, s32 align, s32 shadow,
                   unsigned long shadow_color, f32 shadow_dx, f32 shadow_dy) {
    s32 code;
    s32 next_code;
    s32 following;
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
    struct FontDrawStringPacketStart *packet_start;
    struct FontCurrentGlyphs *glyph;

    quarter_x = scale_x * 0.25f;
    quarter_y = scale_y * 0.25f;
    current_color = color;
    snap = 0;
    more = 1;
    first_glyph = 1;
    kern = 0.0f;
    page = -1;
    tex0 = 0;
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
    packet_start = packet_write_ptr_0038EBC8;
    quad_count = 0;
    packet_write_ptr = packet_start->unk_20;
    for (i = 0; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else if (str[i] >= 8 && str[i] < 16) {
            if (font_colour_codes_enabled) {
                current_color = (color & 0xFF000000) | (font_text_colors[str[i] - 8] & 0xFFFFFF);
            }
#ifndef VERSION_ASIA
        } else if (str[i] == 0x20) {
            x += (f32)(((font_current_glyphs[0x20].unk_04 >> 29) + 2) & 0xFC) * quarter_x
                + (f32)((font_current_glyphs[0x20].unk_04 >> 23) & 0x3F) * scale_x;
            kern = 0.0f;
#endif
        } else {
            f32 b;
            f32 glyph_width;
            f32 glyph_height;
            f32 y_offset;
            s32 t;
            s32 r;
            i += font_decode_char(str, i, &code);
            glyph = &font_current_glyphs[code];
            if (glyph->unk_04 & 0x1F800000) {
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
#ifdef VERSION_ASIA
                if (((u16)glyph->unk_00 & 0xF) != page && code != 0x20) {
#else
                if (((u16)glyph->unk_00 & 0xF) != page) {
#endif
                    FontHeaderPages *font;
                    s32 tex_index;
                    s32 clut_index;
                    page = (u16)glyph->unk_00 & 0xF;
                    font = font_current_header;
                    tex_index = font->pg[page][0];
                    clut_index = font->pg[page][1];
                    tex0 = make_tex0(font_active_pages[tex_index], font_active_palettes[clut_index], font->dim[tex_index].w, font->dim[tex_index].height_log,
                                        font->fmt[tex_index] == 0x14 ? 0x14 : 0x13);
                }
                glyph_width = (f32)((glyph->unk_04 >> 23) & 0x3F) * scale_x;
                glyph_height = (f32)((glyph->unk_04 >> 17) & 0x3F) * scale_y;
                b = (f32)(s32)(((glyph->unk_00 >> 25) + 2) & 0xFC) * quarter_x;
                advance = (kern + (f32)(((glyph->unk_04 >> 29) + 2) & 0xFC)) * quarter_x + (f32)((glyph->unk_04 >> 23) & 0x3F) * scale_x;
                t = glyph->unk_04 >> 9;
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
                    r = draw_font_sprite_shadowed(x + kern, y + y_offset, glyph_width, glyph_height, shadow_dx, shadow_dy, (glyph->unk_00 >> 16) & 0x1FF, glyph->unk_04 & 0x1FF,
                                      (glyph->unk_04 >> 23) & 0x3F, (glyph->unk_04 >> 17) & 0x3F, color, shadow_color, tex0, snap);
                    if (r) {
                        quad_count += 2;
                    }
#ifdef VERSION_ASIA
                } else if (code != 0x20) {
#else
                } else {
#endif
                    r = draw_font_sprite((glyph->unk_00 >> 16) & 0x1FF, glyph->unk_04 & 0x1FF, (glyph->unk_04 >> 23) & 0x3F, (glyph->unk_04 >> 17) & 0x3F,
                                      color, tex0, snap, x + kern, y + y_offset,
                                      glyph_width, glyph_height);
                    if (r) {
                        quad_count += 1;
                    }
                }
                x += advance;
                kern = 0.0f;
#ifdef VERSION_ASIA
                if ((glyph->unk_00 & 0xFFF0) && i != len && code != 0x20) {
#else
                if ((glyph->unk_00 & 0xFFF0) && i != len) {
#endif
                    font_decode_char(str, i + 1, &next_code);
                    following = next_code;
                    if (following != 0) {
                        FontKerningPair *k = (FontKerningPair *)(font_current_kerning + ((glyph->unk_00 >> 2) & 0x3FFC));
                        if (k != 0) {
                            s32 j;
                            for (j = 0; k[j].end == 0; j++) {
                                if (k[j].ch == following) { r = k[j].adj; goto done; }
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
        packet_start->unk_04 = 0;
        packet_start->unk_08 = 0;
        packet_start->unk_00 = n | 0x10000000;
        packet_start->unk_0C = n | 0x50000000;
        *(vu0_q *)&packet_start->unk_10 = font_quad_giftag;
        *(u32 *)&packet_start->unk_10 = quad_count | 0x8000;
        packet_set_gs_register(8, 5);
    } else {
        packet_write_ptr_0038EBC8 -= 0x20;
    }
}
/* localdecomp:end func_0038EBC8 */

/* localdecomp:start func_0038F458 */
typedef int Q_0038F458 __attribute__((mode(TI)));
extern u8 *packet_write_ptr_0038F458;
__asm__(".extern D_001DA050_0038F458, 16");
extern u8 font_gradient_giftag[];
extern s32 draw_font_sprite_gradient(f32, f32, f32, f32, s32, s32, s32, s32, void *, unsigned long, s32);

/* Like `font_draw_string`, but with a separate color for each of the four glyph corners. The colors
   array is used as scratch and is overwritten as the string is drawn. */
void font_draw_string_gradient(unsigned long *colors, u8 *str, s32 len, s32 align, s32 shadow, unsigned long shadow_color,
                   f32 x, f32 y, f32 scale, f32 scale_y, f32 shadow_dx, f32 shadow_dy) {
    CornerColors current_colors;
    CornerColors base_colors;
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
    struct FontDrawStringPacketStart *packet_start;
    struct FontCurrentGlyphs *glyph;
    f32 quarter_x, quarter_y;
    f32 kern;
    f32 glyph_width, glyph_height, advance, bearing, y_offset, draw_x, draw_y;

    snap = 0;
    quarter_x = scale * 0.25f;
    quarter_y = scale_y * 0.25f;
    base_colors.colors[0] = colors[0];
    base_colors.colors[1] = colors[1];
    base_colors.colors[2] = colors[2];
    base_colors.colors[3] = colors[3];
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
        if (font_pixel_snap_enabled != 0) {
            snap = 1;
        } else {
            snap = 0;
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
        x -= (f32)(font_string_width(str, len, scale) >> 1);
        break;
    case 2:
        x -= (f32)font_string_width(str, len, scale);
        break;
    case 3:
        y -= (f32)(font_string_height(str, len, scale_y) >> 1);
        break;
    case 4:
        w = font_string_width(str, len, scale);
        h = font_string_height(str, len, scale_y);
        x -= (f32)(w >> 1);
        y -= (f32)(h >> 1);
        break;
    case 5:
        w = font_string_width(str, len, scale);
        h = font_string_height(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)(h >> 1);
        break;
    case 6:
        y -= (f32)font_string_height(str, len, scale_y);
        break;
    case 7:
        w = font_string_width(str, len, scale);
        h = font_string_height(str, len, scale_y);
        y -= (f32)h;
        x -= (f32)(w >> 1);
        break;
    case 8:
        w = font_string_width(str, len, scale);
        h = font_string_height(str, len, scale_y);
        x -= (f32)w;
        y -= (f32)h;
        break;
    }
    packet_start = packet_write_ptr_0038F458;
    quad_count = 0;
    packet_write_ptr = packet_start->unk_20;
    for (i = 0; more && i != len; i++) {

        if (str[i] == 0) {
            more = 0;
        } else if (str[i] >= 8 && str[i] <= 15) {
            if (font_colour_codes_enabled != 0) {
                s32 k;

                for (k = 0; k < 4; k++) {
                    current_colors.colors[k] = (s32)(colors[k] & 0xFF000000) | (font_text_colors[str[i] - 8] & 0xFFFFFF);
                }
            }
        } else if (str[i] == 0x20) {
            x += (f32)(((font_current_glyphs[0x20].unk_04 >> 29) + 2) & 0xFC) * quarter_x +
                 (f32)((font_current_glyphs[0x20].unk_04 >> 23) & 0x3F) * scale;
            kern = 0.0f;
        } else {
            i += font_decode_char(str, i, &code);
            glyph = &font_current_glyphs[code];
            if (glyph->unk_04 & 0x1F800000) {
                s32 k;

                if (code < 0x20) {
                    s32 k;

                    for (k = 0; k < 4; k++) {
                        s32 a = (u32)current_colors.colors[k] >> 24;

                        if (a >= 0x41) {
                            colors[k] = 0x80C0C0C0;
                        } else if (a >= 0x21) {
                            a = (a - 0x20) * 3 + 0x20;
                            colors[k] = (s32)((a << 24) | 0xC0C0C0);
                        } else {
                            colors[k] = (u32)((current_colors.colors[k] & 0xFF000000) | 0xC0C0C0);
                        }
                    }
                } else {
                    s32 k;

                    for (k = 0; k < 4; k++) {
                        colors[k] = current_colors.colors[k];
                    }
                }
                if ((*(u16 *)glyph & 0xF) != page) {
                    FontHeaderPages *font = font_current_header;
                    s32 a, b;

                    page = *(u16 *)glyph & 0xF;
                    a = font->pg[page][0];
                    b = font->pg[page][1];
                    tex0 = make_tex0(font_active_pages[a], font_active_palettes[b], font->dim[a].w, font->dim[a].height_log,
                                        font->fmt[a] == 0x14 ? 0x14 : 0x13);
                }
                glyph_width = (f32)((glyph->unk_04 >> 23) & 0x3F) * scale;
                glyph_height = (f32)((glyph->unk_04 >> 17) & 0x3F) * scale_y;
                bearing = (f32)(s32)(((glyph->unk_00 >> 25) + 2) & 0xFC) * quarter_x;
                advance = (kern + (f32)(((glyph->unk_04 >> 29) + 2) & 0xFC)) * quarter_x + (f32)((glyph->unk_04 >> 23) & 0x3F) * scale;
                {
                    s32 yo = glyph->unk_04 >> 9;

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
                    if (draw_font_sprite_gradient(draw_x + shadow_dx, draw_y + shadow_dy, glyph_width, glyph_height, ((u16 *)glyph)[1] & 0x1FF, glyph->unk_04 & 0x1FF, (glyph->unk_04 >> 23) & 0x3F, (glyph->unk_04 >> 17) & 0x3F, shadow_colors, tex0, snap)) {
                        quad_count++;
                    }
                }
                x += advance;
                if (draw_font_sprite_gradient(draw_x, draw_y, glyph_width, glyph_height, ((u16 *)glyph)[1] & 0x1FF, glyph->unk_04 & 0x1FF, (glyph->unk_04 >> 23) & 0x3F, (glyph->unk_04 >> 17) & 0x3F, colors, tex0, snap)) {
                    quad_count++;
                }
                kern = 0.0f;
                if ((glyph->unk_00 & 0xFFF0) && i != len) {
                    font_decode_char(str, i + 1, &next_code);
                    if (next_code != 0) {
                        FontKerningPair *kk = (FontKerningPair *)(font_current_kerning + ((glyph->unk_00 >> 2) & 0x3FFC));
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
        packet_start->unk_00 = (quad_count * 8 + 1) | 0x10000000;
        packet_start->unk_04 = 0;
        packet_start->unk_08 = 0;
        packet_start->unk_0C = (quad_count * 8 + 1) | 0x50000000;
        *(vu0_q *)&packet_start->unk_10 = *(Q_0038F458 *)font_gradient_giftag;
        *(u32 *)&packet_start->unk_10.x = quad_count | 0x8000;
        packet_set_gs_register(8, 5);
    } else {
        packet_write_ptr_0038F458 -= 0x20;
    }
}
/* localdecomp:end func_0038F458 */

/* localdecomp:start func_0038FDC0 */
/* Initializes a text box: top, bottom, left and right bounds, anchor point, line height and
   flags, with the measured size and offsets cleared. */
void text_box_init(struct FontSetWindowTextBox *text_box, s32 top, s32 bottom, s32 left, s32 right, s32 anchor_x, s32 anchor_y, s32 line_height, s32 flags) {
    text_box->top = top;
    text_box->bottom = bottom;
    text_box->left = left;
    text_box->right = right;
    text_box->anchor_x = anchor_x;
    text_box->anchor_y = anchor_y;
    text_box->line_height = line_height;
    text_box->flags = flags;
    text_box->unk_0C = 0;
    text_box->unk_0E = 0;
    text_box->unk_14 = 0;
    text_box->unk_16 = 0;
}
/* localdecomp:end func_0038FDC0 */
