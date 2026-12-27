#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_iop_reset.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 sif_get_reg_syscall();
extern void cache_write_back(void *, s32);
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00124138 */
/* libkernl: IOP reset request (sceSifResetIop-style packet over SIF DMA); 2.9-ee-991111 */
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    u32 dest;
    s32 cid;
    u32 opt;
    s32 arglen;
    s32 mode;
    char arg[0x50];
} __attribute__((aligned(16))) R_124138;


extern void run_callbacks(s32, s32);
extern void sif_stop_dma_syscall(void);
extern u32 sif_get_reg_syscall(s32);
extern void sif_set_reg_syscall(s32, s32);
extern s32 sif_set_dma_syscall(SifResetDmaTransfer *, s32);
extern void cache_write_back();
extern R_124138 iop_reset_packet;

/* Sends the IOP a reset command carrying the string arg and mode over SIF DMA, then updates the
   SIF registers. Returns 1 if the transfer was queued, 0 if not. */
s32 sif_iop_reset(const char *arg, s32 mode) {
    SifResetDmaTransfer transfer;
    u32 iop_address;
    s32 i;

    run_callbacks(0, 0);
    run_callbacks(1, 0);
    sif_stop_dma_syscall();
    iop_address = sif_get_reg_syscall(0x80000000);
    iop_reset_packet.mode = mode;
    for (i = 0; arg[i] != 0; i++) {
        iop_reset_packet.arg[i] = arg[i];
    }
    iop_reset_packet.dest = 0;
    iop_reset_packet.arglen = i;
    iop_reset_packet.cid = 0x80000003;
    iop_reset_packet.dsize = 0;
    iop_reset_packet.psize = 0x68;
    transfer.src = &iop_reset_packet;
    transfer.dest = iop_address;
    transfer.size = 0x68;
    transfer.attr = 0x44;
    cache_write_back(&iop_reset_packet, 0x68);
    sif_set_reg_syscall(4, 0x40000);
    if (sif_set_dma_syscall(&transfer, 1) != 0) {
        sif_set_reg_syscall(4, 0x10000);
        sif_set_reg_syscall(4, 0x20000);
        sif_set_reg_syscall(0x80000002, 0);
        sif_set_reg_syscall(0x80000000, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00124138 */
