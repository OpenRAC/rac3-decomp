#include "common.h"
#include "version.h"
#include "structs/mp_core_records.h"
#include "structs/mp_font_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_font_print */
extern u8 mp_text_colors_enabled;
typedef struct {
    /* 0x00 */ s16 nextGlyph;
    /* 0x02 */ s8 adjustment;
    /* 0x03 */ u8 end;
} KernPair;
__asm__(".extern mp_font_pixel_snap, 1");
__asm__(".extern mp_preserve_text_colours, 1");
__asm__(".extern mp_text_colors, 8");
__asm__(".extern mp_active_font_pages, 4");
__asm__(".extern mp_active_font_palettes, 4");
__asm__(".extern mp_packet_cursor, 4");
extern u8 mp_font_pixel_snap;
extern u8 mp_preserve_text_colours;
extern s32 mp_text_colors[2];
extern s32 *mp_active_font_pages;
extern s32 *mp_active_font_palettes;
extern u8 *mp_packet_cursor;
typedef struct {
    /* 0x00 */ s16 widthLog2;
    /* 0x02 */ s16 heightLog2;
} FontDimensions;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 pages[16][2];
    /* 0x30 */ u8 pad2[0x10];
    /* 0x40 */ u8 formats[16];
    /* 0x50 */ FontDimensions dimensions[16];
} FontAtlas;
extern FontAtlas *mp_active_font;
extern PrintFontGlyph *mp_active_glyphs;
extern u8 *mp_active_kerning;
extern void mp_upload_fonts(void);
extern s32 mp_text_height(u8 *str, s32 len, f32 scale);
extern s32 mp_text_width(u8 *str, s32 len, f32 scale);
extern void mp_queue_gs_register(s32, unsigned long);
extern s32 mp_decode_glyph(u8 *p, s32 off, s32 *out);
extern unsigned long mp_font_page_tex0(s32, s32, s32, s32, s32);
extern u8 *mp_packet_cursor_00281240;
__asm__(".extern mp_packet_cursor_00281240, 16");
typedef unsigned int U128_0038E7E8 __attribute__((mode(TI)));
extern U128_0038E7E8 mp_font_print_tag;
extern s32 mp_draw_glyph(s32, s32, s32, s32, long, long, s32, f32, f32, f32, f32);
extern s32 mp_draw_glyph_shadowed(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, long, long, long, s32);

/*
 * Draw up to len bytes of str at x and y with independent scales, colour and alignment. The shadow
 * flag adds a second pass with its own colour and offsets.
 */
void mp_font_print(f32 x, f32 y, f32 scaleX, f32 scaleY, unsigned long color, u8 *str, s32 len, s32 align, s32 shadow,
                   unsigned long shadowColor, f32 shadowX, f32 shadowY) {
    s32 glyphIndex;
    s32 nextIndex;
    s32 followingIndex;
    s32 offset;
    s32 scanning;
    s32 first;
    s32 page;
    s32 glyphCount;
    s32 snap;
    s32 currentColor;
    s32 width;
    s32 height;
    unsigned long tex0;
    f32 quarterX;
    f32 quarterY;
    f32 kern;
    f32 advance;
    struct MpPacketCursor *packet;
    PrintFontGlyph *glyph;

    quarterX = scaleX * 0.25f;
    quarterY = scaleY * 0.25f;
    currentColor = color;
    snap = 0;
    scanning = 1;
    first = 1;
    kern = 0.0f;
    page = -1;
    tex0 = 0;
    if (scaleX == 1.0f && scaleY == 1.0f && mp_font_pixel_snap) {
        snap = 1;
    }
    mp_upload_fonts();
    mp_queue_gs_register(0x47, 0x33001);
    if (mp_preserve_text_colours == 0) {
        mp_text_colors[0] = color;
    }
    /* The nine anchors run left to right, then top to bottom. */
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(mp_text_width(str, len, scaleX) >> 1);
        break;
    case 2:
        x -= (f32)mp_text_width(str, len, scaleX);
        break;
    case 3:
        y -= (f32)(mp_text_height(str, len, scaleY) >> 1);
        break;
    case 4:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        x -= (f32)(width >> 1);
        y -= (f32)(height >> 1);
        break;
    case 5:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        x -= (f32)width;
        y -= (f32)(height >> 1);
        break;
    case 6:
        y -= (f32)mp_text_height(str, len, scaleY);
        break;
    case 7:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        y -= (f32)height;
        x -= (f32)(width >> 1);
        break;
    case 8:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        x -= (f32)width;
        y -= (f32)height;
        break;
    }
    packet = mp_packet_cursor_00281240;
    glyphCount = 0;
    mp_packet_cursor = packet->mp_packet_cursor;
    for (offset = 0; scanning && offset != len; offset++) {
        if (str[offset] == 0) {
            scanning = 0;
        } else if (str[offset] >= 8 && str[offset] < 16) {
            /* Bytes 8 through 15 switch the text colour without changing alpha. */
            if (mp_text_colors_enabled) {
                currentColor = (color & 0xFF000000) | (mp_text_colors[str[offset] - 8] & 0xFFFFFF);
            }
#ifndef VERSION_ASIA
        } else if (str[offset] == 0x20) {
            x += (f32)(((mp_active_glyphs[0x20].metrics >> 29) + 2) & 0xFC) * quarterX
                + (f32)((mp_active_glyphs[0x20].metrics >> 23) & 0x3F) * scaleX;
            kern = 0.0f;
#endif
        } else {
            f32 bearing;
            f32 glyphWidth;
            f32 glyphHeight;
            f32 offsetY;
            s32 baselineByte;
            s32 result;
            offset += mp_decode_glyph(str, offset, &glyphIndex);
            glyph = &mp_active_glyphs[glyphIndex];
            if (glyph->metrics & 0x1F800000) {
                if (glyphIndex < 0x20) {
                    s32 alpha = (u32)currentColor >> 24;
                    if (alpha >= 0x41) {
                        color = 0x80C0C0C0;
                    } else if (alpha > 0x20) {
                        alpha = (alpha - 0x20) * 3 + 0x20;
                        color = (alpha << 24) | 0xC0C0C0;
                    } else {
                        color = (currentColor & 0xFF000000) | 0xC0C0C0;
                    }
                } else {
                    color = currentColor;
                }
#ifdef VERSION_ASIA
                if (((u16)glyph->pageAndKerning & 0xF) != page && glyphIndex != 0x20) {
#else
                if (((u16)glyph->pageAndKerning & 0xF) != page) {
#endif
                    FontAtlas *font;
                    s32 bitmapIndex;
                    s32 paletteIndex;
                    page = (u16)glyph->pageAndKerning & 0xF;
                    font = mp_active_font;
                    bitmapIndex = font->pages[page][0];
                    paletteIndex = font->pages[page][1];
                    tex0 = mp_font_page_tex0(mp_active_font_pages[bitmapIndex], mp_active_font_palettes[paletteIndex], font->dimensions[bitmapIndex].widthLog2, font->dimensions[bitmapIndex].heightLog2,
                                        font->formats[bitmapIndex] == 0x14 ? 0x14 : 0x13);
                }
                glyphWidth = (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;
                glyphHeight = (f32)((glyph->metrics >> 17) & 0x3F) * scaleY;
                bearing = (f32)(s32)(((glyph->pageAndKerning >> 25) + 2) & 0xFC) * quarterX;
                advance = (kern + (f32)(((glyph->metrics >> 29) + 2) & 0xFC)) * quarterX + (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;
                baselineByte = glyph->metrics >> 9;
                baselineByte &= 0xFF;
                if (baselineByte < 0x80) {
                    offsetY = (f32)baselineByte * quarterY;
                } else {
                    offsetY = ((f32)baselineByte - 256.0f) * quarterY;
                }
                if (first == 0) {
                    x -= bearing;
                } else {
                    first = 0;
                }
                if (glyphIndex >= 0x21 && shadow) {
                    result = mp_draw_glyph_shadowed(x + kern, y + offsetY, glyphWidth, glyphHeight, shadowX, shadowY, (glyph->pageAndKerning >> 16) & 0x1FF, glyph->metrics & 0x1FF,
                                      (glyph->metrics >> 23) & 0x3F, (glyph->metrics >> 17) & 0x3F, color, shadowColor, tex0, snap);
                    if (result) {
                        glyphCount += 2;
                    }
#ifdef VERSION_ASIA
                } else if (glyphIndex != 0x20) {
#else
                } else {
#endif
                    result = mp_draw_glyph((glyph->pageAndKerning >> 16) & 0x1FF, glyph->metrics & 0x1FF, (glyph->metrics >> 23) & 0x3F, (glyph->metrics >> 17) & 0x3F,
                                      color, tex0, snap, x + kern, y + offsetY,
                                      glyphWidth, glyphHeight);
                    if (result) {
                        glyphCount += 1;
                    }
                }
                x += advance;
                kern = 0.0f;
#ifdef VERSION_ASIA
                if ((glyph->pageAndKerning & 0xFFF0) && offset != len && glyphIndex != 0x20) {
#else
                if ((glyph->pageAndKerning & 0xFFF0) && offset != len) {
#endif
                    mp_decode_glyph(str, offset + 1, &nextIndex);
                    followingIndex = nextIndex;
                    if (followingIndex != 0) {
                        KernPair *pairs = (KernPair *)(mp_active_kerning + ((glyph->pageAndKerning >> 2) & 0x3FFC));
                        if (pairs != 0) {
                            s32 pairIndex;
                            for (pairIndex = 0; pairs[pairIndex].end == 0; pairIndex++) {
                                if (pairs[pairIndex].nextGlyph == followingIndex) { result = pairs[pairIndex].adjustment; goto done; }
                            }
                        }
                        result = 0;
                    done:
                        kern = (f32)result;
                        kern = kern * quarterX;
                    }
                }
            }
        }
    }
    if (glyphCount != 0) {
        u32 quadwords = glyphCount * 6 + 1;
        packet->mp_packet_cursor_00292_ff0 = 0;
        packet->unk_08 = 0;
        packet->unk_00 = quadwords | 0x10000000;
        packet->unk_0C = quadwords | 0x50000000;
        *(vu0_q *)&packet->mp_font_print_tag = mp_font_print_tag;
        *(u32 *) &packet->mp_font_print_tag = glyphCount | 0x8000;
        mp_queue_gs_register(8, 5);
    } else {
        mp_packet_cursor_00281240 -= 0x20;
    }
}
/* localdecomp:end mp_font_print */
/* localdecomp:start mp_font_print_shaded */
typedef struct {
    /* 0x00 */ s32 values[4];
} CornerColors;
typedef int Q_0038F078 __attribute__((mode(TI)));
extern u8 *mp_packet_cursor_00281AD0;
__asm__(".extern mp_packet_cursor_00281AD0, 16");
extern u8 mp_shaded_font_print_tag[];
extern s32 mp_draw_glyph_shaded(f32, f32, f32, f32, s32, s32, s32, s32, void *, unsigned long, s32);

/*
 * Draw up to len bytes of aligned text with four corner colours at the given position and scales.
 * Optionally draw the offset shadow in a single colour.
 */
void mp_font_print_shaded(unsigned long *colors, u8 *str, s32 len, s32 align, s32 shadow, unsigned long shadowColor,
                   f32 x, f32 y, f32 scaleX, f32 scaleY, f32 shadowX, f32 shadowY) {
    CornerColors current;
    CornerColors original;
    unsigned long shadowColors[4];
    s32 glyphIndex;
    s32 nextIndex;
    s32 scanning;
    s32 first;
    s32 page;
    unsigned long tex0;
    s32 snap;
    s32 width, height;
    s32 offset;
    s32 glyphCount;
    struct MpPacketCursor *packet;
    PrintFontGlyph *glyph;
    f32 quarterX, quarterY;
    f32 kern;
    f32 glyphWidth, glyphHeight, advance, bearing, offsetY, drawX, drawY;

    snap = 0;
    quarterX = scaleX * 0.25f;
    quarterY = scaleY * 0.25f;
    original.values[0] = colors[0];
    original.values[1] = colors[1];
    original.values[2] = colors[2];
    original.values[3] = colors[3];
    current = original;
    scanning = 1;
    first = 1;
    kern = 0.0f;
    page = -1;
    tex0 = 0;
    shadowColors[0] = shadowColor;
    shadowColors[1] = shadowColor;
    shadowColors[2] = shadowColor;
    shadowColors[3] = shadowColor;
    if (scaleX == 1.0f && scaleY == 1.0f) {
        if (mp_font_pixel_snap != 0) {
            snap = 1;
        } else {
            snap = 0;
        }
    }
    mp_upload_fonts();
    mp_queue_gs_register(0x47, 0x33001);
    if (mp_preserve_text_colours == 0) {
        mp_text_colors[0] = colors[0];
    }
    switch (align) {
    case 0:
        break;
    case 1:
        x -= (f32)(mp_text_width(str, len, scaleX) >> 1);
        break;
    case 2:
        x -= (f32)mp_text_width(str, len, scaleX);
        break;
    case 3:
        y -= (f32)(mp_text_height(str, len, scaleY) >> 1);
        break;
    case 4:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        x -= (f32)(width >> 1);
        y -= (f32)(height >> 1);
        break;
    case 5:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        x -= (f32)width;
        y -= (f32)(height >> 1);
        break;
    case 6:
        y -= (f32)mp_text_height(str, len, scaleY);
        break;
    case 7:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        y -= (f32)height;
        x -= (f32)(width >> 1);
        break;
    case 8:
        width = mp_text_width(str, len, scaleX);
        height = mp_text_height(str, len, scaleY);
        x -= (f32)width;
        y -= (f32)height;
        break;
    }
    packet = mp_packet_cursor_00281AD0;
    glyphCount = 0;
    mp_packet_cursor = packet->mp_packet_cursor;
    for (offset = 0; scanning && offset != len; offset++) {

        if (str[offset] == 0) {
            scanning = 0;
        } else if (str[offset] >= 8 && str[offset] <= 15) {
            if (mp_text_colors_enabled != 0) {
                s32 channel;

                for (channel = 0; channel < 4; channel++) {
                    current.values[channel] = (s32)(colors[channel] & 0xFF000000) | (mp_text_colors[str[offset] - 8] & 0xFFFFFF);
                }
            }
        } else if (str[offset] == 0x20) {
            x += (f32)(((mp_active_glyphs[0x20].metrics >> 29) + 2) & 0xFC) * quarterX +
                 (f32)((mp_active_glyphs[0x20].metrics >> 23) & 0x3F) * scaleX;
            kern = 0.0f;
        } else {
            offset += mp_decode_glyph(str, offset, &glyphIndex);
            glyph = &mp_active_glyphs[glyphIndex];
            if (glyph->metrics & 0x1F800000) {
                s32 channel;

                if (glyphIndex < 0x20) {
                    s32 channel;

                    for (channel = 0; channel < 4; channel++) {
                        s32 alphaOrPage = (u32)current.values[channel] >> 24;

                        if (alphaOrPage >= 0x41) {
                            colors[channel] = 0x80C0C0C0;
                        } else if (alphaOrPage >= 0x21) {
                            alphaOrPage = (alphaOrPage - 0x20) * 3 + 0x20;
                            colors[channel] = (s32)((alphaOrPage << 24) | 0xC0C0C0);
                        } else {
                            colors[channel] = (u32)((current.values[channel] & 0xFF000000) | 0xC0C0C0);
                        }
                    }
                } else {
                    s32 channel;

                    for (channel = 0; channel < 4; channel++) {
                        colors[channel] = current.values[channel];
                    }
                }
                if ((*(u16 *)glyph & 0xF) != page) {
                    FontAtlas *font = mp_active_font;
                    s32 alphaOrPage, paletteIndex;

                    page = *(u16 *)glyph & 0xF;
                    alphaOrPage = font->pages[page][0];
                    paletteIndex = font->pages[page][1];
                    tex0 = mp_font_page_tex0(mp_active_font_pages[alphaOrPage], mp_active_font_palettes[paletteIndex], font->dimensions[alphaOrPage].widthLog2, font->dimensions[alphaOrPage].heightLog2,
                                        font->formats[alphaOrPage] == 0x14 ? 0x14 : 0x13);
                }
                glyphWidth = (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;
                glyphHeight = (f32)((glyph->metrics >> 17) & 0x3F) * scaleY;
                bearing = (f32)(s32)(((glyph->pageAndKerning >> 25) + 2) & 0xFC) * quarterX;
                advance = (kern + (f32)(((glyph->metrics >> 29) + 2) & 0xFC)) * quarterX + (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;
                {
                    s32 baselineByte = glyph->metrics >> 9;

                    baselineByte &= 0xFF;

                    if (baselineByte < 0x80) {
                        offsetY = (f32)baselineByte * quarterY;
                    } else {
                        offsetY = ((f32)baselineByte - 256.0f) * quarterY;
                    }
                }
                if (first == 0) {
                    x -= bearing;
                } else {
                    first = 0;
                }
                drawX = x + kern;
                drawY = y + offsetY;
                if (glyphIndex >= 0x21 && shadow != 0) {
                    if (mp_draw_glyph_shaded(drawX + shadowX, drawY + shadowY, glyphWidth, glyphHeight, ((u16 *)glyph)[1] & 0x1FF, glyph->metrics & 0x1FF, (glyph->metrics >> 23) & 0x3F, (glyph->metrics >> 17) & 0x3F, shadowColors, tex0, snap)) {
                        glyphCount++;
                    }
                }
                x += advance;
                if (mp_draw_glyph_shaded(drawX, drawY, glyphWidth, glyphHeight, ((u16 *)glyph)[1] & 0x1FF, glyph->metrics & 0x1FF, (glyph->metrics >> 23) & 0x3F, (glyph->metrics >> 17) & 0x3F, colors, tex0, snap)) {
                    glyphCount++;
                }
                kern = 0.0f;
                if ((glyph->pageAndKerning & 0xFFF0) && offset != len) {
                    mp_decode_glyph(str, offset + 1, &nextIndex);
                    if (nextIndex != 0) {
                        KernPair *pairs = (KernPair *)(mp_active_kerning + ((glyph->pageAndKerning >> 2) & 0x3FFC));
                        s32 adjustment;

                        if (pairs != 0) {
                            s32 pairIndex;
                            for (pairIndex = 0; pairs[pairIndex].end == 0; pairIndex++) {
                                if (pairs[pairIndex].nextGlyph == nextIndex) {
                                    adjustment = pairs[pairIndex].adjustment;
                                    goto done;
                                }
                            }
                        }
                        adjustment = 0;
                    done:
                        kern = (f32)adjustment;
                        kern = kern * quarterX;
                    }
                }
            }
        }
    }
    if (glyphCount != 0) {
        packet->unk_00 = (glyphCount * 8 + 1) | 0x10000000;
        packet->mp_packet_cursor_00292_ff0 = 0;
        packet->unk_08 = 0;
        packet->unk_0C = (glyphCount * 8 + 1) | 0x50000000;
        *(vu0_q *)&packet->mp_font_print_tag = *(Q_0038F078 *)mp_shaded_font_print_tag;
        *(u32 *)&packet->mp_font_print_tag.x = glyphCount | 0x8000;
        mp_queue_gs_register(8, 5);
    } else {
        mp_packet_cursor_00281AD0 -= 0x20;
    }
}
/* localdecomp:end mp_font_print_shaded */
