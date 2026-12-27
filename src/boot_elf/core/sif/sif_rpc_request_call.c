#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00122780 */
typedef struct SifRpcServerData {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 send_size;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 client;
    /* 0x20 */ void *paddr;
    /* 0x24 */ s32 fno;
    /* 0x28 */ s32 receive;
    /* 0x2C */ s32 recv_size;
    /* 0x30 */ s32 rmode;
    /* 0x34 */ s32 rec_id;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ struct SifRpcServerData *next;
    /* 0x40 */ struct SifRpcCallQueue *queue;
} SifRpcServerData;
typedef struct SifRpcCallQueue {
    /* 0x00 */ s32 thread_id;
    /* 0x04 */ s32 active;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 first;
    /* 0x10 */ s32 last;
} SifRpcCallQueue;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 rec_id;
    /* 0x14 */ void *paddr;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 client;
    /* 0x20 */ s32 fno;
    /* 0x24 */ s32 send_size;
    /* 0x28 */ s32 receive;
    /* 0x2C */ s32 recv_size;
    /* 0x30 */ s32 rmode;
    /* 0x34 */ SifRpcServerData *server;
} SifRpcCallRequest;
extern void iWakeupThread(s32);
/* SIF RPC call request handler: appends the server to its queue's list of pending requests,
   copies the request's arguments into the server data, and wakes the serving thread if there is
   one and it is idle. */
void sif_rpc_request_call(SifRpcCallRequest *request) {
    SifRpcServerData *server = request->server;
    SifRpcCallQueue *queue = server->queue;
    if (queue->first == 0) {
        queue->first = (s32)server;
    } else {
        ((SifRpcServerData *)queue->last)->next = server;
    }
    queue->last = (s32)server;
    server->paddr = request->paddr;
    server->client = request->client;
    server->fno = request->fno;
    server->send_size = request->send_size;
    server->receive = request->receive;
    server->recv_size = request->recv_size;
    server->rmode = request->rmode;
    server->rec_id = request->rec_id;
    if (queue->thread_id >= 0 && queue->active == 0) {
        iWakeupThread(queue->thread_id);
    }
}
/* localdecomp:end func_00122780 */
