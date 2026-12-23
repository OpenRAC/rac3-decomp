#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_set_color_codes.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 *current_font_tables[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E3C0 */
extern u8 font_colour_codes_enabled;
/* Sets `font_colour_codes_enabled`, which enables the color control codes (bytes 8 to 15) in drawn strings. */
void font_set_color_codes(s32 enabled) { font_colour_codes_enabled = enabled; }
/* localdecomp:end func_0038E3C0 */

typedef struct { u32 w0; u32 w4; } FontGlyph;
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
            glyph_height = (f32)((((FontGlyph *)current_font_tables[0])[code].w4 >> 17) & 0x3F) * scale;
            y_offset = (f32)((((FontGlyph *)current_font_tables[0])[code].w4 >> 9) & 0xFF) * scale;
            bottom = glyph_height + y_offset * 0.25f;
            if (max_bottom < bottom) max_bottom = bottom;
        }
    }
    return (s32)max_bottom;
}
/* localdecomp:end func_0038E3C8 */

/* Candidate for `font_string_width` (frontbin, PAL).
   Base: the US draft (rac3-uya-decomp func_00389D18).
   PAL differences so far:
     - the kernel table base is read through `current_font_tables`[1] (the same word as
       `font_current_kerning`, but an array element, so the compiler addresses it with
       lui/lw like retail instead of a $gp-relative load),
     - the inner "k" search loop is restructured. */

/* localdecomp:start func_0038E548 */
typedef struct { u32 w0; u32 w4; } E_389D18;
typedef struct { s16 ch; s8 adj; u8 end; } FontKerningPair;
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
    left_edge = (f32)(-(s32)(((E_389D18 *)current_font_tables[0])[codes[0]].w0 >> 25)) * quarter_scale;
    width = 0.0f;
    more = 1;
    i = 0;
    for (; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else {
            E_389D18 *glyph;
            f32 w, bearing, spacing, advance;
            i += font_decode_char(str, i, &codes[0]);
            glyph = &((E_389D18 *)current_font_tables[0])[codes[0]];
            w = (f32)((glyph->w4 >> 23) & 0x3F) * scale;
            bearing = (f32)(s32)(((glyph->w0 >> 25) + 2) & 0xFC) * quarter_scale;
            spacing = (f32)(((glyph->w4 >> 29) + 2) & 0xFC);
            width += w - bearing;
            advance = (kern + spacing) * quarter_scale;
            if (i != len - 1) {
                s32 next_code;
                font_decode_char(str, i + 1, &codes[1]);
                next_code = codes[1];
                if (next_code >= 0x10) {
                    f32 t;
                    if (glyph->w0 & 0xFFF0) {
                        FontKerningPair *pairs = (FontKerningPair *)((u8 *)current_font_tables[1] + ((glyph->w0 >> 2) & 0x3FFC));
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
