#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_layout_text_box(void *arg, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long arg6);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_text_box */
/* mp_init_text_box: Store the four bounds, anchor position, line height and flags in box. Clear
   its measured size and subpixel offsets. */
void mp_init_text_box(s16 *box, s32 top, s32 bottom, s32 left, s32 right, s32 x, s32 y, s32 lineHeight, s32 flags) {
    box[0] = top;
    box[1] = bottom;
    box[2] = left;
    box[3] = right;
    box[4] = x;
    box[5] = y;
    box[8] = lineHeight;
    box[9] = flags;
    box[6] = 0;
    box[7] = 0;
    box[10] = 0;
    box[11] = 0;
}
/* localdecomp:end mp_init_text_box */

/* localdecomp:start mp_layout_text_box */
typedef struct {
    s16 top;    /* 0x00 */
    s16 bottom; /* 0x02 */
    s16 left;   /* 0x04 */
    s16 right;  /* 0x06 */
    s16 x;      /* 0x08 */
    s16 y;      /* 0x0A */
    s16 maxWidth;   /* 0x0C */
    s16 height; /* 0x0E */
    s16 lineHeight;  /* 0x10 */
    u16 flags;  /* 0x12 */
    s16 dx;     /* 0x14 */
    s16 dy;     /* 0x16 */
    s16 shadowX;    /* 0x18 */
    s16 shadowY;    /* 0x1A */
} TextBox;
typedef struct { u32 pageAndKerning; u32 metrics; } LayoutGlyph;
typedef struct { s16 nextGlyph; s8 adjustment; u8 end; } LayoutKernPair;

extern s32 mp_decode_glyph(u8 *p, s32 off, s32 *out);
extern s32 mp_text_width(u8 *, s32, f32);
extern void mp_font_print(f32 x, f32 y, s32 a, s32 b, s32 c, f32 sx, f32 sy, s32 d, s32 e, f32 f, f32 g, unsigned long h);
extern void mp_set_scissor(s32, s32, s32, s32);

extern s32 mp_current_mode;
extern s32 mp_screen_width, mp_screen_height, mp_half_screen_width, mp_half_screen_height;
__asm__(".extern mp_screen_width, 16");
__asm__(".extern mp_screen_height, 16");
__asm__(".extern mp_half_screen_width, 16");
__asm__(".extern mp_half_screen_height, 16");
extern s32 mp_active_glyphs;
__asm__(".extern mp_active_glyphs, 16");
extern u8 *mp_active_kerning;
__asm__(".extern mp_active_kerning, 16");
extern s32 mp_text_line_count;
extern s16 mp_cached_line_starts[] __attribute__((section(".sdata")));
__asm__(".extern mp_cached_line_starts, 24");
extern s16 mp_cached_line_ends[] __attribute__((section(".sdata")));
__asm__(".extern mp_cached_line_ends, 24");
extern s16 mp_cached_line_colors[] __attribute__((section(".sdata")));
__asm__(".extern mp_cached_line_colors, 24");
extern s16 mp_cached_line_widths[] __attribute__((section(".sdata")));
__asm__(".extern mp_cached_line_widths, 24");
extern u8 mp_font_pixel_snap;
__asm__(".extern mp_font_pixel_snap, 1");
extern u8 mp_preserve_text_colours;
__asm__(".extern mp_preserve_text_colours, 1");
extern u8 mp_text_colors_enabled;
__asm__(".extern mp_text_colors_enabled, 1");
extern s32 mp_text_colors[] __attribute__((section(".sdata")));
__asm__(".extern mp_text_colors, 4");
extern s32 mp_text_layout_cache_mode;
__asm__(".extern mp_text_layout_cache_mode, 4");
extern u8 mp_fit_text_box;
__asm__(".extern mp_fit_text_box, 1");

/* mp_layout_text_box: Wrap text up to len bytes within the supplied bounds at the requested
   scales. Record the fitted size and draw visible lines with the text and shadow colours unless
   measuring only. */
void mp_layout_text_box(void *box, f32 scaleX, f32 scaleY, long color, char *text, s32 len, unsigned long shadowColor) {
    TextBox *layout = (TextBox *)box;
    u8 *bytes = (u8 *)text;
    s16 starts[504];
    s16 ends[504];
    s16 colors[504];
    s32 glyphIndex;
    s32 nextIndex;
    f32 quarterScale;
    f32 kern;
    s32 width;
    s32 fitted;
    s32 previousLines;
    s32 originalWidth;
    s32 lineCount;
    s32 colorIndex;
    f32 lastWidth;
    s32 done;
    s32 first = 1;
    s32 line;
    s32 saveIndex;
    s32 restoreIndex;
    s32 y;

    quarterScale = scaleX * 0.25f;
    kern = 0.0f;
    glyphIndex = 0;
    /* Flag 0x10 leaves clipping to the caller. */
    if (mp_current_mode != 1 && !(layout->flags & 0x10)) {
        s32 originX = (s32)((f32)mp_half_screen_width - (f32)mp_screen_width * 0.5f);
        s32 offsetOrBearing = (s32)((f32)mp_half_screen_height - (f32)mp_screen_height * 0.5f);
        mp_set_scissor(layout->left + originX, layout->right - 1 + originX, layout->top + offsetOrBearing, layout->bottom - 1 + offsetOrBearing);
    }
    mp_preserve_text_colours = 1;
    if ((u8)(layout->flags ^ 1) & 1) {
        width = layout->right - layout->x;
    } else {
        s32 rightOrKern = layout->right - layout->x;
        s32 leftSpace = layout->x - layout->left;
        if (rightOrKern < leftSpace) leftSpace = rightOrKern;
        width = leftSpace * 2;
    }
    fitted = mp_fit_text_box;
    previousLines = 0;
    originalWidth = width;
    lineCount = 0;
    colorIndex = 0;
    lastWidth = 0.0f;
    while (mp_text_layout_cache_mode != 2) {
        s32 scanning;
        s32 offset;
        lineCount = 0;
        scanning = 1;
        first = 1;
        for (offset = 0; scanning && offset != len; offset++) {
            if (bytes[offset] == 0) {
                scanning = 0;
            } else if (lineCount >= 499) {
                scanning = 0;
            } else {
                f32 penX;
                s32 breakAt;
                s32 resume;
                s32 nextOffset;
                starts[lineCount] = offset;
                nextOffset = lineCount + 1;
                colors[lineCount] = colorIndex;
                penX = 0.0f;
                breakAt = offset;
                resume = 1;
                while (penX < (f32)width) {
                    u8 code;
                    if (bytes[offset] == ' ' || bytes[offset] < 0x10) breakAt = offset;
                    if (mp_text_colors_enabled != 0 && (u8)(bytes[offset] - 8) < 8) colorIndex = bytes[offset] - 8;
                    code = bytes[offset];
                    if (code == 0) {
                        scanning = 0;
                        resume = 0;
                        offset--;
                    } else if (code == 1) {
                        resume = 0;
                        offset--;
                    } else {
                        LayoutGlyph *glyph;
                        s32 following;
                        offset += mp_decode_glyph(bytes, offset, &glyphIndex);
                        glyph = (LayoutGlyph *)(glyphIndex * 8 + mp_active_glyphs);
                        if (glyph->metrics & 0x1F800000) {
                            f32 offsetOrBearing = (f32)(s32)(((glyph->pageAndKerning >> 25) + 2) & 0xFC) * quarterScale;
                            f32 advance = (kern + (f32)(((glyph->metrics >> 29) + 2) & 0xFC)) * quarterScale + (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;
                            f32 measuredWidth = (f32)((glyph->metrics >> 23) & 0x3F) * scaleX;
                            if (first) {
                                first = 0;
                            } else {
                                penX -= offsetOrBearing;
                            }
                            if (offset != len) {
                                mp_decode_glyph(bytes, offset + 1, &nextIndex);
                                following = nextIndex;
                                if (following != 0) {
                                    penX += advance + kern;
                                    if (glyph->pageAndKerning & 0xFFF0) {
                                        LayoutKernPair *pairs = (LayoutKernPair *)(mp_active_kerning + ((glyph->pageAndKerning >> 2) & 0x3FFC));
                                        s32 rightOrKern;
                                        if (pairs != 0) {
                                            s32 pairIndex;
                                            for (pairIndex = 0; pairs[pairIndex].end == 0; pairIndex++) {
                                                if (pairs[pairIndex].nextGlyph == following) {
                                                    rightOrKern = pairs[pairIndex].adjustment;
                                                    goto found;
                                                }
                                            }
                                        }
                                        rightOrKern = 0;
                                    found:
                                        kern = (f32)rightOrKern;
                                        kern = kern * quarterScale;
                                    } else {
                                        kern = 0.0f;
                                    }
                                } else {
                                    penX += measuredWidth;
                                }
                            } else {
                                penX += measuredWidth;
                            }
                        }
                    }
                    offset++;
                    if (!resume) break;
                }
                if (mp_text_colors_enabled != 0 && (f32)width <= penX) {
                    if (glyphIndex >= 8) {
                        if (glyphIndex <= 15) colorIndex = glyphIndex - 8;
                    }
                }
                ends[lineCount] = breakAt;
                if (ends[lineCount] == starts[lineCount]) {
                    if (penX < (f32)width) {
                        ends[lineCount] = offset;
                    } else if (ends[lineCount] + 1 < offset) {
                        ends[lineCount] = offset - 2;
                    } else if (ends[lineCount] < offset) {
                        ends[lineCount] = offset - 1;
                    } else {
                        ends[lineCount] = offset;
                    }
                }
                offset = ends[lineCount];
                if (bytes[offset] == ' ' || bytes[offset] < 0x10) ends[lineCount]--;
                lineCount = nextOffset;
                lastWidth = penX;
            }
        }
        done = 0;
        if (fitted == 0 && lineCount >= 2) {
            if (previousLines == 0) {
                if (lastWidth < (f32)(width >> 2)) {
                    previousLines = lineCount;
                    done = 1;
                    width -= (width - (s32)lastWidth) / (lineCount + 1);
                }
            } else if (previousLines < lineCount) {
                done = 1;
                width = originalWidth;
                fitted = 1;
            }
        }
        if (!done) break;
    }
    if (mp_text_layout_cache_mode != 0) {
        if (mp_text_layout_cache_mode == 1) {
            mp_text_line_count = lineCount;
            for (saveIndex = 0; saveIndex < lineCount && saveIndex < 12; saveIndex++) {
                mp_cached_line_starts[saveIndex] = starts[saveIndex];
                mp_cached_line_ends[saveIndex] = ends[saveIndex];
                mp_cached_line_colors[saveIndex] = colors[saveIndex];
            }
        } else {
            lineCount = mp_text_line_count;
            for (restoreIndex = 0; restoreIndex < lineCount && restoreIndex < 12; restoreIndex++) {
                starts[restoreIndex] = mp_cached_line_starts[restoreIndex];
                ends[restoreIndex] = mp_cached_line_ends[restoreIndex];
                colors[restoreIndex] = mp_cached_line_colors[restoreIndex];
            }
        }
    }
    layout->maxWidth = 0;
    layout->height = lineCount * layout->lineHeight;
    y = layout->y;
    if (layout->flags & 2) y -= layout->height >> 1;
    for (line = 0; line < lineCount; line++, y += layout->lineHeight) {
        s32 lineBytes;
        s32 measuredWidth;
        if (y + layout->lineHeight < layout->top) continue;
        if (layout->bottom < y) break;
        lineBytes = ends[line] - starts[line] + 1;
        if (len > 0 && len < lineBytes) lineBytes = len;
        measuredWidth = 0;
        if (mp_text_layout_cache_mode != 2) measuredWidth = mp_text_width(bytes + starts[line], lineBytes, scaleX);
        if (mp_text_layout_cache_mode != 0) {
            if (mp_text_layout_cache_mode == 1) {
                mp_cached_line_widths[line] = measuredWidth;
            } else {
                measuredWidth = mp_cached_line_widths[line];
            }
        }
        if (layout->maxWidth < measuredWidth) layout->maxWidth = measuredWidth;
        /* Bit 2 requests measurement without drawing. */
        if (!(layout->flags & 4)) {
            f32 drawX;
            f32 drawY;
            u16 flags;
            u8 savedSnap;
            mp_text_colors[0] = color;
            drawY = (f32)y;
            flags = layout->flags;
            drawX = (f32)layout->x;
            if (flags & 1) drawX -= (f32)(measuredWidth >> 1);
            savedSnap = mp_font_pixel_snap;
            if (flags & 8) {
                drawX += (f32)layout->dx * 0.0625f;
                drawY += (f32)layout->dy * 0.0625f;
                mp_font_pixel_snap = 0;
            }
            mp_font_print(drawX, drawY, mp_text_colors[colors[line]], (s32)(bytes + starts[line]), lineBytes, scaleX, scaleY, 0, (layout->flags >> 5) & 1,
                          (f32)layout->shadowX, (f32)layout->shadowY, shadowColor);
            mp_font_pixel_snap = savedSnap;
        }
        if (len > 0) {
            len -= lineBytes;
            if (len <= 0) break;
        }
    }
    mp_preserve_text_colours = 0;
    if (mp_current_mode != 1 && !(layout->flags & 0x10)) {
        mp_set_scissor(0, mp_screen_width - 1, 0, mp_screen_height - 1);
    }
    mp_text_layout_cache_mode = 0;
}
/* localdecomp:end mp_layout_text_box */

LINKER_REMNANT("asm/mp_core/remnants", func_00282E48);
