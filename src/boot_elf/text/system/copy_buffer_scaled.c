#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/copy_buffer_scaled.h"
#include "vu0.h"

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

/* localdecomp:start func_003D7668 */
#include "vu0.h"
/* Copies the buffer at src, scaled, into the buffer at dest: derives the texture size exponents
   and draws it with copy_buffer_rect from a 9.5-pixel origin. */
void copy_buffer_scaled(u8 **packet, s32 src, s32 src_width, s32 src_height, s32 dest, s32 dest_width, s32 dest_height) {
    s32 log2_width, log2_height;
    s32 u_end, v_end, x_end, y_end;
    s32 x_start, y_start;
    u_end = src_width << 4;
    v_end = src_height << 4;
    x_end = (dest_width << 4) + 0x98;
    y_end = (dest_height << 4) + 0x98;
    x_start = 0x98;
    y_start = 0x98;
    src_width = (src_width > 0x3F) ? src_width : 0x40;
    src_height = (src_height > 0x3F) ? src_height : 0x40;
    dest_width = (dest_width > 0x3F) ? dest_width : 0x40;
    dest_height = (dest_height > 0x3F) ? dest_height : 0x40;
    if (src_width & (src_width - 1)) {
        log2_width = 0x1F - plzcw_asm(src_width);
    } else {
        log2_width = 0x1E - plzcw_asm(src_width);
    }
    if (src_height & (src_height - 1)) {
        log2_height = 0x1F - plzcw_asm(src_height);
    } else {
        log2_height = 0x1E - plzcw_asm(src_height);
    }
    emit_buffer_copy((long **)packet, src, src_width, src_height, src_width >> 6, log2_width, log2_height, dest, dest_width, dest_height, dest_width >> 6, x_start, y_start,
                  x_end, y_end, 0, 0, u_end, v_end);
}
/* localdecomp:end func_003D7668 */

/* localdecomp:start func_003D7790 */
/* Blurs a buffer by drawing it into a second buffer and back again, the return pass sampling one
   texel further along, so that neighbouring texels are filtered together. */
void blur_buffer(s32 packet_ptr, s32 buffer, s32 width, s32 height, s32 temp_buffer) {
    long **packet = (long **)packet_ptr;
    s32 log2_width, log2_height;
    s32 ow, oh, sw, sh, ow1, oh1;
    sw = width << 4;
    ow = sw + 0xA0;
    sh = height << 4;
    ow1 = (width + 1) << 4;
    oh = sh + 0xA0;
    oh1 = (height + 1) << 4;
    width = (width > 0x3F) ? width : 0x40;
    height = (height > 0x3F) ? height : 0x40;
    if (width & (width - 1)) {
        log2_width = 0x1F - plzcw_asm(width);
    } else {
        log2_width = 0x1E - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        log2_height = 0x1F - plzcw_asm(height);
    } else {
        log2_height = 0x1E - plzcw_asm(height);
    }
    *(*packet)++ = 0x5000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (buffer >> 8) | ((long)(width >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (temp_buffer >> 13) | ((long)(width >> 6) << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x60;
    *(*packet)++ = 0x15;
    *(*packet)++ = 5;
    *(*packet)++ = 9;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    emit_textured_rect_strips(packet, 0xA0, 0xA0, 0, 0, ow, oh, sw, sh);
    *(*packet)++ = 0x1000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (temp_buffer >> 8) | ((long)(width >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (buffer >> 13) | ((long)(width >> 6) << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    emit_textured_rect_strips(packet, 0xA0, 0xA0, 0x10, 0x10, ow, oh, ow1, oh1);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D7790 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D7C00);

/* localdecomp:start func_003D7C08 */
extern void blur_buffer(s32, s32, s32, s32, s32);
 
/* Blurs a 256x256 buffer through a temporary buffer (see blur_buffer). */
void blur_buffer_256(s32 packet_ptr, s32 buffer, s32 temp_buffer) {
    blur_buffer(packet_ptr, buffer, 0x100, 0x100, temp_buffer);
}
/* localdecomp:end func_003D7C08 */

/* localdecomp:start func_003D7C30 */
extern void blur_buffer(s32, s32, s32, s32, s32);
 
/* Blurs a 128x128 buffer through a temporary buffer (see blur_buffer). */
void blur_buffer_128(s32 packet_ptr, s32 buffer, s32 temp_buffer) {
    blur_buffer(packet_ptr, buffer, 0x80, 0x80, temp_buffer);
}
/* localdecomp:end func_003D7C30 */

/* localdecomp:start func_003D7C58 */
extern void blur_buffer(s32, s32, s32, s32, s32);
 
/* Blurs a 64x64 buffer through a temporary buffer (see blur_buffer). */
void blur_buffer_64(s32 packet_ptr, s32 buffer, s32 temp_buffer) {
    blur_buffer(packet_ptr, buffer, 0x40, 0x40, temp_buffer);
}
/* localdecomp:end func_003D7C58 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D7C80);
