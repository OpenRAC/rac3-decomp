#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_sif_send_cmd.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
#include "structs/kernel_request.h"
typedef struct {
    s32 x0;
    s32 x4;
    KernelRequest ent[0x200];
} KernelRequestQueue;
extern s32 kernel_request_sema;
extern char kernel_request_error_message[];
extern s32 wait_sema_syscall(s32);
extern void wakeup_thread_syscall(s32);
extern void rotate_thread_ready_queue_syscall(s32);
extern void suspend_thread_syscall(s32);
extern void boot_serial_printf(const char *, ...);
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
extern int kernel_request_thread_id;
extern int kernel_request_sema;
extern int kernel_request_queue[];
extern u8 kernel_request_stack[];
extern u8 boot_gp[];
extern char kernel_request_name[];
extern int create_sema_syscall();
extern int delete_sema_syscall();
extern int create_thread_syscall();
extern int start_thread_clean_context();
extern int get_thread_id_syscall();
extern int change_thread_priority_syscall();
extern void topThread();
#include "structs/kernel_thread_status.h"
extern s32 interrupts_disabled_boot(void);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 refer_thread_status_syscall(s32, KernelThreadStatus *);
extern s32 start_thread_syscall(s32, s32);
extern s32 deci2_call_syscall(s32, s32 *);
extern u8 deci2_open_work_buffer[];
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
extern s32 deci2_call_syscall(s32, s32 *);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; u8 x10[0x10]; } S_120038;
extern S_120038 tty_input_ring;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } ByteRing;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
typedef struct {
    s32 fd;
    volatile s32 count;
    volatile u32 len;
    volatile s32 xC;
    u8 *ptr;
    u8 *buf;
    ByteRing *ring;
} TtyState;
extern char tty_receive_overflow_message[];
extern char tty_receive_error_message[];
extern char tty_send_error_message[];
extern char tty_unsent_message[];
extern void tty_queue_write_advance();
extern void boot_serial_printf(const char *, ...);
typedef struct {
    s32 sock;
    volatile s32 len;
    s32 pad8;
    volatile s32 busy;
    s8 *pkt;
} St_120278;
extern volatile St_120278 tty_state;
extern u8 tty_send_packet[];
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 sceDeci2ReqSend(s32, s8);
extern s32 sceDeci2Poll(s32);
typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} Ring_1203F0;
typedef struct {
    u8 pad0[0x18];
    Ring_1203F0 *f18;
} Sio_1203F0;
extern Sio_1203F0 tty_state_001203F0;
extern void tty_queue_read_advance();
extern int deci2_line_length;
extern char deci2_line_buffer[];
extern s32 kputs();
extern void deci2Putchar(s32);
extern void serialPutchar(s32);
extern s32 kprintf_format_00121718(void *, void *, s32, s32, void *);
extern void kprintf_string_putc(void);
extern s32 deci2_putchar_output();
extern s32 kprintf_format();
extern s32 DIntr();
extern s32 EIntr();
extern s32 serial_putchar_output();
extern s32 kprintf_format();
extern s32 DIntr();
extern s32 EIntr();
typedef struct { u8 pad[0x10]; s32 x10; s32 x14; } SifSetSregPacket;
typedef struct { u8 pad[0x1C]; s32 *x1C; } SifSregCmdData;
typedef struct { u8 pad[0x10]; s32 x10; } SifChangeAddrPacket;
typedef struct { u8 pad[0x8]; s32 x8; } SifAddrCmdData;
extern s32 sif_sreg[];
typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 *f1C;
} SifCmdData;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    s32 pad;
} SifCmdHandler;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    void *f10;
} SifCmdInitPacket;
extern s32 sif_cmd_initialized[];
extern s32 sif_sreg[];
extern s32 sif_cmd_dma_handler_id[];
extern u8 sif_cmd_receive_buffer[];
extern u8 sif_cmd_send_buffer[];
extern SifCmdData sif_cmd_data;
extern SifCmdHandler sif_cmd_system_table[];
extern SifCmdInitPacket sif_cmd_init_packet;
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void flush_cache_syscall(s32);
extern void sif_set_d_chain_syscall(void);
extern s32 add_dmac_handler_syscall(s32, void *, s32);
extern s32 unmask_dma_interrupt_boot(s32);
extern u32 sif_get_reg_syscall();
extern s32 sif_set_reg_syscall(s32, s32);
extern void sif_cmd_change_addr();
extern void sif_cmd_set_sreg();
extern void sif_cmd_interrupt_handler();
extern s32 mask_dma_interrupt_boot(s32);
extern s32 remove_dmac_handler_syscall(s32, s32);
extern s32 sif_cmd_dma_handler_id[];
extern s32 sif_cmd_initialized[];
typedef struct { s32 a; s32 b; s32 c; } E_121BE8;
extern E_121BE8 *sif_cmd_system_table_ptr[];
extern E_121BE8 *sif_cmd_user_table_ptr[];
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    s32 cid;
    u32 opt;
} SifCmdHeader;
typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} SifDmaTransfer;
extern void *sif_cmd_remote_buffer;
extern void func_00121F38(void *, s32);
extern s32 sif_set_dma_interrupt_syscall(SifDmaTransfer *, s32);
extern s32 sif_set_dma_syscall(SifDmaTransfer *, s32);

/* localdecomp:start func_00121D70 */
extern s32 sif_send_cmd_common();
/* Sends SIF command cid for code running outside an interrupt handler: a packet plus an optional
   data block. Returns the result of the DMA request, 0 on failure. */
s32 sceSifSendCmd(s32 cid, s32 packet, s32 packet_size, s32 src, s32 dest, s32 size) {
    s32 result;
    result = sif_send_cmd_common(cid, 0, packet, packet_size, src, dest, size);
    do {
    } while (0);
    return result;
}
/* localdecomp:end func_00121D70 */

/* localdecomp:start func_00121DB0 */
extern s32 sif_send_cmd_common();
/* Sends SIF command cid for code running inside an interrupt handler: a packet plus an optional
   data block. Returns the result of the DMA request, 0 on failure. */
s32 isceSifSendCmd(s32 cid, s32 packet, s32 packet_size, s32 src, s32 dest, s32 size) {
    s32 result;
    result = sif_send_cmd_common(cid, 1, packet, packet_size, src, dest, size);
    do {
    } while (0);
    return result;
}
/* localdecomp:end func_00121DB0 */

ASM_FUNC("asm/boot_elf/handwritten", func_00121DF0);

ASM_FUNC("asm/boot_elf/handwritten", func_00121F38);

LINKER_REMNANT("asm/boot_elf/remnants", func_00121FE4);

/* localdecomp:start func_00121FE8 */
typedef struct {
    s32 pid;
    void *pkt_table;
    s32 pkt_table_len;
    s32 unk0C;
    s32 unk10;
    void *rdata_table;
    s32 rdata_table_len;
    void *client_table;
    s32 client_table_len;
    s32 rdata_table_idx;
} SifRpcData;
extern s32 sif_rpc_initialized[];
extern u8 sif_rpc_packet_table[];
extern u8 sif_rpc_rdata_table[];
extern u8 sif_rpc_client_table[];
extern SifRpcData sif_rpc_data;

/* Initializes SIF RPC once: brings up SIF commands, sets up the packet pools, registers the
   reply, bind, call and data-request handlers, then waits until the other processor's side is
   ready. The argument is not used. */
void func_00121FE8(s32 mode) {
    extern s32 DIntr(void);
    extern s32 EIntr(void);
    extern void func_001218B8(void);
    extern void sif_add_cmd_handler();
    extern s32 sif_get_sreg(s32);
    extern void sif_rpc_end_handler();
    extern void sif_rpc_bind_handler();
    extern void sif_rpc_request_call();
    extern void sif_rpc_rdata_handler();
    s32 *packet;

    DIntr();
    if (sif_rpc_initialized[0]) {
        EIntr();
        return;
    }
    sif_rpc_initialized[0] = 1;
    EIntr();
    func_001218B8();
    DIntr();
    sif_rpc_data.pkt_table = (void *)((u32)sif_rpc_packet_table | 0x20000000);
    sif_rpc_data.pkt_table_len = 32;
    sif_rpc_data.unk0C = 0;
    sif_rpc_data.unk10 = 0;
    sif_rpc_data.rdata_table = (void *)((u32)sif_rpc_rdata_table | 0x20000000);
    sif_rpc_data.rdata_table_len = 32;
    sif_rpc_data.client_table = (void *)((u32)sif_rpc_client_table | 0x20000000);
    sif_rpc_data.client_table_len = 32;
    sif_rpc_data.rdata_table_idx = 0;
    sif_rpc_data.pid = 1;
    sif_add_cmd_handler(0x80000008, sif_rpc_end_handler, &sif_rpc_data);
    sif_add_cmd_handler(0x80000009, sif_rpc_bind_handler, &sif_rpc_data);
    sif_add_cmd_handler(0x8000000A, sif_rpc_request_call, &sif_rpc_data);
    sif_add_cmd_handler(0x8000000C, sif_rpc_rdata_handler, &sif_rpc_data);
    EIntr();
    if (sif_get_reg_syscall(0x80000002)) {
        return;
    }
    packet = (s32 *)(sif_rpc_packet_table + 64);
    packet[3] = 1;
    sceSifSendCmd(0x80000002, (s32)packet, 16, 0, 0, 0);
    while (sif_get_sreg(0) == 0) {
    }
    sif_set_reg_syscall(0x80000002, 1);
}
/* localdecomp:end func_00121FE8 */

/* localdecomp:start func_00122188 */
extern void sceSifExitCmd(void);
extern s32 sif_rpc_initialized[];
/* Shuts down SIF RPC: shuts down SIF commands and clears the initialized flag. */
void func_00122188(void) {
    sceSifExitCmd();
    sif_rpc_initialized[0] = 0;
}
/* localdecomp:end func_00122188 */

/* localdecomp:start func_001221B0 */
typedef struct {
    u8 pad0[0x10];
    u32 rec_id;
    void *paddr;
    s32 rpc_id;
    u8 pad1C[0x40 - 0x1C];
} SifRpcPacket;
typedef struct {
    s32 last_rpc_id;
    SifRpcPacket *packets;
    s32 count;
} SifRpcPacketPool;
/* Claims a free 64-byte RPC packet from the pool, with interrupts disabled. It marks the slot as
   used, gives it a new non-zero sequence number and returns it, or 0 if all are busy. */
SifRpcPacket *get_available_rpc_packet(SifRpcPacketPool *pool) {
    SifRpcPacket *packet;
    s32 i;
    s32 count;
    s32 rpc_id;
    s32 t;
    DIntr();
    count = pool->count;
    packet = pool->packets;
    for (i = 0; i < count; i++, packet++) {
        if (packet->rec_id & 1) {
            continue;
        }
        packet->rec_id = (i << 16) | 5;
        if (++pool->last_rpc_id == 1) {
            pool->last_rpc_id++;
            rpc_id = 1;
        } else {
            rpc_id = pool->last_rpc_id;
        }
        packet->paddr = packet;
        packet->rpc_id = rpc_id;
        EIntr();
        return packet;
    }
    EIntr();
    return 0;
}
/* localdecomp:end func_001221B0 */

/* localdecomp:start func_00122258 */
typedef struct { u8 pad[0x10]; u32 rec_id; s32 x14; s32 rpc_id; } S_122258;
/* Returns an RPC packet to the pool by clearing its in-use bit and sequence number. */
void sif_rpc_free_packet(S_122258 *packet) {
    packet->rpc_id = 0;
    packet->rec_id &= ~1;
}
/* localdecomp:end func_00122258 */

typedef struct { u8 pad[0x14]; s32 rdata_table; s32 rdata_table_len; u8 pad2[8]; s32 rdata_table_idx; } S_122278;
/* localdecomp:start func_00122278 */
/* Ported from rac4-decomp/src/core/0012A020.c. */
s32 sif_rpc_get_fpacket(S_122278 *rpc_data) {
    s32 index = rpc_data->rdata_table_idx % rpc_data->rdata_table_len;
    s32 packet = rpc_data->rdata_table + (index << 6);
    rpc_data->rdata_table_idx = index + 1;
    return packet;
}
/* localdecomp:end func_00122278 */

/* localdecomp:start func_001222A8 */
typedef struct { u8 pad[0x1C]; u8 *client_table; s32 client_table_len; } S_1222A8;
/* Returns 64-byte slot i of the client packet table, or the next slot of the receive pool if i
   is out of range. */
s32 sif_rpc_get_fpacket_by_index(S_1222A8 *rpc_data, s32 index) {
    if (index < 0 || index >= rpc_data->client_table_len) {
        return sif_rpc_get_fpacket((S_122278 *)rpc_data);
    }
    return (s32)(rpc_data->client_table + (index << 6));
}
/* localdecomp:end func_001222A8 */

/* localdecomp:start func_001222E8 */
#include "cpu.h"
typedef struct {
    S_122258 *packet;
    s32 x4;
    s32 sema;
    u8 padC[8];
    s32 buff;
    s32 gp;
    s32 (*end_func)(s32);
    s32 end_param;
    s32 server;
} SifRpcClient;
typedef struct {
    u8 pad[0x1C];
    SifRpcClient *client;
    u32 cid;
    s32 server;
    s32 buff;
} SifRpcReply;
extern void interrupt_signal_sema_syscall(s32);
/* SIF RPC reply handler. For a call it runs the client's completion callback with the client's
   $gp; for a bind it stores the server and its buffer in the client data. It then wakes the
   waiting semaphore, if any, and frees the request packet. */
void sif_rpc_end_handler(SifRpcReply *reply) {
    SifRpcClient *client;
    switch (reply->cid) {
    case 0x8000000B:
    case 0x8000000C:
        break;
    case 0x8000000A:
        client = reply->client;
        if (client->end_func != 0) {
            void *old_gp = CpuSwapGp((void *)client->gp);
            client->end_func(client->end_param);
            CpuSwapGp(old_gp);
        }
        break;
    case 0x80000009:
        reply->client->server = reply->server;
        reply->client->buff = reply->buff;
        break;
    }
    client = reply->client;
    if (client->sema >= 0) {
        interrupt_signal_sema_syscall(client->sema);
    }
    sif_rpc_free_packet(client->packet);
    client->packet = 0;
}
/* localdecomp:end func_001222E8 */

/* localdecomp:start func_001223B8 */
typedef struct { u8 pad[0x24]; s32 src; s32 dest; s32 size; } S_1223B8;
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
/* Alarm callback that retries sending a data-request reply with its data block. Returns 0 once
   it is sent, or 0x800 to run again after that delay. */
s32 sif_rpc_retry_data_reply(s32 alarm_id, s32 alarm_time, s32 ticks_unused, S_1223B8 *reply) {
    s32 result;
    if (isceSifSendCmd(0x80000008, (s32)reply, 0x40, reply->src, reply->dest, reply->size) != 0) {
        result = 0;
    } else {
        result = 0x800;
    }
    return result;
}
/* localdecomp:end func_001223B8 */
