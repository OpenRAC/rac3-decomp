#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_rpc_rdata_handler.h"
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

/* localdecomp:start func_001223F8 */
typedef struct {
    u8 pad0[0x10];
    u32 rec_id;
    int paddr;
    int unk_18;
    int client;
    int src;
    int dest;
    int size;
} SifRpcRdataHandlerSifRdataRequest;
typedef struct {
    u8 pad0[0x14];
    int paddr;
    int unk_18;
    int client;
    int cid;
    int src;
    int dest;
    int size;
} SifRpcRdataHandlerSifRdataReply;
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void i_set_alarm();
extern int sif_rpc_retry_data_reply();

/* SIF RPC handler for a request to fetch data: builds the reply packet and sends it together
   with the requested block, from the request's source to its destination. If the send fails, it
   sets an alarm to retry. */
void sif_rpc_rdata_handler(SifRpcRdataHandlerSifRdataRequest *request, void *rpc_data)
{
    SifRpcRdataHandlerSifRdataReply *reply;
    int paddr;

    if (request->rec_id & 4) {
        reply = (SifRpcRdataHandlerSifRdataReply *)sif_rpc_get_fpacket_by_index(rpc_data, request->rec_id >> 16);
    } else {
        reply = (SifRpcRdataHandlerSifRdataReply *)sif_rpc_get_fpacket(rpc_data);
    }
    paddr = request->paddr;
    reply->client = request->client;
    reply->paddr = paddr;
    reply->cid = 0x8000000C;
    reply->src = request->src;
    reply->dest = request->dest;
    reply->size = request->size;
    if (isceSifSendCmd(0x80000008, (s32)reply, 0x40, request->src, request->dest, request->size) == 0) {
        i_set_alarm(0x800, sif_rpc_retry_data_reply, reply);
    }
}
/* localdecomp:end func_001223F8 */
