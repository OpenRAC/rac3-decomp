#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);

/* localdecomp:start func_003D6EE8 */
/* Appends a single-color rectangle drawn into the off-screen buffer at buffer_addr, scissored to
   width by height. */
void func_003D6EE8(long **packet, s32 buffer_addr, s32 width, s32 height, s32 buffer_pages, s32 x0, s32 y0, s32 x1, s32 y1, s32 red, s32 green, s32 blue, s32 alpha) {
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (buffer_addr >> 13) | ((long)buffer_pages << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x4400000000008001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x306;
    *(*packet)++ = red | ((long)green << 8) | ((long)blue << 16) | ((long)alpha << 24);
    *(*packet)++ = x0 | ((long)y0 << 16);
    *(*packet)++ = x1 | ((long)y1 << 16);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D6EE8 */

LINKER_REMNANT("asm/remnants", func_003D7078);

/* localdecomp:start func_003D7080 */
extern void func_003D6AE0(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* Appends a textured rectangle drawn into an off-screen buffer: sets the scissor, texture and
   destination, then draws strips. */
void func_003D7080(long **packet, s32 tex_addr, s32 a2, s32 a3, s32 tex_pages, s32 tex_log_w, s32 tex_log_h, s32 dest_addr, s32 dest_width, s32 dest_height, s32 dest_pages, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1) {
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(dest_width - 1) << 16) | ((long)(dest_height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (tex_addr >> 8) | ((long)tex_pages << 14) | ((long)tex_log_w << 26) | ((long)tex_log_h << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (dest_addr >> 13) | ((long)dest_pages << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    func_003D6AE0(packet, x0, y0, u0, v0, x1, y1, u1, v1);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D7080 */
