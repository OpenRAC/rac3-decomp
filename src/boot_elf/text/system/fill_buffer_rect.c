#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/fill_buffer_rect.h"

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

/* localdecomp:start func_003D72A0 */
/* Draws a flat rectangle of color (r, g, b, a) into the frame buffer at address dest: sets the
   scissor and frame registers, draws one sprite from (x0, y0) to (x1, y1) and flushes the
   texture cache. */
void clear_effect_rectangle(long **packet, s32 dest, s32 width, s32 height, s32 buffer_width, s32 x0, s32 y0, s32 x1, s32 y1, s32 r, s32 g, s32 b, s32 a) {
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (dest >> 13) | ((long)buffer_width << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x4400000000008001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x306;
    *(*packet)++ = r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24);
    *(*packet)++ = x0 | ((long)y0 << 16);
    *(*packet)++ = x1 | ((long)y1 << 16);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D72A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D7430);

/* localdecomp:start func_003D7438 */
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* Draws a texture rectangle into another buffer: sets the scissor, texture and frame registers
   for the given source and destination, then draws columns of textured sprites and flushes the
   texture cache. */
void emit_buffer_copy(long **packet, s32 src, s32 src_width, s32 src_height, s32 src_buffer_width, s32 tex_log2_width, s32 tex_log2_height, s32 dest, s32 dest_width, s32 dest_height, s32 dest_buffer_width, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1) {
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(dest_width - 1) << 16) | ((long)(dest_height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (src >> 8) | ((long)src_buffer_width << 14) | ((long)tex_log2_width << 26) | ((long)tex_log2_height << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (dest >> 13) | ((long)dest_buffer_width << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    emit_textured_rect_strips(packet, x0, y0, u0, v0, x1, y1, u1, v1);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D7438 */
