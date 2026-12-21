#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start dma_wait_idle */
extern int func_00128BF0();
extern char mp_dma_stall_message[];
/* dma_wait_idle: Wait for the start bit in the channel control register to clear. On timeout
 * log the stall and force the channel to stop. */
void dma_wait_idle(volatile s32 *control) {
    extern int func_00128BF0();
    extern u32 dma_stop_channel(volatile s32 *);
    s32 remaining = 0x1000000;
    while (*control & 0x100) {
        if (--remaining < 0) {
            func_00128BF0(mp_dma_stall_message);
            dma_stop_channel(control);
        }
    }
}
/* localdecomp:end dma_wait_idle */

LINKER_REMNANT("asm/mp_core/remnants", func_0013AAE8);

/* localdecomp:start dma_encode_address */
/* dma_encode_address: Return address with the DMA scratchpad bit set for the 0x7 segment.
 * Pass other addresses through. */
u32 dma_encode_address(u32 address) {
    if ((address >> 28) == 7) {
        address &= 0x0FFFFFFF;
        address |= 0x80000000;
    }
    return address;
}
/* localdecomp:end dma_encode_address */

/* localdecomp:start dma_clear_bytes */
/* dma_clear_bytes: Zero bytes at destination to prepare a default DMA environment. */
void dma_clear_bytes(void *destination, s32 bytes)
{
    char *cursor = destination;

    while (--bytes != -1) {
        *cursor++ = 0;
    }
}
/* localdecomp:end dma_clear_bytes */
