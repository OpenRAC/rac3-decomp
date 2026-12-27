#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_send_cmd_common.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_00121C38 */


extern void *sif_cmd_remote_buffer;
extern void cache_write_back(void *, s32);
extern s32 sif_set_dma_interrupt_syscall(SifDmaTransfer *, s32);
extern s32 sif_set_dma_syscall(SifDmaTransfer *, s32);

/* Sends a SIF command packet of 16 to 112 bytes, optionally with a data block copied from src to
   dest on the other side. Mode bit 0 uses the interrupt-context DMA call and bit 2 writes src
   back from the data cache first. Returns the DMA call's result, or 0 if the packet size is out
   of range. */
s32 sif_send_cmd_common(s32 cid, s32 mode, SifCmdHeader *packet, s32 packet_size, s32 src, s32 dest, s32 size)
{
    SifDmaTransfer transfers[2];
    s32 transfer_count;

    if ((u32)(packet_size - 16) > 0x60) {
        return 0;
    }
    transfer_count = 0;
    if (size > 0) {
        transfer_count = 1;
        transfers[0].src = src;
        transfers[0].dest = dest;
        transfers[0].size = size;
        transfers[0].attr = 0;
        packet->dest = (void *)dest;
        packet->dsize = size;
        if (mode & 4) {
            cache_write_back((void *)src, size);
        }
    } else {
        packet->dsize = 0;
        packet->dest = 0;
    }
    transfers[transfer_count].src = (u32)packet;
    transfers[transfer_count].dest = (u32)sif_cmd_remote_buffer;
    transfers[transfer_count].size = packet_size;
    packet->cid = cid;
    packet->psize = packet_size;
    transfers[transfer_count].attr = 0x44;
    transfer_count++;
    cache_write_back(packet, packet_size);
    if (mode & 1) {
        return sif_set_dma_interrupt_syscall(transfers, transfer_count);
    }
    return sif_set_dma_syscall(transfers, transfer_count);
}
/* localdecomp:end func_00121C38 */
