#include "structs/mp_dme_item.h"
#include "common.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern PoolEntry *dme_find_free_remote(DmePool *);
extern void dme_make_packet_header(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 dme_queue_packet(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
extern s32 dme_read_retry_state();
extern s32 dme_extend_queued_packet(DmeEndpointState *, DmeRemote *, u8, DmeBlock *, s32, s32);
extern s32 dme_write_queued_header(u8 *, const PacketAddress *);
extern s32 dme_flush_remote(DmeEndpointState *, DmeRemote *);
extern s32 dme_flush_broadcasts(DmeEndpointState *);
extern s32 dme_receive_datagrams(DmeEndpointState *);
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_find_free_remote */
/* dme_find_free_remote: Clear and return the first inactive entry in the endpoint pool, or null
 * when full. */
PoolEntry *dme_find_free_remote(DmePool *pool) {
    PoolEntry *entry = pool->entries;
    u32 index;

    for (index = 0; index < pool->count; index++, entry++) {
        if (entry->active == 0) {
            func_0011D534(entry, 0, sizeof(PoolEntry));
            return entry;
        }
    }
    return 0;
}
/* localdecomp:end dme_find_free_remote */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_make_packet_header */
/* dme_make_packet_header: Initialize the 12-byte packet header from the endpoint, optional
 * remote and flags. Assign a nonzero sequence for sequenced sends. */
void dme_make_packet_header(DmeEndpointState *endpoint, DmeRemote *remote, u8 flags, DmePacketHeader *header) {
    func_0011D534(header, 0, 12);
    header->channel = endpoint->slot.playerId;
    if (remote)
        header->id = remote->value;
    else
        header->id = endpoint->id;
    header->flags = flags;
    /* Reliable packets use the remote sequence. Flag 2 alone uses the endpoint sequence. */
    if (flags & 4) {
        if (remote) {
            header->sequence = remote->sequence;
            remote->sequence++;
            if (!remote->sequence)
                remote->sequence++;
        }
        return;
    }
    if (flags & 2) {
        header->sequence = endpoint->sequence;
        endpoint->sequence++;
        if (!endpoint->sequence)
            endpoint->sequence++;
    }
}
/* localdecomp:end dme_make_packet_header */

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern DmeBlock *dme_block_tail(DmeWriteCursor *);
extern s32 dme_block_insert(DmeWriteCursor *, DmeBlock *, const void *, u32);

/* localdecomp:start dme_queue_packet */
/* dme_queue_packet: Append a header and optional payload of the given length to the remote's
 * send queue using endpoint scratch space. Return zero or 10 on failure. */
s32 dme_queue_packet(DmeEndpointState *endpoint, DmeRemote *remote, DmePacketHeader *header, s32 payloadAddress,
                  s32 length)
{
    u8 *buffer;
    /* The queue stores 12 bytes of retry state before the 12-byte wire header. */
    u32 recordSize = 0x18;
    DmeBlock *block;
    s32 result;

    header->length = length;
    buffer = endpoint->buffer;
    func_0011D534(buffer, 0, 0xC);
    __builtin_memcpy(buffer + 0xC, (u8 *)header, sizeof(DmePacketHeader));
    if (payloadAddress != 0 && length != 0) {
        func_0011D380(buffer + 0x18, (void *)payloadAddress, length);
        recordSize = length + 0x18;
        func_0011D534(buffer + recordSize, 0, 4);
        recordSize = length + 0x1C;
    }
    block = dme_block_tail(&remote->first);
    result = 0;
    if (block == 0) {
        result = 10;
    }
    if (dme_block_insert(&remote->first, block, endpoint->buffer, recordSize) != 0) {
        result = 10;
    }
    if (result != 0 && (header->flags & 4)) {
        remote->sequence--;
    }
    return result;
}
/* localdecomp:end dme_queue_packet */
/* localdecomp:start dme_extend_queued_packet */
/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} SendHeader;

extern s32 dme_read_queued_header(u8 *, PacketAddress *);
extern u8 *dme_block_payload(u8 *);
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern s32 dme_block_remove(DmeWriteCursor *, DmeBlock *);
extern s32 func_0011D2EC(const void *, const void *, u32);

/* dme_extend_queued_packet: Append the payload at the given address and length to a queued node
 * for this remote. Rebuild its flags in endpoint scratch space. Return zero or a queue error. */
s32 dme_extend_queued_packet(DmeEndpointState *endpoint, DmeRemote *remote, u8 flags, DmeBlock *node, s32 payloadAddress,
                  s32 length) {
    SendHeader updated;
    SendHeader oldHeader;
    u8 *buffer = endpoint->buffer;
    s32 renumbered = 0;
    u32 size;

    if (!node) {
        return 1;
    }
    if (!payloadAddress) {
        return 1;
    }
    if (!length) {
        return 1;
    }
    dme_read_queued_header((u8 *)node, &updated.address);
    /* A five-byte acknowledgement can share a fresh packet with the new data. */
    if ((updated.word & 0xFFFF00FF) == 0x50020) {
        __builtin_memcpy(&oldHeader, &updated, sizeof(oldHeader));
        renumbered = 1;
        dme_make_packet_header(endpoint, remote, flags, &updated.header);
        updated.header.length = oldHeader.header.length + length;
        updated.header.flags = (updated.header.flags | oldHeader.header.flags) | 0x40;
    } else {
        updated.header.length = updated.header.length + length;
        updated.header.flags = updated.header.flags | (flags & 7);
    }
    dme_read_queued_header((u8 *)node, &oldHeader.address);
    func_0011D380(buffer, dme_block_payload((u8 *)node), node ? node->size : 0);
    size = node ? node->size - 4 : -4;
    func_0011D380(buffer + size, (void *)payloadAddress, length);
    size += length;
    func_0011D534(buffer + size, 0, 4);
    __builtin_memcpy(buffer + 0xC, &updated, sizeof(PacketAddress));
    if (dme_block_insert(&remote->first, node, buffer, size + 4) != 0) {
        if (renumbered) {
            remote->sequence--;
        }
        return 10;
    }
    node = dme_block_head(&remote->first);
    while (node) {
        dme_read_queued_header((u8 *)node, &updated.address);
        if (func_0011D2EC(&updated, &oldHeader, sizeof(PacketAddress)) == 0) {
            dme_block_remove(&remote->first, node);
            return 0;
        }
        node = node ? node->next : 0;
    }
    return 0;
}
/* localdecomp:end dme_extend_queued_packet */

typedef struct {
    u8 bytes[12];
} SendRetryBytes;

extern u8 *dme_block_payload(u8 *);

/* localdecomp:start dme_read_retry_state */
/* dme_read_retry_state: Copy the first 12 bytes of a queued block into the retry record. Return
 * 10 for an empty or missing block or zero on success. */
s32 dme_read_retry_state(DmeBlock *block, SendRetryBytes *retry) {
    if (block && block->size) {
        const SendRetryBytes *src = (const SendRetryBytes *)dme_block_payload((u8 *)block);
        *retry = *src;
        return 0;
    }
    return 10;
}
/* localdecomp:end dme_read_retry_state */

extern u8 *dme_block_payload(u8 *record);

/* localdecomp:start dme_write_retry_state */
/* dme_write_retry_state: Overwrite the retry record at the start of a send block. Return one
 * for a missing block or zero. */
s32 dme_write_retry_state(u8 *block, const PacketAddress *retry) {
    if (!block) {
        return 1;
    }
    __builtin_memcpy(dme_block_payload(block), retry, sizeof(*retry));
    return 0;
}
/* localdecomp:end dme_write_retry_state */

/* localdecomp:start dme_read_queued_header */
/* dme_read_queued_header: Copy the packet header after the block's 12-byte retry prefix to the
 * output. Return one for a missing block or zero. */
s32 dme_read_queued_header(u8 *block, PacketAddress *header) {
    if (!block) {
        return 1;
    }
    __builtin_memcpy(header, dme_block_payload(block) + 12, sizeof(*header));
    return 0;
}
/* localdecomp:end dme_read_queued_header */

/* localdecomp:start dme_write_queued_header */
/* dme_write_queued_header: Store the revised packet header after the block's retry prefix.
 * Return one for a missing block or zero. */
s32 dme_write_queued_header(u8 *block, const PacketAddress *header) {
    if (!block) {
        return 1;
    }
    __builtin_memcpy(dme_block_payload(block) + 12, header, sizeof(*header));
    return 0;
}
/* localdecomp:end dme_write_queued_header */

extern u8 *dme_block_payload(u8 *record);

/* localdecomp:start dme_read_packet_trailer */
/* dme_read_packet_trailer: Read the last four bytes of a send block into the trailer word, or
 * write zero for a missing or header-only packet. Return zero. */
s32 dme_read_packet_trailer(DmeBlock *block, u32 *trailer) {
    u8 *data;
    if (block && block->size >= 25) {
        data = dme_block_payload((u8 *)block);
        __builtin_memcpy((u8 *)trailer, data + block->size - 4, 4);
    } else {
        *trailer = 0;
    }
    return 0;
}
/* localdecomp:end dme_read_packet_trailer */

typedef struct {
    u32 size;
    u32 next;
} PacketBuffer;
extern u8 *dme_block_payload(u8 *record);

/* localdecomp:start dme_write_packet_trailer */
/* dme_write_packet_trailer: Replace the trailing word in a queued packet that has a payload.
 * Return zero. */
s32 dme_write_packet_trailer(PacketBuffer *packet, u32 trailer) {
    if (packet && packet->size > 24) {
        u8 *data = dme_block_payload((u8 *)packet);
        __builtin_memcpy(data + packet->size - 4, &trailer, sizeof(trailer));
    }
    return 0;
}
/* localdecomp:end dme_write_packet_trailer */

extern u8 *dme_block_payload(u8 *record);

/* localdecomp:start dme_queued_payload */
/* dme_queued_payload: Write the queued packet's payload pointer and size excluding the retry
 * prefix, wire header and trailer. Return zero or one for missing outputs. */
s32 dme_queued_payload(DmeBlock *packet, u8 **data, u32 *size) {
    if (data == 0) {
        return 1;
    }
    *data = 0;
    if (size == 0) {
        return 1;
    }
    *size = 0;
    if (packet != 0 && packet->size > 0x18) {
        *data = dme_block_payload((u8 *)packet) + 0x18;
        *size = packet->size - 0x1C;
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
/* localdecomp:end dme_queued_payload */

/* localdecomp:start dme_flush_remote */
/* The first 12 bytes of a queued record: how many times it was sent and when last. */
typedef struct {
    u8 count;
    u8 pad01[3];
    DmeTime timer;
} PacketRetry;

/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} OutgoingHeader;

/* The key entries of the client API, 0x2C to 0x3C (the cipher at 0x3C as in 0016E618). */
typedef struct {
    u8 pad00[0x2C];
    void (*restoreKey)(s32 handle, s32 client, u8 *key);
    void (*saveKey)(s32 handle, s32 client, u8 *key);
    u8 pad34[4];
    void (*resetKey)(s32 handle, s32 client);
    u32 (*encrypt)(s32 handle, s32 client, u8 *data, u32 length);
} SendClientApi;

/* SocketApi (structs/mp_socket.h) as far as sendTo (as in 00166FD8). */
typedef struct {
    u8 pad00[0x20];
    s32 (*sendTo)(DmeItem *socket, u32 address, s32 port, const void *data, u32 length, u32 *sent);
} SendSocketApi;

extern SendClientApi *dme_client_api;
extern SendSocketApi *dme_socket_api;
extern s32 dme_timer_elapsed(DmeTime *timer, u32 *elapsed);
extern s32 dme_timer_reset(DmeTime *timer);
extern s32 dme_timer_start(DmeTime *timer);
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);
extern s32 dme_block_remove(DmeWriteCursor *, DmeBlock *);
extern s32 dme_peer_key_mode(void);
extern s32 dme_read_retry_state();
extern s32 dme_write_retry_state(u8 *record, const PacketAddress *address);
extern s32 dme_read_queued_header(u8 *, PacketAddress *);
extern s32 dme_write_queued_header(u8 *, const PacketAddress *);
extern s32 dme_read_packet_trailer(DmeBlock *buf, u32 *out);
extern s32 dme_write_packet_trailer();
extern s32 dme_queued_payload(DmeBlock *, u8 **, u32 *);

/* dme_flush_remote: Send records for remote when the endpoint interval expires or a send is
 * pending. Keep records with flag 4 for acknowledgement and release other completed sends. Stop
 * on a zero-byte send. Return 16 on a short nonzero send or socket error, otherwise zero. */
s32 dme_flush_remote(DmeEndpointState *endpoint, DmeRemote *remote) {
    PacketRetry retry;
    OutgoingHeader entry;
    u8 savedKey[64];
    u32 elapsed;
    u32 retryElapsed;
    u8 *data = 0;
    u32 size = 0;
    u32 trailer = 0;
    u32 sent;
    DmeBlock *node;
    DmeBlock *completed = 0;
    s32 resend;
    u32 length;
    s32 result;

    if (remote->state == 0) {
        return 0;
    }
    dme_timer_elapsed(&remote->timer, &elapsed);
    if (elapsed <= endpoint->interval && remote->pending == 0) {
        return 0;
    }
    node = dme_block_head(&remote->first);
    while (node != 0) {
        if (dme_read_retry_state(node, &retry) != 0) {
            goto next;
        }
        resend = 0;
        /* Wait one remote interval for each count on the retry timer. */
        if (retry.count != 0) {
            dme_timer_elapsed(&retry.timer, &retryElapsed);
            if (remote->interval * retry.count >= retryElapsed) {
                node = node ? node->next : 0;
                continue;
            }
            resend = 1;
        }
        dme_read_queued_header((u8 *)node, &entry.address);
        dme_queued_payload(node, &data, &size);
        if (entry.header.length != size) {
            goto next;
        }
        sent = 0;
        dme_read_packet_trailer(node, &trailer);
        /* A saved trailer lets retries reuse the packet. Handshakes use a temporary key. */
        if (trailer == 0 && dme_peer_key_mode() == 1) {
            if ((entry.word & 0xFFFF8000) == 0x408000) {
                dme_client_api->saveKey(-1, remote->handle, savedKey);
                dme_client_api->resetKey(-1, remote->handle);
                trailer = dme_client_api->encrypt(-1, remote->handle, data, size);
                dme_client_api->restoreKey(-1, remote->handle, savedKey);
            } else if (entry.header.length != 0) {
                trailer = dme_client_api->encrypt(-1, remote->handle, data, size);
            }
            if (trailer != 0) {
                dme_write_packet_trailer(node, trailer);
                entry.header.flags |= 0x80;
                dme_write_queued_header((u8 *)node, &entry.address);
            }
        }
        length = size + 12;
        if (trailer != 0) {
            length = size + 16;
        }
        result = dme_socket_api->sendTo(endpoint->handle, remote->destination, remote->channel,
                                    dme_block_payload((u8 *)node) + 12, length, &sent);
        if (sent == 0) {
            break;
        }
        if (result != 0 || length != sent) {
            return 16;
        }
        /* Only the first transmission provides an unambiguous round-trip sample. */
        if (entry.header.sequence == remote->ackSequence) {
            if (resend) {
                remote->ackSequence = 0;
            } else {
                dme_timer_start(&remote->ackTimer);
            }
        }
        if (entry.header.flags & 4) {
            if (retry.count == 0) {
                retry.count = 2;
            } else {
                retry.count++;
            }
            dme_timer_start(&retry.timer);
            dme_write_retry_state((u8 *)node, (PacketAddress *)&retry);
        } else {
            completed = node;
        }
        if (!resend && (entry.header.flags & 1)) {
            remote->pending--;
        }
        dme_timer_reset(&remote->timer);
    next:
        node = node ? node->next : 0;
        if (completed != 0) {
            dme_block_remove(&remote->first, completed);
            completed = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_flush_remote */

extern SocketApi *dme_socket_api_00167FF8;
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern s32 dme_block_remove(DmeWriteCursor *, DmeBlock *);
extern u8 *dme_block_payload(u8 *);

extern SocketApi *dme_socket_api_00167FF8;
extern s32 dme_dispatch_datagram(DmeEndpointState *, u32, s32, u32);

/* localdecomp:start dme_flush_broadcasts */
/* dme_flush_broadcasts: Send shared packets queued on the endpoint. Stop on a partial write or
 * error and retain the remaining packets. Return zero. */
s32 dme_flush_broadcasts(DmeEndpointState *endpoint) {
    DmeBlock *node;
    DmeBlock *sentBlock;
    u32 written = 0;

    node = dme_block_head(&endpoint->queue);
    while (node != 0) {
        if (node->size >= 13U) {
            if (dme_socket_api_00167FF8->sendTo(endpoint->handle, endpoint->address, endpoint->port, dme_block_payload((u8 *)node), node->size, &written) != 0)
                break;
            if (node->size != written)
                break;
        }
        sentBlock = node;
        node = node->next;
        dme_block_remove(&endpoint->queue, sentBlock);
    }
    return 0;
}
/* localdecomp:end dme_flush_broadcasts */

/* localdecomp:start dme_receive_datagrams */
/* dme_receive_datagrams: Drain the endpoint socket and dispatch datagrams with at least a
 * 12-byte header. Return zero. */
s32 dme_receive_datagrams(DmeEndpointState *endpoint) {
    u32 address;
    s32 port;
    u32 received = 0;
    u32 capacity;

    do {
        received = 0;
        /* Shared channels use a 1450-byte datagram buffer. */
        capacity = 0x5AA;
        if (endpoint->slot.index >= 8U)
            capacity = endpoint->capacity + 12U;
        if (dme_socket_api_00167FF8->receiveFrom(endpoint->handle, &address, &port, endpoint->receiveBuffer, capacity, &received) == 0) {
            if (received == 0)
                break;
            if (received >= 12U) {
                dme_dispatch_datagram(endpoint, address, port, received);
            }
        }
    } while (received != 0);
    return 0;
}
/* localdecomp:end dme_receive_datagrams */

/* localdecomp:start dme_dispatch_datagram */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 222 diffs: mostly register allocation (address, port and keyed in $s7/$fp/$s6
 * for retail's $s6/$s7/$fp, flags and target swapped), and the 'target == 0' return 5 jumps
 * straight to the return where retail keeps 'b return; li 5' inline (one word, shifting the
 * rest); a few beql/bnel where retail has plain branches. The file's flags row is @ee296 @newas
 * -O2 -G0 (ee-gcc 2.96 code, as its neighbours). Retail's instructions, with symbol names. */
#if 0 /* C version (222 diffs) */
/* The 4 bytes an encrypted packet carries after its payload. */
typedef struct {
    u8 bytes[4];
} PacketTrailer;

/* The decrypt entry of the client API at 0x40 (the encrypt one at 0x3C, as in 00167C58). */
typedef struct {
    u8 pad00[0x40];
    s32 (*decrypt)(s32 handle, s32 client, u32 key, u8 *data, u32 length);
} ReceiveClientApi;

extern ReceiveClientApi *dme_client_api_00168158;
extern DmeEndpointState *dme_shared_endpoints[8];
extern s32 dme_peer_key_mode(void);
extern DmeRemote *dme_match_remote(DmeEndpointState *table, DmePeerInfo *owner, u32 keyA, u32 keyB);
extern s32 dme_open_incoming_remote(DmeEndpointState *session, DmePeerInfo *peer, u32 destination, u32 channel);
extern s32 dme_send_address_reset(DmeEndpointState *connection, s32 destination, s32 channel, u32 value);
extern s32 dme_handle_key_handshake(DmeEndpointState *session, DmeRemote *conn, DmePeerInfo *peer, const DmeHandshake *data, s32 size);
extern s32 dme_handle_connect(DmeEndpointState *session, DmePeerInfo *peer, DmeRemote *conn);
extern s32 dme_handle_disconnect(DmeEndpointState *context, DmePeerInfo *data, DmeRemote *obj);
extern s32 dme_handle_remote_reset();
extern s32 dme_handle_keep_alive();
extern s32 dme_handle_ack();
extern s32 dme_queue_received_packet(DmeEndpointState *ctx, DmePacketHeader *header, DmeRemote *remote);
extern s32 dme_queue_unassociated(DmeEndpointState *ctx, const void *header, u32 first, u32 second, const void *payload, u32 size);

/* dme_dispatch_datagram: Validate a datagram of the received size from the address and port.
 * Select its endpoint channel and remote, then dispatch control or payload data. Return a
 * packet status. */
s32 dme_dispatch_datagram(DmeEndpointState *endpoint, u32 address, s32 port, u32 received) {
    DmePacketHeader *header;
    u8 *payload;
    u8 flags;
    s32 keyed;
    PacketTrailer trailer;
    DmeEndpointState *target;
    DmeRemote *remote;
    s32 channelIndex;
    s32 result;

    if (address == 0) {
        return 1;
    }
    if (port == 0) {
        return 1;
    }
    received -= 12;
    payload = endpoint->receiveBuffer;
    header = (DmePacketHeader *)payload;
    payload += 12;
    flags = header->flags;
    /* Flag 0x80 adds a four-byte trailer outside the payload length. */
    if (header->length != 0 && (flags & 0x80)) {
        trailer = *(PacketTrailer *)(payload + received - 4);
        received -= 4;
        keyed = 1;
    } else {
        keyed = 0;
    }
    if (keyed && dme_peer_key_mode() != 1) {
        return 0x13;
    }
    if (received != header->length) {
        return 5;
    }
    /* The high channel bit marks handshake data. The low seven bits select the receiver. */
    channelIndex = header->channel & 0x7F;
    target = endpoint;
    if (channelIndex < 8) {
        if (channelIndex >= 0) {
            target = dme_shared_endpoints[channelIndex];
            if (target == 0) {
                return 5;
            }
        }
    }
    remote = dme_match_remote(target, (DmePeerInfo *)header, address, port);
    if (remote != 0) {
        if (!keyed && header->length != 0 && dme_peer_key_mode() == 1) {
            return 0x14;
        }
    } else {
        /* A 64-byte handshake may create an incoming remote. */
        if (keyed) {
            if ((*(u32 *)header & 0xFFFF8000) == 0x408000) {
                result = dme_open_incoming_remote(target, (DmePeerInfo *)header, address, port);
                if (result != 0) {
                    return result;
                }
            }
            return 0;
        }
        if (received == 0) {
            if (flags & 0x40) {
                if (dme_peer_key_mode() != 1) {
                    result = dme_open_incoming_remote(target, (DmePeerInfo *)header, address, port);
                    if (result != 0) {
                        return result;
                    }
                }
            } else {
                if (!(flags & 0x10)) {
                    if (flags & 8) {
                        return 3;
                    }
                }
                result = dme_send_address_reset(target, address, port, header->id);
                if (result != 0) {
                    return result;
                }
            }
            goto out;
        }
        if (flags & 0x20) {
            return 3;
        }
        if (flags & 0x40) {
            return 0;
        }
        goto plain;
    }
    if (keyed && dme_client_api_00168158->decrypt(-1, remote->handle, *(u32 *)&trailer, payload, received) != 0) {
        return 0;
    }
    if ((*(u32 *)header & 0xFFFF8000) == 0x408000) {
        result = dme_handle_key_handshake(target, remote, (DmePeerInfo *)header, (DmeHandshake *)payload, received);
        if (result != 0) {
            return result;
        }
    /* Empty packets carry connect, disconnect, reset or keep-alive signals. */
    } else if (header->length == 0) {
        if (flags & 0x40) {
            if (dme_peer_key_mode() == 1) {
                remote->state = 6;
                return 0;
            }
            result = dme_handle_connect(target, (DmePeerInfo *)header, remote);
            if (result != 0) {
                return result;
            }
        } else if (flags & 0x10) {
            result = dme_handle_disconnect(target, (DmePeerInfo *)header, remote);
            if (result != 0) {
                return result;
            }
        } else if (flags & 8) {
            result = dme_handle_remote_reset(remote);
            if (result != 0) {
                return result;
            }
        } else {
            result = dme_handle_keep_alive(target, header, remote);
            if (result != 0) {
                return result;
            }
        }
    } else {
        if (flags & 0x20) {
            result = dme_handle_ack(remote, payload, received);
            if (result != 0) {
                return result;
            }
        }
        if (flags & 0x40) {
            result = dme_queue_received_packet(target, header, remote);
            if (result != 0) {
                return result;
            }
        }
    plain:
        if (flags != 0) {
            return 0;
        }
        result = dme_queue_unassociated(target, header, address, port, payload, received);
        if (result != 0) {
            return result;
        }
    }
out:
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_dispatch_datagram\n"
    ".ent dme_dispatch_datagram\n"
    "dme_dispatch_datagram:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	addiu $2, $0, 0x1\n"
    "	sd $22, 0x40($sp)\n"
    "	daddu $22, $5, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $20, 0x30($sp)\n"
    "	daddu $20, $7, $0\n"
    "	sd $23, 0x48($sp)\n"
    "	daddu $23, $6, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $18, 0x20($sp)\n"
    "	sd $19, 0x28($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $fp, 0x50($sp)\n"
    "	beqz $22, .L0016852C\n"
    "	sd $31, 0x58($sp)\n"
    "	beqz $23, .L0016852C\n"
    "	addiu $20, $20, -0xC\n"
    "	lw $21, 0x48($17)\n"
    "	daddu $16, $21, $0\n"
    "	addiu $21, $21, 0xC\n"
    "	lhu $2, 0x2($16)\n"
    "	beqz $2, .L001681E8\n"
    "	lbu $19, 0x0($16)\n"
    "	andi $2, $19, 0x80\n"
    "	beqz $2, .L001681E8\n"
    "	addu $2, $21, $20\n"
    "	addiu $20, $20, -0x4\n"
    "	lwl $3, -0x1($2)\n"
    "	lwr $3, -0x4($2)\n"
    "	swl $3, 0x3($sp)\n"
    "	swr $3, 0x0($sp)\n"
    "	b .L001681EC\n"
    "	addiu $fp, $0, 0x1\n"
    "	nop\n"
    ".L001681E8:\n"
    "	daddu $fp, $0, $0\n"
    ".L001681EC:\n"
    "	beql $fp, $0, .L0016820C\n"
    "	lhu $3, 0x2($16)\n"
    "	jal dme_peer_key_mode\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $2, $3, .L0016852C\n"
    "	addiu $2, $0, 0x13\n"
    "	lhu $3, 0x2($16)\n"
    ".L0016820C:\n"
    "	bne $20, $3, .L0016852C\n"
    "	addiu $2, $0, 0x5\n"
    "	lbu $2, 0x1($16)\n"
    "	andi $2, $2, 0x7F\n"
    "	slti $3, $2, 0x8\n"
    "	beqz $3, .L00168250\n"
    "	daddu $18, $17, $0\n"
    "	bltz $2, .L00168250\n"
    "	sll $2, $2, 2\n"
    "	lui $18, %hi(dme_shared_endpoints_short)\n"
    "	addu $18, $18, $2\n"
    "	lw $18, %lo(dme_shared_endpoints_short)($18)\n"
    "	bnez $18, .L00168254\n"
    "	daddu $4, $18, $0\n"
    "	b .L0016852C\n"
    "	addiu $2, $0, 0x5\n"
    "	nop\n"
    ".L00168250:\n"
    "	daddu $4, $18, $0\n"
    ".L00168254:\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	jal dme_match_remote\n"
    "	daddu $7, $23, $0\n"
    "	daddu $17, $2, $0\n"
    "	beqz $17, .L001682A0\n"
    "	nop\n"
    "	bnez $fp, .L00168388\n"
    "	lui $2, %hi(dme_client_api_short)\n"
    "	lhu $2, 0x2($16)\n"
    "	beqz $2, .L00168380\n"
    "	nop\n"
    "	jal dme_peer_key_mode\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $2, $3, .L00168380\n"
    "	addiu $2, $0, 0x14\n"
    "	b .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L001682A0:\n"
    "	beqz $fp, .L001682E0\n"
    "	addiu $4, $0, -0x8000\n"
    "	lw $2, 0x0($16)\n"
    "	lui $3, (0x408000 >> 16)\n"
    "	and $2, $2, $4\n"
    "	ori $3, $3, (0x408000 & 0xFFFF)\n"
    "	bnel $2, $3, .L0016852C\n"
    "	daddu $2, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	jal dme_open_incoming_remote\n"
    "	daddu $7, $23, $0\n"
    "	b .L00168520\n"
    "	nop\n"
    "	nop\n"
    ".L001682E0:\n"
    "	bnez $20, .L00168360\n"
    "	andi $3, $19, 0x20\n"
    "	andi $2, $19, 0x40\n"
    "	beqz $2, .L00168328\n"
    "	andi $2, $19, 0x10\n"
    "	jal dme_peer_key_mode\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	beq $2, $3, .L00168528\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	jal dme_open_incoming_remote\n"
    "	daddu $7, $23, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    ".L00168328:\n"
    "	bnel $2, $0, .L00168340\n"
    "	lw $7, 0x4($16)\n"
    "	andi $3, $19, 0x8\n"
    "	bnez $3, .L0016852C\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $7, 0x4($16)\n"
    ".L00168340:\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $22, $0\n"
    "	jal dme_send_address_reset\n"
    "	daddu $6, $23, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    ".L00168360:\n"
    "	beqz $3, .L00168370\n"
    "	andi $3, $19, 0x40\n"
    "	b .L0016852C\n"
    "	addiu $2, $0, 0x3\n"
    ".L00168370:\n"
    "	bnel $3, $0, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L001684FC\n"
    "	nop\n"
    ".L00168380:\n"
    "	beqz $fp, .L001683B0\n"
    "	lui $2, %hi(dme_client_api_short)\n"
    ".L00168388:\n"
    "	lw $5, 0x80($17)\n"
    "	lw $3, %lo(dme_client_api_short)($2)\n"
    "	addiu $4, $0, -0x1\n"
    "	lw $6, 0x0($sp)\n"
    "	daddu $7, $21, $0\n"
    "	lw $2, 0x40($3)\n"
    "	jalr $2\n"
    "	daddu $8, $20, $0\n"
    "	bnez $2, .L0016852C\n"
    "	daddu $2, $0, $0\n"
    ".L001683B0:\n"
    "	lw $2, 0x0($16)\n"
    "	addiu $4, $0, -0x8000\n"
    "	lui $3, (0x408000 >> 16)\n"
    "	and $2, $2, $4\n"
    "	ori $3, $3, (0x408000 & 0xFFFF)\n"
    "	bnel $2, $3, .L001683F8\n"
    "	lhu $2, 0x2($16)\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $17, $0\n"
    "	daddu $6, $16, $0\n"
    "	daddu $7, $21, $0\n"
    "	jal dme_handle_key_handshake\n"
    "	daddu $8, $20, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L001683F8:\n"
    "	bnez $2, .L001684C0\n"
    "	andi $2, $19, 0x20\n"
    "	andi $2, $19, 0x40\n"
    "	beqz $2, .L00168450\n"
    "	andi $2, $19, 0x10\n"
    "	jal dme_peer_key_mode\n"
    "	nop\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $2, $3, .L00168430\n"
    "	daddu $4, $18, $0\n"
    "	addiu $3, $0, 0x6\n"
    "	daddu $2, $0, $0\n"
    "	b .L0016852C\n"
    "	sw $3, 0x0($17)\n"
    ".L00168430:\n"
    "	daddu $5, $16, $0\n"
    "	jal dme_handle_connect\n"
    "	daddu $6, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L00168450:\n"
    "	beqz $2, .L00168478\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	jal dme_handle_disconnect\n"
    "	daddu $6, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L00168478:\n"
    "	andi $2, $19, 0x8\n"
    "	beql $2, $0, .L001684A0\n"
    "	daddu $4, $18, $0\n"
    "	jal dme_handle_remote_reset\n"
    "	daddu $4, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L001684A0:\n"
    "	daddu $5, $16, $0\n"
    "	jal dme_handle_keep_alive\n"
    "	daddu $6, $17, $0\n"
    "	beqz $2, .L00168528\n"
    "	ld $16, 0x10($sp)\n"
    "	b .L00168534\n"
    "	ld $17, 0x18($sp)\n"
    "	nop\n"
    ".L001684C0:\n"
    "	beqz $2, .L001684DC\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $21, $0\n"
    "	jal dme_handle_ack\n"
    "	daddu $6, $20, $0\n"
    "	bnel $2, $0, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L001684DC:\n"
    "	andi $2, $19, 0x40\n"
    "	beqz $2, .L001684FC\n"
    "	daddu $6, $17, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal dme_queue_received_packet\n"
    "	daddu $5, $16, $0\n"
    "	bnel $2, $0, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L001684FC:\n"
    "	bnel $19, $0, .L0016852C\n"
    "	daddu $2, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $6, $22, $0\n"
    "	daddu $7, $23, $0\n"
    "	daddu $8, $21, $0\n"
    "	jal dme_queue_unassociated\n"
    "	daddu $9, $20, $0\n"
    ".L00168520:\n"
    "	bnez $2, .L00168530\n"
    "	ld $16, 0x10($sp)\n"
    ".L00168528:\n"
    "	daddu $2, $0, $0\n"
    ".L0016852C:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00168530:\n"
    "	ld $17, 0x18($sp)\n"
    ".L00168534:\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $fp, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_dispatch_datagram\n"
);
#endif
/* localdecomp:end dme_dispatch_datagram */

extern DmeHandshakeApi *dme_client_api_00168560;
extern void *func_0011D380(void *, const void *, u32);
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern s32 dme_read_queued_header(u8 *, PacketAddress *);
extern s32 dme_write_queued_header(u8 *, const PacketAddress *);
extern s32 dme_send_remote_reset(DmeEndpointState *, DmeRemote *);
extern s32 dme_send_ack(DmeEndpointState *, DmeRemote *, DmePeerInfo *);
extern s32 dme_queue_handshake(DmeEndpointState *, DmeRemote *, DmeHandshake *);

/* localdecomp:start dme_handle_key_handshake */
/* dme_handle_key_handshake: Process a handshake message and its length for the endpoint and
 * remote. Adopt the header ID if pending and acknowledge the exchange. Return zero or a
 * handshake error. */
s32 dme_handle_key_handshake(DmeEndpointState *endpoint, DmeRemote *remote, DmePeerInfo *header, const DmeHandshake *message, s32 length) {
    DmeHandshake packet;
    PacketAddress queuedHeader;
    DmeBlock *firstBlock;
    s32 peerIndex;
    s32 status;
    s32 result = 0;

    if (length != sizeof(DmeHandshake)) {
        return 7;
    }

    if (remote->value == 0 && header->id != 0) {
        if (remote->state == 8 || remote->state == 9) {
            remote->value = header->id;
            remote->detail = header->value;
            firstBlock = dme_block_head(&remote->first);
            if (firstBlock == 0) {
                remote->state = 6;
                dme_send_remote_reset(endpoint, remote);
                return 7;
            }
            dme_read_queued_header((u8 *)firstBlock, &queuedHeader);
            queuedHeader.id = remote->value;
            dme_write_queued_header((u8 *)firstBlock, &queuedHeader);
        }
    }

    if (remote->state == 7) {
        return 0;
    }

    func_0011D380(&packet, message, sizeof(packet));
    peerIndex = remote->handle;
    status = dme_client_api_00168560->check(-1, peerIndex, &packet);
    if (status == 0) {
        status = dme_send_ack(endpoint, remote, header);
        if (status != 0) {
            return status;
        }
    } else {
        if (status > 0) {
            dme_client_api_00168560->positive(-1, peerIndex, &packet);
            status = dme_send_ack(endpoint, remote, header);
            if (status != 0) {
                return status;
            }
        } else {
            dme_client_api_00168560->negative(-1, peerIndex, &packet);
            status = dme_send_ack(endpoint, remote, header);
            if (status != 0) {
                return status;
            }
        }
        if (remote->state != 11 && remote->state != 12) {
            result = dme_queue_handshake(endpoint, remote, &packet);
            if (result != 0) {
                remote->state = 6;
                return 7;
            }
        }
    }
    return result;
}
/* localdecomp:end dme_handle_key_handshake */
