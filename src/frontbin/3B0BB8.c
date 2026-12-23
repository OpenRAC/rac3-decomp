#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

extern s32 D_001A1ED4[];
extern s32 D_001DA0C0_003B0BB8[2];
extern void func_003A1028_003B0BB8(s32, s32);
/* localdecomp:start func_003B0BB8 */
extern s32 D_001A1ED4[];
extern void func_003A1028_003B0BB8(s32, s32);
/* Builds a DMA packet at `packet` that uploads a decoded movie frame of `width` by `height`
   pixels to video memory in 16x16 blocks stored column by column, ends it with a tag pointing at
   entry `buffer_index` of D_001DA0C0 and passes that buffer to func_003A1028. */
void func_003B0BB8(unsigned long *packet, s32 pixels, s32 buffer_index, s32 width, s32 height) {
    s32 row, column;
    s32 columns = width >> 4;
    s32 rows = height >> 4;
    packet[0] = 0x10000003;
    packet[1] = 0;
    packet[2] = 0x1000000000000002UL;
    packet[3] = 0xE;
    packet[4] = (((long)D_001A1ED4[0] >> 8) << 32) | 0x8000000000000L;
    packet[5] = 0x50;
    packet[6] = 0x1000000010UL;
    packet[7] = 0x52;
    packet += 8;
    for (column = 0; column < columns; column++) {
        for (row = 0; row < rows; row++) {
            packet[0] = 0x10000004;
            packet[1] = 0;
            packet[2] = 0x1000000000000002UL;
            packet[3] = 0xE;
            packet[4] = ((unsigned long)(column << 4) << 32) | ((unsigned long)(row << 4) << 48);
            packet[5] = 0x51;
            packet[6] = 0;
            packet[7] = 0x53;
            packet[8] = 0x800000000000040UL;
            packet[9] = 0;
            ((u32 *)packet)[20] = 0x30000040;
            ((u32 *)packet)[21] = pixels & 0xFFFFFFF;
            packet[11] = 0;
            pixels += 0x400;
            packet += 12;
        }
    }
    {
    s32 *buffer_slot = (s32 *)((buffer_index << 2) + (s32)D_001DA0C0_003B0BB8);
    ((u32 *)packet)[0] = 0x20000000;
    ((u32 *)packet)[1] = *buffer_slot;
    ((u32 *)packet)[2] = 0;
    ((u32 *)packet)[3] = 0;
    func_003A1028_003B0BB8((*buffer_slot & 0xFFFFFFF) | 0x20000000, 1);
    }
}
/* localdecomp:end func_003B0BB8 */
