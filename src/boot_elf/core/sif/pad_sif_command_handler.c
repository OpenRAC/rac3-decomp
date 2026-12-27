#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/pad_sif_command_handler.h"
#include "cpu.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 sif_set_dma_syscall(SifDmaTransfer *, s32);

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void sif_add_cmd_handler();
extern s32 sif_call_rpc();
extern int kprintf();
extern int DIntr();
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern s32 mem_set();
extern s32 pad_library_active;
extern s32 pad_debug_enabled;
extern s32 pad_init_module(s32);

/* localdecomp:start func_0012EDD0 */
typedef struct PadSifCommandPacket {
    u8 pad0[0xC];
    s32 arg;
} PadSifCommandPacket;
extern s32 pad_callback;
extern void *pad_callback_gp;

/* Handler for the pad library's SIF command: calls the registered callback, if any, with the
   packet's argument, with the global pointer switched for the call. */
void pad_sif_command_handler(PadSifCommandPacket *packet) {
    void (*callback)(s32) = (void (*)(s32))pad_callback;

    if (callback != 0) {
        void *saved_gp = CpuLoadGp(&pad_callback_gp);
        callback(packet->arg);
        CpuSetGp(saved_gp);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end func_0012EDD0 */

/* localdecomp:start func_0012EE18 */
extern struct PadPortSlots pad_port_slots_0012EE18[2][4];
typedef struct {
    /* 0x00 */ s32 command;
    /* 0x04 */ s32 a;
    /* 0x08 */ s32 b;
    /* 0x0C */ s32 result;
    /* 0x10 */ void *start;
    /* 0x14 */ s32 mode;
    /* 0x18 */ s32 pad[26];
} PadInitPacket;
extern s32 pad_rpc_buffer_0012EF10[];
extern u8 pad_rpc_clients_0012EF10[];
extern s32 D_00141564;
/* Clears the pad slot table, initializes the IOP pad module (RPC command 16) and registers
   `pad_sif_command_handler` as the SIF command handler. Returns the module's result, or 0 if the RPC call
   fails. */
s32 pad_init_module(s32 unused) {
    extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
    extern s32 DIntr(void);
    extern s32 EIntr(void);
    extern void sif_add_cmd_handler();
    extern void pad_sif_command_handler();
    s32 i, interrupts_were_on;
    for (i = 0; i < 4; i++) {
        pad_port_slots_0012EE18[0][i].open = 0;
        pad_port_slots_0012EE18[0][i].unk_18 = 0;
        pad_port_slots_0012EE18[0][i].unk_14 = 0;
        pad_port_slots_0012EE18[1][i].open = 0;
        pad_port_slots_0012EE18[1][i].unk_18 = 0;
        pad_port_slots_0012EE18[1][i].unk_14 = 0;
    }
    ((PadInitPacket *)pad_rpc_buffer_0012EF10)->start = 0;
    ((PadInitPacket *)pad_rpc_buffer_0012EF10)->command = 16;
    ((PadInitPacket *)pad_rpc_buffer_0012EF10)->mode = D_00141564;
    if (sif_call_rpc(pad_rpc_clients_0012EF10, 1, 0, pad_rpc_buffer_0012EF10, 128, pad_rpc_buffer_0012EF10, 128, 0, 0) < 0) return 0;
    pad_callback = 0;
    interrupts_were_on = DIntr();
    sif_add_cmd_handler(0x80000019, pad_sif_command_handler, 0);
    if (interrupts_were_on == 1) EIntr();
    return ((PadInitPacket *)pad_rpc_buffer_0012EF10)->result;
}
/* localdecomp:end func_0012EE18 */

/* localdecomp:start func_0012EF10 */
extern s32 sce_pad_set_callback(s32);
extern void sif_remove_cmd_handler(u32);
/* Shuts the pad library down: sends RPC command 0xF, removes the SIF command handler and, if the
   module reports 1, clears the library's active flag. Returns the module's result, or 0 if the
   RPC call fails. */
s32 sce_pad_shutdown_module(void) {
    s32 status;
    sce_pad_set_callback(0);
    pad_rpc_buffer_0012EF10[0] = 0xF;
    if (sif_call_rpc(pad_rpc_clients_0012EF10, 1, 0, pad_rpc_buffer_0012EF10, 0x80, pad_rpc_buffer_0012EF10, 0x80, 0, 0) < 0) {
        return 0;
    }
    sif_remove_cmd_handler(0x80000019);
    status = pad_rpc_buffer_0012EF10[3];
    if (status == 1) {
        pad_library_active = 0;
    }
    return status;
}
/* localdecomp:end func_0012EF10 */

/* localdecomp:start func_0012EFA0 */
typedef struct {
    /* 0x00 */ struct PadPortSlotsUnk00 s[4];
} Chan;
extern Chan pad_port_slots_0012EFA0[];
extern char pad_dma_failed_message[];

/* Sends a pad slot's 32-byte request block to the IOP by DMA, bumping its sequence number and
   alternating between two IOP buffers. Returns 1 if queued, 0 if the previous transfer is still
   pending or the DMA cannot be started. */
s32 pad_send_request(s32 port, s32 slot) {
    extern s32 sif_dma_status_syscall(s32);
    extern void sync_dcache_range(void *, void *);
    extern s32 sif_set_dma_syscall();
    SifDmaTransfer transfers[16];
    s32 *request;
    s32 sequence;
    s32 transfer_id;
    u8 *iop_dest;
    request = pad_port_slots_0012EFA0[port].s[slot].request;
    if (pad_port_slots_0012EFA0[port].s[slot].dma_id != 0) {
        if (sif_dma_status_syscall(pad_port_slots_0012EFA0[port].s[slot].dma_id) >= 0) {
            if (pad_debug_enabled != 0) {
                kprintf(pad_dma_failed_message);
            }
            return 0;
        }
    }
    sequence = *request + 1;
    iop_dest = pad_port_slots_0012EFA0[port].s[slot].iop_buffer;
    *request = sequence;
    iop_dest += (sequence & 1) << 5;
    sync_dcache_range(request, (u8 *)request + 0x1F);
    transfers[0].dest = (u32)iop_dest;
    transfers[0].src = (u32)request;
    transfers[0].size = 0x20;
    transfers[0].attr = 0;
    transfer_id = sif_set_dma_syscall(transfers, 1);
    if (transfer_id == 0) {
        if (pad_debug_enabled != 0) {
            kprintf(pad_dma_failed_message);
        }
        return 0;
    }
    pad_port_slots_0012EFA0[port].s[slot].dma_id = transfer_id;
    return 1;
}
/* localdecomp:end func_0012EFA0 */

/* localdecomp:start func_0012F0B8 */
typedef struct {
    u8 pad0[0x58];
    s32 unk_58;
    u8 pad5C[4];
    s32 unk_60;
    u8 pad64[3];
    u8 unk_67;
    u8 pad68[8];
    u8 unk_70;
    u8 unk_71;
    u8 pad72[0xE];
} PadSifCommandHandlerPadData;
typedef struct {
    PadSifCommandHandlerPadData *pad_area;       /* 0x00 the pad area (64-byte aligned, two Cmd_12F0B8) */
    void *request;              /* 0x04 this slot's entry in `pad_request_blocks` */
    void *iop_buffer;           /* 0x08 the IOP's buffer, from the RPC reply */
    s32 dma_id;
    s32 is_open;                    /* 0x10 open */
    u8 pad14[8];
} PadPortSlot;
typedef struct {
    /* 0x00 */ PadPortSlot s[4];
} PadPort;
extern PadPort pad_port_slots[];
extern u8 pad_rpc_clients[];
extern s32 pad_request_blocks[][4][8];
extern s32 pad_rpc_buffer[];
extern char pad_unaligned_buffer_message[];
extern char pad_already_open_message[];
/* libpad's port open, like ps2sdk's padPortOpen; the RPC reply's buffer is read as a pointer
   (*(void **)&req[5]), and the slot's fields are pointers: their alias sets order the tail's stores. */
s32 sce_pad_port_open(s32 port, s32 slot, PadSifCommandHandlerPadData *pad_area) {
    s32 i;
    PadSifCommandHandlerPadData *data;
    struct CdScmdSendBuffer *packet;
    s32 *request;
    if ((u32)pad_area & 0x3F) {
        if (pad_debug_enabled != 0) {
            kprintf(pad_unaligned_buffer_message, pad_area);
        }
        return 0;
    }
    if (pad_port_slots[port].s[slot].is_open == 1) {
        if (pad_debug_enabled != 0) {
            kprintf(pad_already_open_message, port, slot);
        }
        return 0;
    }
    data = pad_area;
    for (i = 0; i < 2; i++) {
        data->unk_58 = 0;
        data->unk_70 = 5;
        data->unk_71 = 2;
        data->unk_67 = 0;
        mem_set(data, 0xFF, 0x20);
        data->unk_60 = 0;
        data++;
    }
    packet = pad_rpc_buffer;
    packet->send = 1;
    packet->port = port;
    packet->slot = slot;
    packet->unk_10 = (s32)pad_area;
    if (sif_call_rpc(pad_rpc_clients, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        return 0;
    }
    request = pad_request_blocks[port][slot];
    pad_port_slots[port].s[slot].is_open = 1;
    pad_port_slots[port].s[slot].pad_area = pad_area;
    pad_port_slots[port].s[slot].iop_buffer = packet->iop_buffer;
    pad_port_slots[port].s[slot].request = request;
    *request = 0;
    pad_port_slots[port].s[slot].dma_id = 0;
    return packet->unk_0C;
}
/* localdecomp:end func_0012F0B8 */
