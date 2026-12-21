#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sce_sif_init_iop_heap */
typedef struct { u8 pad[0x24]; s32 server; } HeapClient_123B10;
extern HeapClient_123B10 mp_iop_heap_client;
extern s32 mp_iop_heap_status;
/* mp_sce_sif_init_iop_heap: Bind IOP heap service 0x80000003, retrying until the server
 * appears. Return zero once bound or -1 on RPC failure. */
s32 mp_sce_sif_init_iop_heap(void) {
    extern s32 sce_sif_bind_rpc(HeapClient_123B10 *, s32, s32);
    s32 delay;

    while (1) {
        if (sce_sif_bind_rpc(&mp_iop_heap_client, 0x80000003, 0) < 0) {
            return -1;
        }
        if (mp_iop_heap_client.server != 0) {
            mp_iop_heap_status = 0;
            break;
        }
        delay = 0x100000;
        while (--delay != -1) {
        }
    }
    return 0;
}
/* localdecomp:end mp_sce_sif_init_iop_heap */

extern s32 mp_iop_heap_status;
extern u8 mp_iop_heap_client_0012B940[64];
extern s32 mp_iop_heap_reply;
extern s32 mp_iop_heap_request;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start iop_alloc_bytes */
/* iop_alloc_bytes: Request bytes from the IOP heap with operation 1. Return the remote
 * address or zero on failure. */
s32 iop_alloc_bytes(s32 bytes) {
    if (mp_iop_heap_status < 0) {
        return 0;
    }

    mp_iop_heap_request = bytes;
    if (sce_sif_call_rpc(mp_iop_heap_client_0012B940, 1, 0, &mp_iop_heap_request, 4, &mp_iop_heap_reply, 4, 0, 0) < 0) {
        return 0;
    }

    return mp_iop_heap_reply;
}
/* localdecomp:end iop_alloc_bytes */

/* localdecomp:start sce_sif_alloc_iop_heap */
extern s32 mp_iop_heap_status_0012B9B0[];
extern s32 mp_iop_heap_request_0012B9B0[];
extern s32 mp_iop_heap_client_0012B9B0[];
extern s32 mp_iop_heap_reply_0012B9B0[];
extern s32 sce_sif_call_rpc();

/* sce_sif_alloc_iop_heap: Ask heap operation 4 for bytes with mode and option. Callers
 * loading modules pass zero for both. Return the IOP address or zero on failure. */
s32 sce_sif_alloc_iop_heap(s32 mode, s32 bytes, s32 option) {
    s32 status;
    if (mp_iop_heap_status_0012B9B0[0] < 0) {
        return 0;
    }
    mp_iop_heap_request_0012B9B0[0] = bytes;
    mp_iop_heap_request_0012B9B0[1] = mode;
    mp_iop_heap_request_0012B9B0[2] = option;
    status = sce_sif_call_rpc(mp_iop_heap_client_0012B9B0, 4, 0, mp_iop_heap_request_0012B9B0, 0xC, mp_iop_heap_reply_0012B9B0, 4, 0, 0);
    if (status >= 0) {
        return mp_iop_heap_reply_0012B9B0[0];
    }
    return 0;
}
/* localdecomp:end sce_sif_alloc_iop_heap */

extern s32 mp_iop_heap_status;
extern u8 mp_iop_heap_client_0012B940[64];
extern s32 mp_iop_heap_reply;
extern s32 mp_iop_heap_request;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start iop_free */
/* iop_free: Free address through IOP heap operation 2. Return the reply, -1 on RPC failure or
 * zero when unbound. */
s32 iop_free(s32 address) {
    if (mp_iop_heap_status < 0) {
        return 0;
    }

    mp_iop_heap_request = address;
    if (sce_sif_call_rpc(mp_iop_heap_client_0012B940, 2, 0, &mp_iop_heap_request, 4, &mp_iop_heap_reply, 4, 0, 0) < 0) {
        return -1;
    }

    return mp_iop_heap_reply;
}
/* localdecomp:end iop_free */
