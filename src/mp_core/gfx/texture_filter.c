#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_scale_texture */
#include "vu0.h"
#include "vu0.h"
/* mp_scale_texture: Append a scaled copy between the source and target buffers using their
   pixel dimensions. Round the GS texture exponents up for non-power-of-two sizes. */
void mp_scale_texture(u8 **packet, s32 source, s32 width, s32 height, s32 target, s32 targetWidth, s32 targetHeight) {
    s32 widthLog2, heightLog2;
    s32 endU, endV, right, bottom;
    s32 left, top;
    endU = width << 4;
    endV = height << 4;
    right = (targetWidth << 4) + 0x98;
    bottom = (targetHeight << 4) + 0x98;
    left = 0x98;
    top = 0x98;
    width = (width > 0x3F) ? width : 0x40;
    height = (height > 0x3F) ? height : 0x40;
    targetWidth = (targetWidth > 0x3F) ? targetWidth : 0x40;
    targetHeight = (targetHeight > 0x3F) ? targetHeight : 0x40;
    if (width & (width - 1)) {
        widthLog2 = 0x1F - plzcw_asm(width);
    } else {
        widthLog2 = 0x1E - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        heightLog2 = 0x1F - plzcw_asm(height);
    } else {
        heightLog2 = 0x1E - plzcw_asm(height);
    }
    mp_emit_texture_copy((long **)packet, source, width, height, width >> 6, widthLog2, heightLog2, target, targetWidth, targetHeight, targetWidth >> 6, left, top,
                  right, bottom, 0, 0, endU, endV);
}
/* localdecomp:end mp_scale_texture */

/* localdecomp:start mp_filter_texture_pair */
extern void mp_emit_textured_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* mp_filter_texture_pair: Append two offset sampling passes for the given width and height,
   from source to scratch and back. Advance the supplied packet cursor. */
void mp_filter_texture_pair(s32 cursor, s32 source, s32 width, s32 height, s32 scratch) {
    long **packet = (long **)cursor;
    s32 widthLog2, heightLog2;
    s32 right, bottom, endU, endV, shiftedU, shiftedV;
    endU = width << 4;
    right = endU + 0xA0;
    endV = height << 4;
    shiftedU = (width + 1) << 4;
    bottom = endV + 0xA0;
    shiftedV = (height + 1) << 4;
    width = (width > 0x3F) ? width : 0x40;
    height = (height > 0x3F) ? height : 0x40;
    if (width & (width - 1)) {
        widthLog2 = 0x1F - plzcw_asm(width);
    } else {
        widthLog2 = 0x1E - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        heightLog2 = 0x1F - plzcw_asm(height);
    } else {
        heightLog2 = 0x1E - plzcw_asm(height);
    }
    *(*packet)++ = 0x5000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (source >> 8) | ((long)(width >> 6) << 14) | ((long)widthLog2 << 26) | ((long)heightLog2 << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (scratch >> 13) | ((long)(width >> 6) << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x60;
    *(*packet)++ = 0x15;
    *(*packet)++ = 5;
    *(*packet)++ = 9;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    mp_emit_textured_strips(packet, 0xA0, 0xA0, 0, 0, right, bottom, endU, endV);
    *(*packet)++ = 0x1000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (scratch >> 8) | ((long)(width >> 6) << 14) | ((long)widthLog2 << 26) | ((long)heightLog2 << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (source >> 13) | ((long)(width >> 6) << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x316;
    mp_emit_textured_strips(packet, 0xA0, 0xA0, 0x10, 0x10, right, bottom, shiftedU, shiftedV);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end mp_filter_texture_pair */

LINKER_REMNANT("asm/mp_core/remnants", func_00291298);

/* localdecomp:start mp_filter_texture_256 */
extern void mp_filter_texture_pair(s32, s32, s32, s32, s32);

/* mp_filter_texture_256: Append the two-pass filter for a 256 by 256 source using the supplied
   packet cursor and scratch buffer. */
void mp_filter_texture_256(s32 cursor, s32 source, s32 scratch) {
    mp_filter_texture_pair(cursor, source, 0x100, 0x100, scratch);
}
/* localdecomp:end mp_filter_texture_256 */

/* localdecomp:start mp_filter_texture_128 */
extern void mp_filter_texture_pair(s32, s32, s32, s32, s32);

/* mp_filter_texture_128: Append the two-pass filter for a 128 by 128 source using the supplied
   packet cursor and scratch buffer. */
void mp_filter_texture_128(s32 cursor, s32 source, s32 scratch) {
    mp_filter_texture_pair(cursor, source, 0x80, 0x80, scratch);
}
/* localdecomp:end mp_filter_texture_128 */

/* localdecomp:start mp_filter_texture_64 */
extern void mp_filter_texture_pair(s32, s32, s32, s32, s32);

/* mp_filter_texture_64: Append the two-pass filter for a 64 by 64 source using the supplied
   packet cursor and scratch buffer. */
void mp_filter_texture_64(s32 cursor, s32 source, s32 scratch) {
    mp_filter_texture_pair(cursor, source, 0x40, 0x40, scratch);
}
/* localdecomp:end mp_filter_texture_64 */
