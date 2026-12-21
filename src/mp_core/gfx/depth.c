#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_emit_depth_overlay */
extern s32 mp_vram_layout[];
/* mp_emit_depth_overlay: Append a rectangle over the depth buffer using the supplied scissor
   size, buffer width and corners. Restore depth writes afterwards. */
void mp_emit_depth_overlay(unsigned long **packet, s32 width, s32 height, s32 stride, s32 x0, s32 y0, s32 x1, s32 y1) {
    *(*packet)++ = 0x7000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = ((long)mp_vram_layout[2] >> 13) | ((long)stride << 16) | 0xFF00000001000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = (mp_vram_layout[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x80000000A4UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x346;
    *(*packet)++ = 0xFFFFFFFFUL;
    *(*packet)++ = (long)x0 | ((long)y0 << 16);
    *(*packet)++ = (long)x1 | ((long)y1 << 16);
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (mp_vram_layout[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end mp_emit_depth_overlay */

/* localdecomp:start mp_emit_depth_strips */
extern s32 mp_vram_layout[];
/* mp_emit_depth_strips: Append 32 textured strips using the depth buffer as a texture. The mode
   selects the texture settings and vertex alpha. */
void mp_emit_depth_strips(unsigned long **packet, s32 mode) {
    s32 strip;
    s32 sourceX, destX;
    long sourceStep, destStep; /* steps kept in registers, not folded into the adds */
    *(*packet)++ = 0x8000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (mp_vram_layout[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = (mp_vram_layout[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x30000;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = 0x33F000001FF0000UL;
    *(*packet)++ = 0x41;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x15;
    if (mode) {
        *(*packet)++ = (mp_vram_layout[2] >> 8) | 0x2B220000 | 0x680000000UL;
        *(*packet)++ = 7;
    } else {
        *(*packet)++ = 7;
        *(*packet)++ = (mp_vram_layout[2] >> 8) | 0x2B220000 | 0xE80000000UL;
    }
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    if (mode) {
        *(*packet)++ = 0x3F80000040808080UL;
    } else {
        *(*packet)++ = 0x3F80000080808080UL;
    }
    *(*packet)++ = 0x316;
    *(*packet)++ = 0x4400000000008020UL;
    *(*packet)++ = 0x5353;
    sourceX = 8;
    destX = 8;
    sourceStep = 0x10;
    destStep = 0x10;
    for (strip = 0; strip < 32; strip++) {
        *(*packet)++ = ((sourceX << 4) - 0x78) | 0x80000;
        *(*packet)++ = destX << 4;
        *(*packet)++ = ((sourceX << 4) + 8) | 0x34080000;
        *(*packet)++ = ((destX << 4) + 0x80) | 0x34000000;
        sourceX += sourceStep;
        destX += destStep;
    }
}
/* localdecomp:end mp_emit_depth_strips */
