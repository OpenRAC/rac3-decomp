#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D8CF0 */
extern s32 D_001A1ED0_003D8CF0[];

/* Appends a rectangle at depth z that writes only the alpha channel of the buffer at
   D_001A1ED0[1], under a depth test. */
void func_003D8CF0(unsigned long **packet, s32 width, s32 height, s32 buffer_pages, s32 x0, s32 y0, s32 x1, s32 y1, s32 z) {
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (unsigned long)(D_001A1ED0_003D8CF0[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (unsigned long)(D_001A1ED0_003D8CF0[1] >> 13) | ((unsigned long)buffer_pages << 16) | (0xFFFFFFUL << 32);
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
/* localdecomp:end func_003D8CF0 */
