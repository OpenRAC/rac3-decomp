#include "common.h"
#include "names/frontbin.h"
#include "structs/text_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 *current_font_tables[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E3C0 */
extern u8 font_colour_codes_enabled;
/* Sets `font_colour_codes_enabled`, which enables the color control codes (bytes 8 to 15) in drawn strings. */
void font_set_color_codes(s32 enabled) { font_colour_codes_enabled = enabled; }
/* localdecomp:end func_0038E3C0 */

/* localdecomp:start func_0038E3C8 */
/* Returns the height in pixels of the first len characters of str at the given scale: the lowest
   bottom edge of any glyph, counting its vertical offset. */
s32 font_string_height(u8 *str, s32 len, f32 scale) {
    s32 i = 0;
    s32 more = 1;
    f32 max_bottom = 0.0f;
    s32 code = 0;
    for (; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else {
            f32 glyph_height, y_offset, bottom;
            i += font_decode_char(str, i, &code);
            glyph_height = (f32)((((FontGlyph *)current_font_tables[0])[code].metrics >> 17) & 0x3F) * scale;
            y_offset = (f32)((((FontGlyph *)current_font_tables[0])[code].metrics >> 9) & 0xFF) * scale;
            bottom = glyph_height + y_offset * 0.25f;
            if (max_bottom < bottom) max_bottom = bottom;
        }
    }
    return (s32)max_bottom;
}
/* localdecomp:end func_0038E3C8 */


/* localdecomp:start func_0038E548 */
/* Returns the width in pixels of the first len characters of str in the current font at the
   given scale, including kerning and spacing. */
s32 font_string_width(u8 *str, s32 len, f32 scale) {
    s32 codes[2];
    f32 quarter_scale = scale * 0.25f;
    s32 i;
    s32 more;
    f32 kern;
    f32 width;
    f32 left_edge;
    codes[0] = 0;
    codes[1] = 0;
    font_decode_char(str, 0, &codes[0]);
    kern = 0.0f;
    left_edge = (f32)(-(s32)(((FontGlyph *)current_font_tables[0])[codes[0]].page_and_kerning >> 25)) * quarter_scale;
    width = 0.0f;
    more = 1;
    i = 0;
    for (; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else {
            FontGlyph *glyph;
            f32 w, bearing, spacing, advance;
            i += font_decode_char(str, i, &codes[0]);
            glyph = &((FontGlyph *)current_font_tables[0])[codes[0]];
            w = (f32)((glyph->metrics >> 23) & 0x3F) * scale;
            bearing = (f32)(s32)(((glyph->page_and_kerning >> 25) + 2) & 0xFC) * quarter_scale;
            spacing = (f32)(((glyph->metrics >> 29) + 2) & 0xFC);
            width += w - bearing;
            advance = (kern + spacing) * quarter_scale;
            if (i != len - 1) {
                s32 next_code;
                font_decode_char(str, i + 1, &codes[1]);
                next_code = codes[1];
                if (next_code >= 0x10) {
                    f32 t;
                    if (glyph->page_and_kerning & 0xFFF0) {
                        FontKerningPair *pairs = (FontKerningPair *)((u8 *)current_font_tables[1] + ((glyph->page_and_kerning >> 2) & 0x3FFC));
                        s32 r;
                        t = width + advance;
                        if (pairs != 0) {
                            s32 j;
                            for (j = 0; pairs[j].end == 0; j++) {
                                if (pairs[j].ch == next_code) { r = pairs[j].adj; goto done; }
                            }
                        }
                        r = 0;
                    done:
                        kern = (f32)r;
                        kern = kern * quarter_scale;
                    } else {
                        t = width + advance;
                        kern = 0.0f;
                    }
                    width = t;
                }
            }
        }
    }
    return (s32)(width - left_edge);
}
/* localdecomp:end func_0038E548 */
