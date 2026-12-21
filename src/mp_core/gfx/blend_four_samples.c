#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00291318);
/* localdecomp:start mp_blend_four_samples */
/* Port of frontbin's func_003D78E0 (GIF packet at *pp; four func_00290530 blocks). */
extern void mp_emit_textured_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* mp_blend_four_samples: Append four UV rectangles from source over one target rectangle. Use
   the specified strides, texture exponents and target size. Source pixel dimensions are unused. */
void mp_blend_four_samples(long **packet, s32 source, s32 sourceWidth, s32 sourceHeight, s32 textureStride, s32 widthLog2, s32 heightLog2, s32 target, s32 targetWidth, s32 targetHeight, s32 frameWidth, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1, s32 u2, s32 v2, s32 u3, s32 v3, s32 u4, s32 v4, s32 u5, s32 v5, s32 u6, s32 v6, s32 u7, s32 v7) {
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(targetWidth - 1) << 16) | ((long)(targetHeight - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (source >> 8) | ((long)textureStride << 14) | ((long)widthLog2 << 26) | ((long)heightLog2 << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (target >> 13) | ((long)frameWidth << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x32000000A8UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    mp_emit_textured_strips(packet, x0, y0, u0, v0, x1, y1, u1, v1);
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
    mp_emit_textured_strips(packet, x0, y0, u2, v2, x1, y1, u3, v3);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    mp_emit_textured_strips(packet, x0, y0, u4, v4, x1, y1, u5, v5);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    mp_emit_textured_strips(packet, x0, y0, u6, v6, x1, y1, u7, v7);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end mp_blend_four_samples */
