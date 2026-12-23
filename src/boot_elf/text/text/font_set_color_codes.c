#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/font_set_color_codes.h"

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
extern s32 font_current_kerning;
extern s32 *font_current_glyphs[];

/* localdecomp:start func_0038E7A0 */
extern u8 font_colour_codes_enabled;
/* Enables or disables the in-string color codes (bytes 8 to 15) used by the text drawing
   functions. */
void font_set_color_codes(s32 enabled) { font_colour_codes_enabled = enabled; }
/* localdecomp:end func_0038E7A0 */

typedef struct { u32 w0; u32 w4; } E_389B98;
/* localdecomp:start func_0038E7A8 */
/* Returns the height in pixels of up to len bytes of a string at the given scale: the largest
   glyph height plus a quarter of its vertical offset. */
s32 font_string_height(u8 *str, s32 len, f32 scale) {
    s32 i = 0;
    s32 ok = 1;
    f32 tallest = 0.0f;
    s32 code = 0;
    for (; ok && i != len; i++) {
        if (str[i] == 0) {
            ok = 0;
        } else {
            f32 glyph_height, y_offset, extent;
            i += font_decode_char(str, i, &code);
            glyph_height = (f32)((((E_389B98 *)font_current_glyphs[0])[code].w4 >> 17) & 0x3F) * scale;
            y_offset = (f32)((((E_389B98 *)font_current_glyphs[0])[code].w4 >> 9) & 0xFF) * scale;
            extent = glyph_height + y_offset * 0.25f;
            if (tallest < extent) tallest = extent;
        }
    }
    return (s32)tallest;
}
/* localdecomp:end func_0038E7A8 */

extern s32 font_current_kerning;
extern s32 *font_current_glyphs[];
typedef struct { u32 w0; u32 w4; } FontGlyph;
typedef struct { s16 ch; s8 adj; u8 end; } FontKerningPair;
/* localdecomp:start func_0038E928 */
__asm__(".extern D_001D55C8, 16");
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);
/* Returns the width in pixels of up to len bytes of a string at the given scale, including glyph
   spacing and kerning pairs. */
s32 font_string_width(u8 *str, s32 len, f32 scale) {
    s32 codes[2];
    f32 quarter_scale = scale * 0.25f;
    s32 i;
    s32 more;
    f32 kern;
    f32 x;
    f32 left_edge;
    codes[0] = 0;
    codes[1] = 0;
    font_decode_char(str, 0, &codes[0]);
    kern = 0.0f;
    left_edge = (f32)(-(s32)(((FontGlyph *)font_current_glyphs[0])[codes[0]].w0 >> 25)) * quarter_scale;
    x = 0.0f;
    more = 1;
    i = 0;
    for (; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else {
            FontGlyph *glyph;
            f32 glyph_width, bearing, spacing, advance;
            i += font_decode_char(str, i, &codes[0]);
            glyph = &((FontGlyph *)font_current_glyphs[0])[codes[0]];
            glyph_width = (f32)((glyph->w4 >> 23) & 0x3F) * scale;
            bearing = (f32)(s32)(((glyph->w0 >> 25) + 2) & 0xFC) * quarter_scale;
            spacing = (f32)(((glyph->w4 >> 29) + 2) & 0xFC);
            x += glyph_width - bearing;
            advance = (kern + spacing) * quarter_scale;
            if (i != len - 1) {
                s32 next_code;
                font_decode_char(str, i + 1, &codes[1]);
                next_code = codes[1];
                if (next_code >= 0x10) {
                    f32 next_x;
                    if (glyph->w0 & 0xFFF0) {
                        FontKerningPair *kern_list = (FontKerningPair *)((u8 *)font_current_kerning + ((glyph->w0 >> 2) & 0x3FFC));
                        s32 adjust;
                        next_x = x + advance;
                        if (kern_list != 0) {
                            s32 j;
                            for (j = 0; kern_list[j].end == 0; j++) {
                                if (kern_list[j].ch == next_code) { adjust = kern_list[j].adj; goto done; }
                            }
                        }
                        adjust = 0;
                    done:
                        kern = (f32)adjust;
                        kern = kern * quarter_scale;
                    } else {
                        next_x = x + advance;
                        kern = 0.0f;
                    }
                    x = next_x;
                }
            }
        }
    }
    return (s32)(x - left_edge);
}
/* localdecomp:end func_0038E928 */
