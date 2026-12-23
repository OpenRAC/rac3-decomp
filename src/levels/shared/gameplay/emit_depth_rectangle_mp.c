#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0060E0C0.c, which this file was cut from */
extern s32 vram_layout_mp[];

/* localdecomp:start func_L39_0060E6F8 */
extern s32 vram_layout_mp[];

/* Appends a rectangle at depth z that writes only the alpha channel of the frame, under a depth
   test, to the packet at pp. */
void emit_depth_rectangle_mp(unsigned long **packet, s32 width, s32 height, s32 buffer_width, s32 x0, s32 y0, s32 x1, s32 y1, s32 z) {
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (unsigned long)(vram_layout_mp[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (unsigned long)(vram_layout_mp[1] >> 13) | ((unsigned long)buffer_width << 16) | (0xFFFFFFUL << 32);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x70802;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x306;
    *(*packet)++ = 0xFFFFFF;
    *(*packet)++ = (unsigned long)x0 | ((unsigned long)y0 << 16) | ((unsigned long)z << 32);
    *(*packet)++ = (unsigned long)x1 | ((unsigned long)y1 << 16) | ((unsigned long)z << 32);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_L39_0060E6F8 */
