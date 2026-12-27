#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_rpc_bind_handler.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
extern int delete_sema_syscall();
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
typedef struct SifRpcBindHandlerSifRpcServer {
    s32 unk_00;
    u8 pad_04[0x4];
    s32 buff;
    u8 pad_0C[0x2c];
    struct SifRpcBindHandlerSifRpcServer *unk_38;
} SifRpcBindHandlerSifRpcServer;
typedef struct SifRpcBindHandlerSifRpcQueue {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ SifRpcBindHandlerSifRpcServer *unk_08;
    /* 0x0C */ u8 pad2[8];
    /* 0x14 */ struct SifRpcBindHandlerSifRpcQueue *unk_14;
} SifRpcBindHandlerSifRpcQueue;
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ SifRpcBindHandlerSifRpcQueue *unk_28;
} S_1224D0;

/* localdecomp:start func_00122560 */
/* libkernl: SIF RPC bind request handler (answers with the service found); 2.9-ee-991111 */
typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 paddr;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ s32 client;
    /* 0x20 */ s32 sid;
} SifRpcBindHandlerSifBindRequest;
typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ s32 paddr;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ s32 client;
    /* 0x20 */ s32 cid;
    /* 0x24 */ s32 server;
    /* 0x28 */ s32 buff;
} SifRpcBindHandlerSifBindReply;

extern void i_set_alarm(s32, void *, void *);
extern s32 sif_rpc_get_fpacket(SifRpcData *);
extern SifRpcBindHandlerSifRpcServer *sif_rpc_search_svdata(s32, S_1224D0 *);
extern s32 sif_rpc_retry_bind_reply(s32, s32, s32, s32);

/* Answers a bind request from the other processor with the address of the server, or 0 if there
   is none. */
void sif_rpc_bind_handler(SifRpcBindHandlerSifBindRequest *request, void *rpc_data) {
    SifRpcBindHandlerSifBindReply *reply;
    SifRpcBindHandlerSifRpcServer *server;

    reply = (SifRpcBindHandlerSifBindReply *)sif_rpc_get_fpacket(rpc_data);
    {
        s32 packet_addr = request->paddr;
        s32 client_data = request->client;
        reply->client = client_data;
        reply->paddr = packet_addr;
    }
    reply->cid = 0x80000009;
    server = sif_rpc_search_svdata(request->sid, rpc_data);
    if (server == 0) {
        reply->server = 0;
        reply->buff = 0;
    } else {
        reply->server = (s32)server;
        reply->buff = server->buff;
    }
    if (isceSifSendCmd(0x80000008, (s32)reply, 0x40, 0, 0, 0) == 0) {
        i_set_alarm(0x800, sif_rpc_retry_bind_reply, reply);
    }
}
/* localdecomp:end func_00122560 */

/* localdecomp:start func_00122630 */
typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    s32 unk_0C;
    s32 unk_10;
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} SifRpcBindHandlerSifRpcClient;


extern u8 sif_rpc_data[];
extern char sif_bind_sema_name[];
extern SifBindPacket *get_available_rpc_packet(void *);
extern s32 create_sema_syscall(SemaCreateParams *);
extern s32 delete_sema_syscall(s32);
extern void wait_sema_syscall(s32);

/* Binds an RPC client to the server with service id rno on the other processor. Mode bit 0
   returns without waiting. Returns 0, -1 if no packet is free, -2 if the send fails or -3 if the
   semaphore cannot be created. */
s32 sif_bind_rpc(SifRpcBindHandlerSifRpcClient *client, s32 service_id, s32 mode) {
    SifBindPacket *packet;
    SemaCreateParams sema_params;

    client->unk_10 = 0;
    client->server = 0;
    packet = get_available_rpc_packet(sif_rpc_data);
    if (packet == 0) {
        return -1;
    }
    client->pkt = packet;
    client->rpc_id = packet->rpc_id;
    packet->rno = service_id;
    packet->paddr = packet;
    packet->client = client;
    if (!(mode & 1)) {
        sema_params.option = 1;
        sema_params.name = sif_bind_sema_name;
        sema_params.init_count = 0;
        client->sema = create_sema_syscall(&sema_params);
        if (client->sema < 0) {
            sif_rpc_free_packet(packet);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, (s32)packet, 0x40, 0, 0, 0) == 0) {
            sif_rpc_free_packet(packet);
            delete_sema_syscall(client->sema);
            return -2;
        }
        wait_sema_syscall(client->sema);
        delete_sema_syscall(client->sema);
        return 0;
    }
    client->sema = -1;
    if (sceSifSendCmd(0x80000009, (s32)packet, 0x40, 0, 0, 0) == 0) {
        sif_rpc_free_packet(packet);
        return -2;
    }
    return 0;
}
/* localdecomp:end func_00122630 */
