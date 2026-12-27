#include "common.h"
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
/* localdecomp:end func_L22_003B6220 */
