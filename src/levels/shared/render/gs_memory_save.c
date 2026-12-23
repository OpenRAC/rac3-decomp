#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004C5F70 */
extern int sceGsSetDefStoreImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void flush_cache_syscall(s32);
extern int func_0012CE48(void *, s32);
extern s32 WaitGsPathsIdle(s32, s32);

/* Copies a region of GS memory to main memory in 64x64 24-bit blocks: `size` bytes of GS memory
   (rounded up to 16 KB) become 12 KB per block at `dst`. */
void gs_memory_save(s32 dst, s32 gs_address, s32 size) {
    u8 packet[112];
    s32 bytes_left = (size + 16383) & ~16383;
    s32 gs_offset = 0;
    s32 mem_offset = 0;

    while (bytes_left > 0) {
        sceGsSetDefStoreImage(packet, (gs_address + gs_offset) >> 8, 1, 1, 0, 0, 64, 64);
        gs_offset += 16384;
        flush_cache_syscall(0);
        func_0012CE48(packet, dst + mem_offset);
        mem_offset += 12288;
        WaitGsPathsIdle(0, 0);
        bytes_left -= 16384;
    }
}
/* localdecomp:end func_L01_004C5F70 */

/* localdecomp:start func_L01_004C6030 */
extern u32 *dma_packet_cursor;
extern int sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
/* Appends packets that upload an image saved by `gs_memory_save` back to GS memory, one 64x64
   24-bit block per 16 KB of `size`. */
void gs_memory_restore(s32 mem_address, s32 gs_address, s32 size) {
    s32 bytes_left;
    s32 gs_offset = 0;
    s32 mem_offset = 0;
    bytes_left = (size + 0x3FFF) & ~0x3FFF;
    while (bytes_left > 0) {
        dma_packet_cursor[0] = 0x10000006;
        dma_packet_cursor[1] = 0;
        dma_packet_cursor[2] = 0;
        dma_packet_cursor[3] = 0x50000006;
        dma_packet_cursor += 4;
        sceGsSetDefLoadImage(dma_packet_cursor, (gs_address + gs_offset) >> 8, 1, 1, 0, 0, 64, 64);
        gs_offset += 0x4000;
        bytes_left -= 0x4000;
        dma_packet_cursor = (u32 *)((u8 *)dma_packet_cursor + 0x60);
        dma_packet_cursor[0] = 0x30000300;
        dma_packet_cursor[1] = mem_address + mem_offset;
        dma_packet_cursor[2] = 0;
        dma_packet_cursor[3] = 0x50000300;
        dma_packet_cursor += 4;
        mem_offset += 0x3000;
    }
}
/* localdecomp:end func_L01_004C6030 */
