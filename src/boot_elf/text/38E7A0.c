#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
extern s32 D_001D55C8;
extern s32 *D_001D55C4[];

/* localdecomp:start func_0038E7A0 */
extern u8 D_001D5B42;
/* Enables or disables the in-string color codes (bytes 8 to 15) used by the text drawing
   functions. */
void func_0038E7A0(s32 enabled) { D_001D5B42 = enabled; }
/* localdecomp:end func_0038E7A0 */

typedef struct { u32 w0; u32 w4; } E_389B98;
/* localdecomp:start func_0038E7A8 */
/* Returns the height in pixels of up to len bytes of a string at the given scale: the largest
   glyph height plus a quarter of its vertical offset. */
s32 func_0038E7A8(u8 *str, s32 len, f32 scale) {
    s32 i = 0;
    s32 ok = 1;
    f32 tallest = 0.0f;
    s32 code = 0;
    for (; ok && i != len; i++) {
        if (str[i] == 0) {
            ok = 0;
        } else {
            f32 glyph_height, y_offset, extent;
            i += func_0038E488(str, i, &code);
            glyph_height = (f32)((((E_389B98 *)D_001D55C4[0])[code].w4 >> 17) & 0x3F) * scale;
            y_offset = (f32)((((E_389B98 *)D_001D55C4[0])[code].w4 >> 9) & 0xFF) * scale;
            extent = glyph_height + y_offset * 0.25f;
            if (tallest < extent) tallest = extent;
        }
    }
    return (s32)tallest;
}
/* localdecomp:end func_0038E7A8 */

extern s32 D_001D55C8;
extern s32 *D_001D55C4[];
typedef struct { u32 w0; u32 w4; } E_389D18;
typedef struct { s16 ch; s8 adj; u8 end; } K_389D18;
/* localdecomp:start func_0038E928 */
__asm__(".extern D_001D55C8, 16");
extern s32 func_0038E488(u8 *p, s32 off, s32 *out);
/* Returns the width in pixels of up to len bytes of a string at the given scale, including glyph
   spacing and kerning pairs. */
s32 func_0038E928(u8 *str, s32 len, f32 scale) {
    s32 codes[2];
    f32 quarter_scale = scale * 0.25f;
    s32 i;
    s32 more;
    f32 kern;
    f32 x;
    f32 left_edge;
    codes[0] = 0;
    codes[1] = 0;
    func_0038E488(str, 0, &codes[0]);
    kern = 0.0f;
    left_edge = (f32)(-(s32)(((E_389D18 *)D_001D55C4[0])[codes[0]].w0 >> 25)) * quarter_scale;
    x = 0.0f;
    more = 1;
    i = 0;
    for (; more && i != len; i++) {
        if (str[i] == 0) {
            more = 0;
        } else {
            E_389D18 *glyph;
            f32 glyph_width, bearing, spacing, advance;
            i += func_0038E488(str, i, &codes[0]);
            glyph = &((E_389D18 *)D_001D55C4[0])[codes[0]];
            glyph_width = (f32)((glyph->w4 >> 23) & 0x3F) * scale;
            bearing = (f32)(s32)(((glyph->w0 >> 25) + 2) & 0xFC) * quarter_scale;
            spacing = (f32)(((glyph->w4 >> 29) + 2) & 0xFC);
            x += glyph_width - bearing;
            advance = (kern + spacing) * quarter_scale;
            if (i != len - 1) {
                s32 next_code;
                func_0038E488(str, i + 1, &codes[1]);
                next_code = codes[1];
                if (next_code >= 0x10) {
                    f32 next_x;
                    if (glyph->w0 & 0xFFF0) {
                        K_389D18 *kern_list = (K_389D18 *)((u8 *)D_001D55C8 + ((glyph->w0 >> 2) & 0x3FFC));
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
