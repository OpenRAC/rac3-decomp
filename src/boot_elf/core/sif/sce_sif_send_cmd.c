#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_sif_send_cmd.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 DIntr();
extern s32 EIntr();
extern u32 sif_get_reg_syscall();
extern s32 sif_set_reg_syscall(s32, s32);
extern void sif_cmd_interrupt_handler();
extern void cache_write_back(void *, s32);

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
    s32 unk_0C;
    s32 unk_10;
    void *rdata_table;
    s32 rdata_table_len;
    void *client_table;
    s32 client_table_len;
    s32 rdata_table_idx;
} SceSifSendCmdSifRpcData;
extern s32 sif_rpc_initialized[];
extern u8 sif_rpc_packet_table[];
extern u8 sif_rpc_rdata_table[];
extern u8 sif_rpc_client_table[];
extern SceSifSendCmdSifRpcData sif_rpc_data;

/* Initializes SIF RPC once: brings up SIF commands, sets up the packet pools, registers the
   reply, bind, call and data-request handlers, then waits until the other processor's side is
   ready. The argument is not used. */
void sif_init_rpc(s32 mode) {
    extern s32 DIntr(void);
    extern s32 EIntr(void);
    extern void sce_sif_init_cmd(void);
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
    sce_sif_init_cmd();
    DIntr();
    sif_rpc_data.pkt_table = (void *)((u32)sif_rpc_packet_table | 0x20000000);
    sif_rpc_data.pkt_table_len = 32;
    sif_rpc_data.unk_0C = 0;
    sif_rpc_data.unk_10 = 0;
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
/* Shuts down SIF RPC: shuts down SIF commands and clears the initialized flag. */
void sif_exit_rpc_boot(void) {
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
} SceSifSendCmdSifRpcPacket;
typedef struct {
    s32 last_rpc_id;
    SceSifSendCmdSifRpcPacket *packets;
    s32 count;
} SifRpcPacketPool;
/* Claims a free 64-byte RPC packet from the pool, with interrupts disabled. It marks the slot as
   used, gives it a new non-zero sequence number and returns it, or 0 if all are busy. */
SceSifSendCmdSifRpcPacket *get_available_rpc_packet(SifRpcPacketPool *pool) {
    SceSifSendCmdSifRpcPacket *packet;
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
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u32 rec_id;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 rpc_id;
} S_122258;
/* Returns an RPC packet to the pool by clearing its in-use bit and sequence number. */
void sif_rpc_free_packet(S_122258 *packet) {
    packet->rpc_id = 0;
    packet->rec_id &= ~1;
}
/* localdecomp:end func_00122258 */

typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 rdata_table;
    /* 0x18 */ s32 rdata_table_len;
    /* 0x1C */ u8 pad2[8];
    /* 0x24 */ s32 rdata_table_idx;
} S_122278;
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
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ u8 *client_table;
    /* 0x20 */ s32 client_table_len;
} S_1222A8;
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
    s32 unk_04;
    s32 sema;
    u8 padC[8];
    s32 buff;
    s32 gp;
    s32 (*end_func)(s32);
    s32 end_param;
    s32 server;
} SceSifSendCmdSifRpcClient;
typedef struct {
    u8 pad[0x1C];
    SceSifSendCmdSifRpcClient *client;
    u32 cid;
    s32 server;
    s32 buff;
} SifRpcReply;
extern void interrupt_signal_sema_syscall(s32);
/* SIF RPC reply handler. For a call it runs the client's completion callback with the client's
   $gp; for a bind it stores the server and its buffer in the client data. It then wakes the
   waiting semaphore, if any, and frees the request packet. */
void sif_rpc_end_handler(SifRpcReply *reply) {
    SceSifSendCmdSifRpcClient *client;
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
typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ s32 src;
    /* 0x28 */ s32 dest;
    /* 0x2C */ s32 size;
} S_1223B8;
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
