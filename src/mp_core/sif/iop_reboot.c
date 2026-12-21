#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sif_request_iop_reset */
/* libkernl: IOP reset request (sceSifResetIop-style packet over SIF DMA); 2.9-ee-991111 */
typedef struct {
    u32 packetSize : 8;
    u32 dataSize : 24;
    u32 destination;
    s32 command;
    u32 options;
    s32 argumentLength;
    s32 mode;
    char arguments[0x50];
} __attribute__((aligned(16))) ResetPacket_124138;

typedef struct {
    void *source;
    u32 destination;
    s32 size;
    s32 attributes;
} DmaTransfer_124138;

extern void iop_notify_reset_events(s32, s32);
extern void func_00126530(void);
extern u32 func_00126670(s32);
extern void func_00126660_0012C570(s32, s32);
extern s32 func_00126620_0012C570(DmaTransfer_124138 *, s32);
extern void func_001293E0();
extern ResetPacket_124138 mp_iop_reset_packet;

/* sif_request_iop_reset: Stop SIF DMA, build reset command 0x80000003 with arguments and mode
 * and submit it to the IOP. Return one if queued or zero on failure. */
s32 sif_request_iop_reset(const char *arguments, s32 mode) {
    DmaTransfer_124138 transfer;
    u32 destination;
    s32 length;

    iop_notify_reset_events(0, 0);
    iop_notify_reset_events(1, 0);
    func_00126530();
    destination = func_00126670(0x80000000);
    mp_iop_reset_packet.mode = mode;
    for (length = 0; arguments[length] != 0; length++) {
        mp_iop_reset_packet.arguments[length] = arguments[length];
    }
    mp_iop_reset_packet.destination = 0;
    mp_iop_reset_packet.argumentLength = length;
    mp_iop_reset_packet.command = 0x80000003;
    mp_iop_reset_packet.dataSize = 0;
    mp_iop_reset_packet.packetSize = 0x68;
    transfer.source = &mp_iop_reset_packet;
    transfer.destination = destination;
    transfer.size = 0x68;
    transfer.attributes = 0x44;
    func_001293E0(&mp_iop_reset_packet, 0x68);
    func_00126660_0012C570(4, 0x40000);
    if (func_00126620_0012C570(&transfer, 1) != 0) {
        func_00126660_0012C570(4, 0x10000);
        func_00126660_0012C570(4, 0x20000);
        func_00126660_0012C570(0x80000002, 0);
        func_00126660_0012C570(0x80000000, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end sif_request_iop_reset */

/* localdecomp:start sif_reset_pending */
extern u32 func_00126670(s32);
/* sif_reset_pending: Return one if bit 16 of SIF register 4 is set after a reset request,
 * zero otherwise. */
s32 sif_reset_pending(void) {
    u32 flags = func_00126670(4) & 0x10000;
    return flags != 0;
}
/* localdecomp:end sif_reset_pending */

/* localdecomp:start sce_sif_sync_iop */
extern u32 func_00126670(s32);
extern void console_reset(void);
extern void iop_notify_reset_events(s32, s32);
/* sce_sif_sync_iop: Poll bit 18 of SIF register 4. Return zero until reboot completes, then
 * reset the console, restore both channels and return one. */
s32 sce_sif_sync_iop(void) {
    if (func_00126670(4) & 0x40000) {
        console_reset();
        iop_notify_reset_events(1, 1);
        iop_notify_reset_events(0, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end sce_sif_sync_iop */

/* localdecomp:start mp_sce_sif_reboot_iop */
extern char mp_iop_reboot_prefix[];
extern char mp_iop_path_error[];
/* mp_sce_sif_reboot_iop: Prefix path with the reboot command and restart the IOP after RPC
 * shutdown. Return one if queued or zero if too long or submission fails. */
s32 mp_sce_sif_reboot_iop(char *path) {
    extern void func_00128BF0(char *, ...);
    extern void sce_sif_init_rpc(s32);
    extern void sif_exit_rpc(void);
    extern s32 sif_request_iop_reset(const char *, s32);
    char command[0x50];
    char *prefix = mp_iop_reboot_prefix;
    char *end = path;
    char *cursor;
    while (*end) {
        end++;
    }
    if ((unsigned int)(end + 11 - path) > 80) {
        func_00128BF0(mp_iop_path_error, path);
        return 0;
    }
    sce_sif_init_rpc(0);
    sif_exit_rpc();
    cursor = command;
    while (*prefix) {
        *cursor++ = *prefix++;
    }
    while (*path) {
        *cursor++ = *path++;
    }
    *cursor = 0;
    return sif_request_iop_reset(command, 0);
}
/* localdecomp:end mp_sce_sif_reboot_iop */
