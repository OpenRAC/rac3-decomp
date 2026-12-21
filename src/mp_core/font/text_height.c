#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_text_height */
extern s32 mp_decode_glyph(u8 *p, s32 off, s32 *out);
extern s32 *mp_active_glyphs[];
typedef struct { u32 pageAndKerning; u32 metrics; } HeightGlyph;
/* mp_text_height: Return the tallest scaled glyph extent in str, stopping at NUL or the byte
   limit len. */
s32 mp_text_height(u8 *str, s32 len, f32 scale) {
    s32 offset = 0;
    s32 scanning = 1;
    f32 maxHeight = 0.0f;
    s32 glyphIndex = 0;
    for (; scanning && offset != len; offset++) {
        if (str[offset] == 0) {
            scanning = 0;
        } else {
            f32 height, baseline, extent;
            offset += mp_decode_glyph(str, offset, &glyphIndex);
            height = (f32)((((HeightGlyph *)mp_active_glyphs[0])[glyphIndex].metrics >> 17) & 0x3F) * scale;
            baseline = (f32)((((HeightGlyph *)mp_active_glyphs[0])[glyphIndex].metrics >> 9) & 0xFF) * scale;
            extent = height + baseline * 0.25f;
            if (maxHeight < extent) maxHeight = extent;
        }
    }
    return (s32)maxHeight;
}
/* localdecomp:end mp_text_height */

/* localdecomp:start mp_text_width */
extern s32 mp_active_kerning;
typedef struct { u32 pageAndKerning; u32 metrics; } WidthGlyph;
typedef struct { s16 nextGlyph; s8 adjustment; u8 end; } WidthKernPair;
__asm__(".extern mp_active_kerning, 16");
extern s32 mp_decode_glyph(u8 *p, s32 off, s32 *out);
/* mp_text_width: Return the pixel width of str at scale up to len bytes or NUL. Include the
   initial bearing and adjustments for adjacent glyphs. */
s32 mp_text_width(u8 *str, s32 len, f32 scale) {
    s32 indices[2];
    f32 quarterScale = scale * 0.25f;
    s32 offset;
    s32 scanning;
    f32 kern;
    f32 penX;
    f32 firstBearing;
    indices[0] = 0;
    indices[1] = 0;
    mp_decode_glyph(str, 0, &indices[0]);
    kern = 0.0f;
    firstBearing = (f32)(-(s32)(((WidthGlyph *)mp_active_glyphs[0])[indices[0]].pageAndKerning >> 25)) * quarterScale;
    penX = 0.0f;
    scanning = 1;
    offset = 0;
    for (; scanning && offset != len; offset++) {
        if (str[offset] == 0) {
            scanning = 0;
        } else {
            WidthGlyph *glyph;
            f32 width, bearing, spacing, advance;
            offset += mp_decode_glyph(str, offset, &indices[0]);
            glyph = &((WidthGlyph *)mp_active_glyphs[0])[indices[0]];
            width = (f32)((glyph->metrics >> 23) & 0x3F) * scale;
            bearing = (f32)(s32)(((glyph->pageAndKerning >> 25) + 2) & 0xFC) * quarterScale;
            spacing = (f32)(((glyph->metrics >> 29) + 2) & 0xFC);
            penX += width - bearing;
            advance = (kern + spacing) * quarterScale;
            if (offset != len - 1) {
                s32 nextIndex;
                mp_decode_glyph(str, offset + 1, &indices[1]);
                nextIndex = indices[1];
                if (nextIndex >= 0x10) {
                    f32 nextX;
                    if (glyph->pageAndKerning & 0xFFF0) {
                        WidthKernPair *pairs = (WidthKernPair *)((u8 *)mp_active_kerning + ((glyph->pageAndKerning >> 2) & 0x3FFC));
                        s32 adjustment;
                        nextX = penX + advance;
                        if (pairs != 0) {
                            s32 pairIndex;
                            for (pairIndex = 0; pairs[pairIndex].end == 0; pairIndex++) {
                                if (pairs[pairIndex].nextGlyph == nextIndex) { adjustment = pairs[pairIndex].adjustment; goto done; }
                            }
                        }
                        adjustment = 0;
                    done:
                        kern = (f32)adjustment;
                        kern = kern * quarterScale;
                    } else {
                        nextX = penX + advance;
                        kern = 0.0f;
                    }
                    penX = nextX;
                }
            }
        }
    }
    return (s32)(penX - firstBearing);
}
/* localdecomp:end mp_text_width */
