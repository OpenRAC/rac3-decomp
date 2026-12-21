#include "common.h"
#include "structs/mp_net_reply.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_queue_record(void *, u32, void *);
extern s32 net_apply_create_reply();
extern s32 net_apply_open_reply();
extern s32 net_enqueue_receive();
extern s32 net_apply_control_reply();
/* --- end of declarations from other files --- */

extern void net_pump_rings(void *);
extern s32 func_00127108(s32);
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_ring_destroy(void *);
extern void *net_receive_ring;
extern void *net_send_ring;

/* localdecomp:start net_disconnect_rings */
/* net_disconnect_rings: Drain both rings before and after client shutdown command 0x38 using
 * packet. Free them and return zero or a negative error. */
s32 net_disconnect_rings(void *client, void *packet) {
    s32 i;
    s32 status;

    i = 1000;
    while (i-- != 0) {
        net_pump_rings(client);
        func_00127108(100);
    }
    status = net_rpc_call(client, 0x38, packet, 0, 4);
    if (status < 0) {
        return -0x21E;
    }
    i = 1000;
    while (i-- != 0) {
        net_pump_rings(client);
        func_00127108(100);
    }
    if (net_ring_destroy(net_receive_ring) != 0) {
        return -0x21C;
    }
    if (net_ring_destroy(net_send_ring) != 0) {
        return -0x21C;
    }
    net_send_ring = 0;
    net_receive_ring = 0;
    return 0;
}
/* localdecomp:end net_disconnect_rings */

/* localdecomp:start net_queue_record */
typedef struct {
    u8 *data;
    s32 size;
} RingPayloadSpan;

typedef struct {
    RingPayloadSpan chunks[8];
    s32 total;
    s32 count;
} RingPayloadList;

extern void *net_send_ring;
extern s32 net_ring_reserve();
extern s32 func_001481C0();
extern void *func_0011D380(void *, const void *, u32);

/* net_queue_record: Reserve space for size bytes of header and the segments in list. Gather
 * across a ring wrap. Return zero or -546 if full. */
s32 net_queue_record(void *header, u32 size, void *list) {
    RingPayloadList *gather = list;
    u8 *first;
    u32 firstSize;
    u8 *wrap;
    u32 wrapSize;
    u8 *dst;
    s32 room;
    s32 i;
    u8 *src;
    s32 len;
    s32 copyBytes;

    if (net_ring_reserve(net_send_ring, size + gather->total, &first, &firstSize, &wrap, &wrapSize) != 0) {
        return -0x222;
    }
    dst = first;
    room = firstSize;
    func_0011D380(dst, header, size);
    dst += size;
    room -= size;
    for (i = 0; i < gather->count; i++) {
        src = gather->chunks[i].data;
        len = gather->chunks[i].size;
        if (src == 0 || len <= 0) {
            continue;
        }
        copyBytes = len < room ? len : room;
        if (copyBytes != 0) {
            func_0011D380(dst, src, copyBytes);
            dst += copyBytes;
            src += copyBytes;
            len -= copyBytes;
            room -= copyBytes;
        }
        if (room == 0) {
            dst = wrap;
            room = wrapSize;
        }
        if (len != 0) {
            func_0011D380(dst, src, len);
            dst += len;
            room -= len;
        }
    }
    func_001481C0(net_send_ring, first, wrap);
    return 0;
}
/* localdecomp:end net_queue_record */

extern SocketNode *net_socket_list;

/* localdecomp:start net_apply_create_reply */
/* net_apply_create_reply: Copy the socket value and status from update to the matching ID.
 * Return zero even if absent. */
s32 net_apply_create_reply(SocketNode *update) {
    SocketNode *node = net_socket_list;

    while (node) {
        if (node->id == update->id) {
            node->value = update->value;
            node->status = update->status;
            node = 0;
        } else {
            node = node->next;
        }
    }
    return 0;
}
/* localdecomp:end net_apply_create_reply */

extern SocketNode *net_socket_list;

/* localdecomp:start net_apply_open_reply */
/* net_apply_open_reply: Match update by request ID, copy status and mark the socket ready on
 * success. Return zero. */
s32 net_apply_open_reply(SocketNode *update) {
    SocketNode *node = net_socket_list;

    while (node) {
        if (node->id == update->requestId) {
            node->status = update->status;
            if (!node->status) {
                node->ready = 1;
            }
            node = 0;
        } else {
            node = node->next;
        }
    }
    return 0;
}
/* localdecomp:end net_apply_open_reply */

typedef struct PendingNode {
    u32 command;
    s32 requestId;
    u8 pad08[8];
    s32 id;
    s32 flags;
    void *record;
    s32 wrap;
    u8 pad20[0xC];
    struct PendingNode *link;
    struct PendingNode *next;
} PendingNode;

extern PendingNode *net_socket_list_0014A280;
extern void *net_receive_ring;
extern s32 net_ring_release(void *, void *, s32);

/* localdecomp:start net_enqueue_receive */
/* net_enqueue_receive: Append item to its socket's packet list or release its ring storage if
 * the socket is gone. Return zero. */
s32 net_enqueue_receive(PendingNode *item)
{
    PendingNode *node = net_socket_list_0014A280;
    PendingNode *tail;
    s32 found = 0;

    item->link = 0;
    while (node) {
        if (node->id == item->requestId) {
            if (!node->link) {
                node->link = item;
            } else {
                tail = node->link;
                while (tail) {
                    if (!tail->link) {
                        tail->link = item;
                        break;
                    }
                    tail = tail->link;
                }
            }
            found = 1;
            node = 0;
        } else {
            node = node->next;
        }
    }
    if (!found) {
        net_ring_release(net_receive_ring, item->record, item->wrap);
    }
    return 0;
}
/* localdecomp:end net_enqueue_receive */

typedef struct SocketControlReply {
    s32 pad_00;
    s32 id;
    s32 pad_08;
    s32 pad_0c;
    s32 status;
    void *data;
    void *wrapData;
    s32 dataSize;
    s32 wrapSize;
} SocketControlReply;

typedef struct SocketControlNode {
    s32 pad_00[4];
    s32 id;
    s32 pad_14[5];
    SocketControlReply *state;
    s32 pad_2c;
    struct SocketControlNode *next;
} SocketControlNode;

extern SocketControlNode *net_socket_list_0014A338;

/* localdecomp:start net_apply_control_reply */
/* net_apply_control_reply: Copy status and both spans from src into the matching socket's
 * outstanding request. Return zero. */
s32 net_apply_control_reply(SocketControlReply *src) {
    SocketControlNode *node;

    node = net_socket_list_0014A338;
    while (node != 0) {
        if (node->id == src->id) {
            SocketControlReply *dst = node->state;
            dst->status = src->status;
            dst->data = src->data;
            dst->wrapData = src->wrapData;
            dst->dataSize = src->dataSize;
            dst->wrapSize = src->wrapSize;
            node = 0;
        } else {
            node = node->next;
        }
    }
    return 0;
}
/* localdecomp:end net_apply_control_reply */
TEXT_FILL(1);
