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

LINKER_REMNANT("asm/boot_elf/remnants", func_001224C8);

/* localdecomp:start func_001224D0 */
typedef struct SifRpcSearchSvdataSifRpcServer {
    /* 0x00 */ s32 sid;
    /* 0x04 */ u8 pad[0x34];
    /* 0x38 */ struct SifRpcSearchSvdataSifRpcServer *next;
} SifRpcSearchSvdataSifRpcServer;
typedef struct SifRpcSearchSvdataSifRpcQueue {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ SifRpcSearchSvdataSifRpcServer *servers;
    /* 0x0C */ u8 pad2[8];
    /* 0x14 */ struct SifRpcSearchSvdataSifRpcQueue *next;
} SifRpcSearchSvdataSifRpcQueue;
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ SifRpcSearchSvdataSifRpcQueue *queues;
} SifRpcSearchSvdataSifRpcQueueListView;
/* Searches every RPC data queue for the server with the given service id and returns it, or 0. */
SifRpcSearchSvdataSifRpcServer *sif_rpc_search_svdata(s32 service_id, SifRpcSearchSvdataSifRpcQueueListView *rpc_data) {
    SifRpcSearchSvdataSifRpcQueue *queue;
    SifRpcSearchSvdataSifRpcServer *server;
    for (queue = rpc_data->queues; queue != 0; queue = queue->next) {
        for (server = queue->servers; server != 0; server = server->next) {
            if (server->sid == service_id) {
                return server;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_001224D0 */

/* localdecomp:start func_00122520 */
/* Alarm callback that retries sending a bind reply. Returns 0 once it is sent, or 0x800 to run
   again after that delay. */
s32 sif_rpc_retry_bind_reply(s32 a, s32 b, s32 c, s32 reply) {
    s32 result;
    if (isceSifSendCmd(0x80000008, reply, 0x40, 0, 0, 0) != 0) {
        result = 0;
    } else {
        result = 0x800;
    }
    return result;
}
/* localdecomp:end func_00122520 */
