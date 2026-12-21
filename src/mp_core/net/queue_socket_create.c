#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct SocketNode {
    u32 command;
    s32 requestId;
    s32 status;
    s32 ready;
    u32 id;
    s32 value;
    s32 mode;
    s32 localPort;
    s32 remotePort;
    s32 address;
    u8 pad28[8];
    struct SocketNode *next;
} SocketNode;

typedef struct {
    u8 pad00[8];
    s32 socketMode;
    s32 port;
    u8 pad10[4];
    s32 ipAddress;
    u8 pad18[8];
    s32 targetPort;
} SocketParams;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} CreateSegments;

extern u32 net_next_socket_id;
extern SocketNode *net_socket_list;
extern SocketNode *net_socket_tail;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_queue_record(void *, u32, void *);
extern s32 net_ring_alloc(void *, s32);
extern s32 net_ring_free(void *);

LINKER_REMNANT("asm/mp_core/remnants", func_001490D8);
/* localdecomp:start net_queue_socket_create */
/* net_queue_socket_create: Allocate a socket ID, queue params on the network ring and link the
 * node returned in out. Return the queue status or -543 on allocation failure. */
s32 net_queue_socket_create(s32 unusedClient, s32 unusedPacket, SocketNode **out, SocketParams *params) {
    CreateSegments reply;
    SocketNode *node;
    s32 status;
    u32 id;
    SocketNode *entry;

    node = 0;
    *out = 0;
    while (reply.status = 0, reply.count = 0,
           net_ring_alloc(&node, sizeof(SocketNode)) == 0) {
        func_0011D534(node, 0, sizeof(SocketNode));
        entry = node;
        id = net_next_socket_id;
        entry->id = id++;
        entry->command = 0;
        net_next_socket_id = id;
        entry->value = -1;
        entry->mode = params->socketMode;
        entry->localPort = params->port;
        entry->remotePort = params->targetPort;
        entry->address = params->ipAddress;
        status = net_queue_record(node, sizeof(SocketNode), &reply);
        *out = node;
        entry = *out;
        if (net_socket_tail != 0) {
            net_socket_tail->next = entry;
            net_socket_tail = entry;
        } else {
            net_socket_list = entry;
            net_socket_tail = entry;
        }
        goto done;
    }
    status = -0x21F;
done:
    if (status != 0 && node != 0) {
        net_ring_free(&node);
        *out = 0;
    }
    return status;
}
/* localdecomp:end net_queue_socket_create */
