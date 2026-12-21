#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);
extern void func_00129298();
/* --- end of declarations from other files --- */

/* localdecomp:start sif_submit_command */
typedef struct {
    u32 packetSize : 8;
    u32 dataSize : 24;
    void *destination;
    s32 command;
    u32 options;
} SifHeader_121C38;

typedef struct {
    u32 source;
    u32 destination;
    s32 size;
    s32 attributes;
} SifTransfer_121C38;

extern void *mp_sif_command_destination;
extern void func_001293E0(void *, s32);
extern s32 func_00126630(SifTransfer_121C38 *, s32);
extern s32 func_00126620(SifTransfer_121C38 *, s32);

/* sif_submit_command: Send packetSize bytes for command, optionally preceded by bytes from
 * source to destination. Mode selects cache handling and interrupt submission. Return a DMA
 * ID or zero. */
s32 sif_submit_command(s32 command, s32 mode, SifHeader_121C38 *packet, s32 packetSize, s32 source, s32 destination, s32 bytes)
{
    SifTransfer_121C38 transfers[2];
    s32 count;

    /* A packet needs the 16 byte header and can carry at most 96 additional bytes. */
    if ((u32)(packetSize - 16) > 0x60) {
        return 0;
    }
    count = 0;
    if (bytes > 0) {
        count = 1;
        transfers[0].source = (u32)source;
        transfers[0].destination = (u32)destination;
        transfers[0].size = bytes;
        transfers[0].attributes = 0;
        packet->destination = (void *)destination;
        packet->dataSize = bytes;
        if (mode & 4) {
            func_001293E0((void *)source, bytes);
        }
    } else {
        packet->dataSize = 0;
        packet->destination = 0;
    }
    transfers[count].source = (u32)packet;
    transfers[count].destination = (u32)mp_sif_command_destination;
    transfers[count].size = packetSize;
    packet->command = command;
    packet->packetSize = packetSize;
    /* The final descriptor carries the command and requests completion notification. */
    transfers[count].attributes = 0x44;
    count++;
    func_001293E0(packet, packetSize);
    if (mode & 1) {
        return func_00126630(transfers, count);
    }
    return func_00126620(transfers, count);
}
/* localdecomp:end sif_submit_command */

/* localdecomp:start sif_send_command */
extern s32 sif_submit_command();
/* sif_send_command: Send command and packetSize bytes of packet from thread context. Transfer
 * optional bytes from source to destination first. Return the DMA ID or zero. */
s32 sif_send_command(s32 command, s32 packet, s32 packetSize, s32 source, s32 destination, s32 bytes) {
    s32 transferId;
    transferId = sif_submit_command(command, 0, packet, packetSize, source, destination, bytes);
    do {
    } while (0);
    return transferId;
}
/* localdecomp:end sif_send_command */

/* localdecomp:start sif_send_command_interrupt */
extern s32 sif_submit_command();
/* sif_send_command_interrupt: Send command and packetSize bytes of packet from interrupt
 * context, after optional bytes from source to destination. Return the DMA ID or zero. */
s32 sif_send_command_interrupt(s32 command, s32 packet, s32 packetSize, s32 source, s32 destination, s32 bytes) {
    s32 transferId;
    transferId = sif_submit_command(command, 1, packet, packetSize, source, destination, bytes);
    do {
    } while (0);
    return transferId;
}
/* localdecomp:end sif_send_command_interrupt */

/* sif_receive_interrupt: Handle incoming commands on DMA channel 5. Installed by SIF command
 * initialization. */
ASM_FUNC("asm/mp_core/handwritten", func_00129298);
/* sif_writeback_cache: Prepare a buffer and byte count for outgoing DMA. The command sender
 * calls this before queueing the packet. */
ASM_FUNC("asm/mp_core/handwritten", func_001293E0);

/* The cache loop has already returned here, as in boot_elf at 0x121FE4. */
LINKER_REMNANT("asm/mp_core/remnants", func_0012948C);
