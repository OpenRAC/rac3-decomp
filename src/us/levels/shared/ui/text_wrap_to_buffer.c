#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L22_003B6220 */
extern void func_00389920(s32);
extern s32 font_string_width_us(u8 *, s32, f32);
extern u8 guise_talk_text_buffer_us[];
extern s32 guise_talk_line_max_width_us;
__asm__(".extern D_L22_001DE558, 4");

/* Copies the string a0 into the buffer `guise_talk_text_buffer_us` (up to 255 chars), measuring character widths
 * and replacing the last space before a line overflows with a 1 byte as a line break. */
#ifdef VERSION_ASIA
/* A character with bit 7 set is two bytes long. A space ends a line only when the byte before it
 * is not the first byte of such a character. */
void text_wrap_to_buffer_us(u8 *a0) {
    s32 width = 0;
    u8 *start;
    u8 *p;
    s32 search;
    u32 wide;
    s32 over;
    u8 c;
    u8 *out;
    u8 *end;

    func_00389920(1);
    p = start = a0;
    width = 0;
    out = guise_talk_text_buffer_us;
    end = out + 0xFF;
    while ((c = *p) != 0 && out != end) {
        *out = c;
wide = c & 0x80;
over = end < out;
        if (c & 0x80) {
            if (out <= end) {
                out[1] = p[1];
            }
            if (*out & 0x80) {
                if (out < end) {
                    out[2] = 0;
                }
            } else if (out <= end) {
                out[1] = 0;
            }
        } else if (out <= end) {
            out[1] = 0;
        }
        if (font_string_width_us(out, (*out & 0x80) ? 2 : 1, 1.0f) <= 20) {
            width += font_string_width_us(out, (*out & 0x80) ? 2 : 1, 1.0f);
        } else {
            width += 20;
        }
        if (guise_talk_line_max_width_us < width) {
            while (search) {
                if (p == start) {
                    search = 0;
                } else if (*p == ' ' && !(p[-1] & 0x80)) {
                    search = 0;
                } else {
                    p--;
                    out--;
                }
            }
            if (p == start) {
                break;
            }
            width = 0;
            *out = 1;
        }
        if (*out & 0x80) {
            out++;
            p++;
        }
        p++;
        out++;
    }
    *out = 0;
}
#else
void text_wrap_to_buffer_us(u8 *a0) {
    u8 *p;
    u8 *start;
    s32 width;
    u8 *out;
    u8 *end;

    func_00389920(1);
    p = a0;
    start = p;
    width = 0;
    out = guise_talk_text_buffer_us;
    end = out + 0xFF;
    for (; *p != 0 && out != end; out++) {
        *out = *p;
        if (out <= end) {
            out[1] = 0;
        }
        if (font_string_width_us(out, 1, 1.0f) <= 20) {
            width += font_string_width_us(out, 1, 1.0f);
        } else {
            width += 20;
        }
        if (guise_talk_line_max_width_us < width) {
            if (*p != ' ') {
                if (p == start) {
                    *out = 0;
                    return;
                }
                do {
                    p--;
                    out--;
                } while (*p != ' ' && p != start);
            }
            width = 0;
            if (p == start) {
                break;
            }
            *out = 1;
            p++;
        } else {
            p++;
        }
    }
    *out = 0;
}
#endif
/* localdecomp:end func_L22_003B6220 */
