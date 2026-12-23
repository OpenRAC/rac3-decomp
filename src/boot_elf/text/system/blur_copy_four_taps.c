#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/blur_copy_four_taps.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3D6C70.c's earlier functions (tools/port_from_us.py) */
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 screen_effect_width;
extern s32 screen_effect_height;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern void blur_buffer(s32, s32, s32, s32, s32);
extern void blur_buffer(s32, s32, s32, s32, s32);
extern void blur_buffer(s32, s32, s32, s32, s32);

/* localdecomp:start func_003D7C98 */
/* Draws one buffer into another four times with four texture rectangles and additive blending at
   alpha 0x32 each, the first pass overwriting: a four-tap blur when the rectangles differ by a
   texel. */
void blend_four_samples(long **packet, s32 src, s32 src_width, s32 src_height, s32 src_buffer_width, s32 tex_log2_width, s32 tex_log2_height, s32 dest, s32 dest_width, s32 dest_height, s32 dest_buffer_width, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1, s32 u2, s32 v2, s32 u3, s32 v3, s32 u4, s32 v4, s32 u5, s32 v5, s32 u6, s32 v6, s32 u7, s32 v7) {
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(dest_width - 1) << 16) | ((long)(dest_height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (src >> 8) | ((long)src_buffer_width << 14) | ((long)tex_log2_width << 26) | ((long)tex_log2_height << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (dest >> 13) | ((long)dest_buffer_width << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x32000000A8UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u0, v0, x1, y1, u1, v1);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x3200000068UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u2, v2, x1, y1, u3, v3);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u4, v4, x1, y1, u5, v5);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u6, v6, x1, y1, u7, v7);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D7C98 */
