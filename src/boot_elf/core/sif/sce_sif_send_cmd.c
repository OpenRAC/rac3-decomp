#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00121D70(s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u8 type;
    u8 id;
} Ent_11FA10;
typedef struct {
    s32 x0;
    s32 x4;
    Ent_11FA10 ent[0x200];
} Q_11FA10;
extern s32 D_152800;
extern char D_00150788[];
extern s32 func_0011EE60_0011FA10(s32);
extern void func_0011ED50(s32);
extern void func_0011ECD0(s32);
extern void func_0011ED90(s32);
extern void func_001217E0(const char *, ...);
typedef struct {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u32 attr;
    u32 option;
    u8 pad24[0x30 - 0x24];
} ThreadParam_11FAE8;
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_11FAE8;
extern int D_0013DBF0;
extern int D_152800;
extern int D_152808[];
extern u8 D_152400[];
extern u8 D_1DC8B0[];
extern char D_001507B0[];
extern int func_0011EE20();
extern int func_0011EE30();
extern int func_0011EC20();
extern int func_0011FD40();
extern int func_0011ED10();
extern int func_0011ECB0();
extern void func_0011FA10();
typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stackSize;
    s32 pad[8];
} ThreadInfo_11FD40;
extern s32 func_0011F860(void);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 func_0011ED20(s32, ThreadInfo_11FD40 *);
extern s32 func_0011EC40(s32, s32);
extern s32 func_0011F250(s32, s32 *);
extern u8 D_152C10[];
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; u8 x10[0x10]; } S_120038;
extern S_120038 D_152C40;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_120060;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
typedef struct {
    s32 fd;
    volatile s32 count;
    volatile u32 len;
    volatile s32 xC;
    u8 *ptr;
    u8 *buf;
    R_120060 *ring;
} S_1200E0;
extern char D_001507E0[];
extern char D_00150808[];
extern char D_00150820[];
extern char D_00150838[];
extern void func_00120060_001200E0();
extern void func_001217E0(const char *, ...);
typedef struct {
    s32 sock;
    volatile s32 len;
    s32 pad8;
    volatile s32 busy;
    s8 *pkt;
} St_120278;
extern volatile St_120278 D_152D50;
extern u8 D_152D80[];
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 func_0011FF30(s32, s8);
extern s32 func_0011FF60(s32);
typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} Ring_1203F0;
typedef struct {
    u8 pad0[0x18];
    Ring_1203F0 *f18;
} Sio_1203F0;
extern Sio_1203F0 D_152D50_001203F0;
extern void func_001200A0();
extern int D_0013DBF4;
extern char D_153000[];
extern s32 func_00120010();
extern void func_001205B8(s32);
extern void func_00120668(s32);
extern s32 func_00120908_00121718(void *, void *, s32, s32, void *);
extern void func_00121620(void);
extern s32 func_00121678();
extern s32 func_00120908();
extern s32 func_00124920();
extern s32 func_00124970();
extern s32 func_001216A0();
extern s32 func_00120908();
extern s32 func_00124920();
extern s32 func_00124970();
typedef struct { u8 pad[0x10]; s32 x10; s32 x14; } A_121860;
typedef struct { u8 pad[0x1C]; s32 *x1C; } B_121860;
typedef struct { u8 pad[0x10]; s32 x10; } A_121880;
typedef struct { u8 pad[0x8]; s32 x8; } B_121880;
extern s32 D_153300[];
typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 *f1C;
} S_1218B8;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    s32 pad;
} H_1218B8;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    void *f10;
} P_1218B8;
extern s32 D_0013DBF8[];
extern s32 D_153300[];
extern s32 D_153154[];
extern u8 D_153080[];
extern u8 D_153100[];
extern S_1218B8 D_153158;
extern H_1218B8 D_153180[];
extern P_1218B8 D_153140;
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern void func_0011F0A0(s32);
extern void func_0011F200(void);
extern s32 func_0011EB30(s32, void *, s32);
extern s32 func_0011F9A8(s32);
extern u32 func_0011F230();
extern s32 func_0011F220(s32, s32);
extern void func_00121880();
extern void func_00121860();
extern void func_00121DF0();
extern s32 func_0011F940(s32);
extern s32 func_0011EB50(s32, s32);
extern s32 D_153154[];
extern s32 D_0013DBF8[];
typedef struct { s32 a; s32 b; s32 c; } E_121BE8;
extern E_121BE8 *D_153164[];
extern E_121BE8 *D_15316C[];
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    s32 cid;
    u32 opt;
} Hdr_121C38;
typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} Dma_121C38;
extern void *D_153160;
extern void func_00121F38(void *, s32);
extern s32 func_0011F1F0(Dma_121C38 *, s32);
extern s32 func_0011F1E0(Dma_121C38 *, s32);

/* localdecomp:start func_00121D70 */
extern s32 func_00121C38();
/* Sends SIF command cid for code running outside an interrupt handler: a packet plus an optional
   data block. Returns the result of the DMA request, 0 on failure. */
s32 func_00121D70(s32 cid, s32 packet, s32 packet_size, s32 src, s32 dest, s32 size) {
    s32 result;
    result = func_00121C38(cid, 0, packet, packet_size, src, dest, size);
    do {
    } while (0);
    return result;
}
/* localdecomp:end func_00121D70 */

/* localdecomp:start func_00121DB0 */
extern s32 func_00121C38();
/* Sends SIF command cid for code running inside an interrupt handler: a packet plus an optional
   data block. Returns the result of the DMA request, 0 on failure. */
s32 func_00121DB0(s32 cid, s32 packet, s32 packet_size, s32 src, s32 dest, s32 size) {
    s32 result;
    result = func_00121C38(cid, 1, packet, packet_size, src, dest, size);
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
} SifRpcData_121FE8;
extern s32 D_0013DBFC[];
extern u8 D_153380[];
extern u8 D_153B80[];
extern u8 D_154380[];
extern SifRpcData_121FE8 D_154B80;

/* Initializes SIF RPC once: brings up SIF commands, sets up the packet pools, registers the
   reply, bind, call and data-request handlers, then waits until the other processor's side is
   ready. The argument is not used. */
void func_00121FE8(s32 mode) {
    extern s32 func_00124920(void);
    extern s32 func_00124970(void);
    extern void func_001218B8(void);
    extern void func_00121B70();
    extern s32 func_00121890(s32);
    extern void func_001222E8();
    extern void func_00122560();
    extern void func_00122780();
    extern void func_001223F8();
    s32 *packet;

    func_00124920();
    if (D_0013DBFC[0]) {
        func_00124970();
        return;
    }
    D_0013DBFC[0] = 1;
    func_00124970();
    func_001218B8();
    func_00124920();
    D_154B80.pkt_table = (void *)((u32)D_153380 | 0x20000000);
    D_154B80.pkt_table_len = 32;
    D_154B80.unk0C = 0;
    D_154B80.unk10 = 0;
    D_154B80.rdata_table = (void *)((u32)D_153B80 | 0x20000000);
    D_154B80.rdata_table_len = 32;
    D_154B80.client_table = (void *)((u32)D_154380 | 0x20000000);
    D_154B80.client_table_len = 32;
    D_154B80.rdata_table_idx = 0;
    D_154B80.pid = 1;
    func_00121B70(0x80000008, func_001222E8, &D_154B80);
    func_00121B70(0x80000009, func_00122560, &D_154B80);
    func_00121B70(0x8000000A, func_00122780, &D_154B80);
    func_00121B70(0x8000000C, func_001223F8, &D_154B80);
    func_00124970();
    if (func_0011F230(0x80000002)) {
        return;
    }
    packet = (s32 *)(D_153380 + 64);
    packet[3] = 1;
    func_00121D70(0x80000002, (s32)packet, 16, 0, 0, 0);
    while (func_00121890(0) == 0) {
    }
    func_0011F220(0x80000002, 1);
}
/* localdecomp:end func_00121FE8 */

/* localdecomp:start func_00122188 */
extern void func_00121B38(void);
extern s32 D_0013DBFC[];
/* Shuts down SIF RPC: shuts down SIF commands and clears the initialized flag. */
void func_00122188(void) {
    func_00121B38();
    D_0013DBFC[0] = 0;
}
/* localdecomp:end func_00122188 */

/* localdecomp:start func_001221B0 */
typedef struct {
    u8 pad0[0x10];
    u32 rec_id;
    void *paddr;
    s32 rpc_id;
    u8 pad1C[0x40 - 0x1C];
} E_001221B0;
typedef struct {
    s32 last_rpc_id;
    E_001221B0 *packets;
    s32 count;
} P_001221B0;
/* Claims a free 64-byte RPC packet from the pool, with interrupts disabled. It marks the slot as
   used, gives it a new non-zero sequence number and returns it, or 0 if all are busy. */
E_001221B0 *func_001221B0(P_001221B0 *pool) {
    E_001221B0 *packet;
    s32 i;
    s32 count;
    s32 rpc_id;
    s32 t;
    func_00124920();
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
        func_00124970();
        return packet;
    }
    func_00124970();
    return 0;
}
/* localdecomp:end func_001221B0 */

/* localdecomp:start func_00122258 */
typedef struct { u8 pad[0x10]; u32 rec_id; s32 x14; s32 rpc_id; } S_122258;
/* Returns an RPC packet to the pool by clearing its in-use bit and sequence number. */
void func_00122258(S_122258 *packet) {
    packet->rpc_id = 0;
    packet->rec_id &= ~1;
}
/* localdecomp:end func_00122258 */

typedef struct { u8 pad[0x14]; s32 rdata_table; s32 rdata_table_len; u8 pad2[8]; s32 rdata_table_idx; } S_122278;
/* localdecomp:start func_00122278 */
/* Ported from rac4-decomp/src/core/0012A020.c. */
s32 func_00122278(S_122278 *rpc_data) {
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
s32 func_001222A8(S_1222A8 *rpc_data, s32 index) {
    if (index < 0 || index >= rpc_data->client_table_len) {
        return func_00122278((S_122278 *)rpc_data);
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
} Q_1222E8;
typedef struct {
    u8 pad[0x1C];
    Q_1222E8 *client;
    u32 cid;
    s32 server;
    s32 buff;
} P_1222E8;
extern void func_0011EE50(s32);
/* SIF RPC reply handler. For a call it runs the client's completion callback with the client's
   $gp; for a bind it stores the server and its buffer in the client data. It then wakes the
   waiting semaphore, if any, and frees the request packet. */
void func_001222E8(P_1222E8 *reply) {
    Q_1222E8 *client;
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
        func_0011EE50(client->sema);
    }
    func_00122258(client->packet);
    client->packet = 0;
}
/* localdecomp:end func_001222E8 */

/* localdecomp:start func_001223B8 */
typedef struct { u8 pad[0x24]; s32 src; s32 dest; s32 size; } S_1223B8;
extern s32 func_00121DB0(s32, s32, s32, s32, s32, s32);
/* Alarm callback that retries sending a data-request reply with its data block. Returns 0 once
   it is sent, or 0x800 to run again after that delay. */
s32 func_001223B8(s32 alarm_id, s32 alarm_time, s32 ticks_unused, S_1223B8 *reply) {
    s32 result;
    if (func_00121DB0(0x80000008, (s32)reply, 0x40, reply->src, reply->dest, reply->size) != 0) {
        result = 0;
    } else {
        result = 0x800;
    }
    return result;
}
/* localdecomp:end func_001223B8 */
