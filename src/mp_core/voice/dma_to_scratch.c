#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#include "cpu.h"

/* localdecomp:start voice_dma_to_scratch */
/* voice_dma_to_scratch: Start a scratchpad DMA from source to address using the whole quadwords
 * in size. */
void voice_dma_to_scratch(void *source, u32 address, s32 size) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x1000D400 & 0x100) {
    }
    *(volatile u32 *)0x1000D410 = (u32)source;
    *(volatile u32 *)0x1000D480 = address;
    /* The channel counts 16-byte units. */
    *(volatile u32 *)0x1000D420 = size >> 4;
    *(volatile u32 *)0x1000D400 = 0x101;
}
/* localdecomp:end voice_dma_to_scratch */

#include "cpu.h"

/* localdecomp:start voice_wait_scratch */
/* voice_wait_scratch: Wait for the scratchpad DMA channel to become idle. */
void voice_wait_scratch(void) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x1000D400 & 0x100) {
    }
}
/* localdecomp:end voice_wait_scratch */

extern s32 voice_program_cached;

/* localdecomp:start voice_reset_program_cache */
/* voice_reset_program_cache: Force the next mode 4 upload to include the coefficient table. */
void voice_reset_program_cache(void) {
    voice_program_cached = 0;
}
/* localdecomp:end voice_reset_program_cache */
