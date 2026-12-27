#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_sif_init_cmd.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 DIntr();
extern s32 EIntr();
extern s32 sif_sreg[];

/* localdecomp:start func_001218B8 */
extern s32 sif_cmd_initialized[];
extern s32 sif_cmd_dma_handler_id[];
extern u8 sif_cmd_receive_buffer[];
extern u8 sif_cmd_send_buffer[];
extern FsNewIobSifCmdData sif_cmd_data;
extern SifCmdHandler sif_cmd_system_table[];
extern FsNewIobSifCmdInitPacket sif_cmd_init_packet;
extern void flush_cache_syscall(s32);
extern void sif_set_d_chain_syscall(void);
extern s32 add_dmac_handler_syscall(s32, void *, s32);
extern s32 unmask_dma_interrupt_boot(s32);
extern u32 sif_get_reg_syscall();
extern s32 sif_set_reg_syscall(s32, s32);
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern void sif_cmd_change_addr();
extern void sif_cmd_set_sreg();
extern void sif_cmd_interrupt_handler();

/* Initializes SIF commands once: sets up the send and receive buffers (through uncached
   addresses), the handler tables and software registers, installs the DMA channel 5 handler,
   then exchanges buffer addresses with the other processor. If register 0x80000000 already holds
   an address, it only sends that one a notice with the local buffer. */
void sce_sif_init_cmd(void)
{
    s32 i;
    s32 remote_address;

    DIntr();
    if (sif_cmd_initialized[0] != 0) {
        EIntr();
        return;
    }
    sif_cmd_initialized[0] = 1;
    sif_cmd_data.unk_00 = (void *)((u32)sif_cmd_receive_buffer | 0x20000000);
    sif_cmd_data.unk_04 = (void *)((u32)sif_cmd_send_buffer | 0x20000000);
    sif_cmd_data.remote_address = 0;
    sif_cmd_data.table = sif_cmd_system_table;
    sif_cmd_data.unk_10 = 0x20;
    sif_cmd_data.table2 = 0;
    sif_cmd_data.unk_18 = 0;
    sif_cmd_data.unk_1C = sif_sreg;
    for (i = 0; i < 0x20; i++) {
        sif_cmd_system_table[i].sif_cmd_change = 0;
        sif_cmd_system_table[i].arg = 0;
    }
    for (i = 0; i < 0x20; i++) {
        sif_sreg[i] = 0;
    }
    sif_cmd_system_table[0].sif_cmd_change = sif_cmd_change_addr;
    sif_cmd_system_table[1].sif_cmd_change = sif_cmd_set_sreg;
    sif_cmd_system_table[0].arg = &sif_cmd_data;
    sif_cmd_system_table[1].arg = &sif_cmd_data;
    EIntr();
    flush_cache_syscall(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if (!(*(volatile u32 *)0x1000C000 & 0x100)) {
        sif_set_d_chain_syscall();
    }
    sif_cmd_dma_handler_id[0] = add_dmac_handler_syscall(5, sif_cmd_interrupt_handler, 0);
    unmask_dma_interrupt_boot(5);
    remote_address = sif_get_reg_syscall(0x80000000);
    sif_cmd_data.remote_address = remote_address;
    if (remote_address != 0) {
        sif_cmd_init_packet.unk_10 = sif_cmd_receive_buffer;
        sceSifSendCmd(0x80000000, (s32)&sif_cmd_init_packet, 0x14, 0, 0, 0);
        return;
    }
    while (!(sif_get_reg_syscall(4) & 0x20000)) {
    }
    remote_address = sif_get_reg_syscall(2);
    sif_cmd_data.remote_address = remote_address;
    sif_set_reg_syscall(0x80000000, remote_address);
    sif_set_reg_syscall(0x80000001, (s32)&sif_cmd_data);
    sif_cmd_init_packet.unk_10 = sif_cmd_receive_buffer;
    sif_cmd_init_packet.unk_0C = 0;
    sceSifSendCmd(0x80000002, (s32)&sif_cmd_init_packet, 0x14, 0, 0, 0);
}
/* localdecomp:end func_001218B8 */
