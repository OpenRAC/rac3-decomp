#include "common.h"

/* localdecomp:start func_L01_004C5F70 */
extern int func_0012CB88(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_0011F0A0(s32);
extern int func_0012CE48(void *, s32);
extern s32 func_0012A9F0(s32, s32);

/* Copies a region of GS memory to main memory in 64x64 24-bit blocks: `size` bytes of GS memory
   (rounded up to 16 KB) become 12 KB per block at `dst`. */
void func_L01_004C5F70(s32 dst, s32 gs_address, s32 size) {
    u8 packet[112];
    s32 bytes_left = (size + 16383) & ~16383;
    s32 gs_offset = 0;
    s32 mem_offset = 0;

    while (bytes_left > 0) {
        func_0012CB88(packet, (gs_address + gs_offset) >> 8, 1, 1, 0, 0, 64, 64);
        gs_offset += 16384;
        func_0011F0A0(0);
        func_0012CE48(packet, dst + mem_offset);
        mem_offset += 12288;
        func_0012A9F0(0, 0);
        bytes_left -= 16384;
    }
}
/* localdecomp:end func_L01_004C5F70 */

/* localdecomp:start func_L01_004C6030 */
extern u32 *D_L01_001E1068;
extern int func_0012C9A0(void *, s16, s16, s16, s32, s32, s16, s16);
/* Appends packets that upload an image saved by func_L01_004C5F70 back to GS memory, one 64x64
   24-bit block per 16 KB of `size`. */
void func_L01_004C6030(s32 mem_address, s32 gs_address, s32 size) {
    s32 bytes_left;
    s32 gs_offset = 0;
    s32 mem_offset = 0;
    bytes_left = (size + 0x3FFF) & ~0x3FFF;
    while (bytes_left > 0) {
        D_L01_001E1068[0] = 0x10000006;
        D_L01_001E1068[1] = 0;
        D_L01_001E1068[2] = 0;
        D_L01_001E1068[3] = 0x50000006;
        D_L01_001E1068 += 4;
        func_0012C9A0(D_L01_001E1068, (gs_address + gs_offset) >> 8, 1, 1, 0, 0, 64, 64);
        gs_offset += 0x4000;
        bytes_left -= 0x4000;
        D_L01_001E1068 = (u32 *)((u8 *)D_L01_001E1068 + 0x60);
        D_L01_001E1068[0] = 0x30000300;
        D_L01_001E1068[1] = mem_address + mem_offset;
        D_L01_001E1068[2] = 0;
        D_L01_001E1068[3] = 0x50000300;
        D_L01_001E1068 += 4;
        mem_offset += 0x3000;
    }
}
/* localdecomp:end func_L01_004C6030 */
