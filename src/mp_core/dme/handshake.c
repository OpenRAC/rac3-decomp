#include "structs/mp_dme_item.h"
#include "common.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_endpoint_open_socket();
extern s32 dme_endpoint_close_socket(DmeEndpointState *);
extern void dme_endpoint_discovery_complete(DmeRequest *, s32, s32, s32, s32, void *);
extern s32 dme_queue_handshake(DmeEndpointState *, DmeRemote *, DmeHandshake *);
extern DmeRemote *dme_match_remote(DmeEndpointState *table, DmePeerInfo *owner, u32 keyA, u32 keyB);
extern s32 dme_open_incoming_remote(DmeEndpointState *session, DmePeerInfo *peer, u32 destination, u32 channel);
extern s32 dme_send_address_reset(DmeEndpointState *connection, s32 destination, s32 channel, u32 value);
extern s32 dme_handle_connect(DmeEndpointState *session, DmePeerInfo *peer, DmeRemote *conn);
extern s32 dme_handle_disconnect(DmeEndpointState *context, DmePeerInfo *data, DmeRemote *obj);
extern s32 dme_handle_remote_reset();
extern s32 dme_handle_keep_alive();
extern s32 dme_handle_ack();
extern s32 dme_queue_received_packet(DmeEndpointState *ctx, DmePacketHeader *header, DmeRemote *remote);
extern s32 dme_queue_unassociated(DmeEndpointState *ctx, const void *header, u32 first, u32 second, const void *payload, u32 size);
/* --- end of declarations from other files --- */

/* A queued record's address, also read as a packet header (as in 00168DE8). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} HandshakeHeader;

/* The remote as 00168A10 fills it: the timer at 0x40 and the fields after it. */
typedef struct {
    s32 state;
    u8 pad04[4];
    u32 destination;
    u32 channel;
    DmeWriteCursor first;
    DmeWriteCursor second;
    DmeTime timer;
    u8 pad48[0x18];
    u32 elapsed;
    u32 interval;
    u32 value;
    u32 alternate;
    u32 sequence;
    u32 lastOrderedSequence;
    u32 detail;
} IncomingRemote;

/* The two buffer sizes at 0x50 and the connect flag at 0x6C of the session. */
typedef struct {
    u8 pad00[0x50];
    u32 sendSize;
    u32 receiveSize;
    u8 pad58[0x14];
    s32 autoAccept;
} IncomingSession;

extern void *func_0011D380(void *, const void *, u32);
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);
extern void dme_make_packet_header(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 dme_queue_packet(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
extern s32 dme_read_retry_state();
extern s32 dme_read_queued_header(u8 *, PacketAddress *);
extern s32 dme_write_packet_trailer();
extern s32 dme_queued_payload(DmeBlock *, u8 **, u32 *);
extern s32 dme_block_pool_create(DmeWriteCursor *, u32);
extern s32 dme_timer_start(DmeTime *);
extern s32 dme_peer_random_id(void);
extern DmeRemote *dme_find_free_remote(void);
extern s32 dme_write_queued_header(u8 *, const PacketAddress *);
extern s32 dme_send_remote_reset(DmeEndpointState *, DmeRemote *);
extern s32 dme_send_ack(DmeEndpointState *, DmeRemote *, DmePeerInfo *);

/* localdecomp:start dme_queue_handshake */
/* dme_queue_handshake: Replace the first queued record if it is a handshake. Otherwise queue
 * message as a reliable 64-byte reply on endpoint for remote with flag 0x40 and channel bit
 * 0x80. Return zero or the enqueue status. */
s32 dme_queue_handshake(DmeEndpointState *endpoint, DmeRemote *remote, DmeHandshake *message) {
    HandshakeHeader entry;
    u8 retryBytes[12];
    u8 *data;
    u32 size;
    DmeBlock *node;

    for (;;) {
        size = 0;
        node = dme_block_head(&remote->first);
        if (node == 0 || node->size == 0) {
            break;
        }
        data = dme_block_payload((u8 *)node);
        dme_read_retry_state(node, retryBytes);
        dme_read_queued_header((u8 *)node, &entry.address);
        dme_queued_payload(node, &data, &size);
        if ((entry.word & 0xFFFF8000) != 0x408000) {
            break;
        }
        dme_write_packet_trailer(node, 0);
        size = 0x40;
        func_0011D380(data, message, size);
        return 0;
    }
    dme_make_packet_header(endpoint, remote, 4, &entry.header);
    entry.header.flags |= 0x40;
    entry.header.channel |= 0x80;
    entry.header.length = 0x40;
    return dme_queue_packet(endpoint, remote, &entry.header, (s32)message, 0x40);
}
/* localdecomp:end dme_queue_handshake */
/* localdecomp:start dme_handle_connect */
/* dme_handle_connect: Take the peer ID from header for a remote without one in states 8 and 9.
 * Advance states 8, 9, 11 and 12 on the endpoint, leave 7 pending and reset other states to 1.
 * Return the handling status or 7 for a missing remote or queue entry. */
s32 dme_handle_connect(DmeEndpointState *endpoint, DmePeerInfo *header, DmeRemote *remote) {
    PacketAddress queuedHeader;
    DmeBlock *firstBlock;
    s32 result = 0;

    if (remote == 0) {
        return 7;
    }
    if (header->id == 0) {
        return 0;
    }
    if (remote->value == 0) {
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
    switch ((u32)remote->state) {
    case 8:
    case 9:
    case 11:
    case 12:
        if (remote->detail == 0) {
            remote->detail = header->value;
        }
        result = dme_send_ack(endpoint, remote, header);
        break;
    default:
        remote->state = 1;
        dme_send_remote_reset(endpoint, remote);
        break;
    }
    return result;
}
/* localdecomp:end dme_handle_connect */
/* localdecomp:start dme_open_incoming_remote */
/* dme_open_incoming_remote: Allocate a remote and queues for the request from address and port.
 * Run the first state step to await service approval or send a connect packet automatically on
 * this endpoint. Return zero or a setup error. */
s32 dme_open_incoming_remote(DmeEndpointState *endpoint, DmePeerInfo *request, u32 address, u32 port) {
    DmePacketHeader header;
    IncomingRemote *remote;
    s32 result = 0;

    if (request->id == 0) {
        return 0;
    }
    for (;;) {
        remote = (IncomingRemote *)dme_find_free_remote();
        if (remote == 0) {
            result = 7;
            break;
        }
        remote->value = request->id;
        remote->sequence = dme_peer_random_id();
        remote->lastOrderedSequence = 0;
        remote->detail = request->value;
        remote->channel = port;
        remote->destination = address;
        dme_timer_start(&remote->timer);
        remote->interval = 1000;
        remote->elapsed = 0;
        if (dme_block_pool_create(&remote->first, ((IncomingSession *)endpoint)->sendSize) != 0
            || dme_block_pool_create(&remote->second, ((IncomingSession *)endpoint)->receiveSize) != 0) {
            remote->state = 6;
            dme_send_remote_reset(endpoint, (DmeRemote *)remote);
            result = 7;
        }
        break;
    }
    if (result != 0) {
        return result;
    }
    switch ((u32)remote->state) {
    case 0:
        if (((IncomingSession *)endpoint)->autoAccept == 0) {
            /* The service receives event 2 until it accepts or rejects the request. */
            remote->state = 7;
            break;
        }
        remote->state = 9;
        dme_make_packet_header(endpoint, (DmeRemote *)remote, 4, &header);
        header.flags |= 0x40;
        result = dme_queue_packet(endpoint, (DmeRemote *)remote, &header, 0, 0);
        if (result != 0) {
            remote->state = 1;
            dme_send_remote_reset(endpoint, (DmeRemote *)remote);
            return result;
        }
        result = dme_send_ack(endpoint, (DmeRemote *)remote, request);
        break;
    case 8:
    case 9:
    case 11:
    case 12:
        result = dme_send_ack(endpoint, (DmeRemote *)remote, request);
        break;
    default:
        remote->state = 1;
        result = dme_send_remote_reset(endpoint, (DmeRemote *)remote);
        break;
    }
    return result;
}
/* localdecomp:end dme_open_incoming_remote */

extern s32 dme_check_duplicate(DmeRemote *, DmePeerInfo *, s32 *);
extern s32 dme_send_ack(DmeEndpointState *, DmeRemote *, DmePeerInfo *);
extern s32 dme_send_remote_reset(DmeEndpointState *, DmeRemote *);

/* localdecomp:start dme_handle_disconnect */
/* dme_handle_disconnect: Process a remote disconnect header on the endpoint. Acknowledge
 * duplicates and connected routes, and reset unexpected states. Return the response status. */
s32 dme_handle_disconnect(DmeEndpointState *endpoint, DmePeerInfo *header, DmeRemote *remote) {
    s32 duplicate = 0;

    if (remote == 0) {
        return 3;
    }

    dme_check_duplicate(remote, header, &duplicate);
    if (duplicate == 0) {
        if (remote->state == 12) {
            remote->state = 3;
            return dme_send_ack(endpoint, remote, header);
        }
        if (remote->state == 4 || remote->state == 5) {
            return dme_send_ack(endpoint, remote, header);
        }

        remote->state = 1;
        return dme_send_remote_reset(endpoint, remote);
    }
    return dme_send_ack(endpoint, remote, header);
}
/* localdecomp:end dme_handle_disconnect */

typedef struct {
    s32 state;
    u8 pad04[12];
    DmeWriteCursor sendQueue;
    DmeWriteCursor receiveQueue;
} RemoteQueues;

extern void dme_block_pool_reset(DmeWriteCursor *);

/* localdecomp:start dme_handle_remote_reset */
/* dme_handle_remote_reset: On a reset, discard both queues and mark the remote for a loss
 * notification unless already closing. Return zero or 3 for a missing remote. */
s32 dme_handle_remote_reset(RemoteQueues *remote) {
    if (!remote) {
        return 3;
    }
    if (remote->state != 4) {
        remote->state = 1;
        dme_block_pool_reset(&remote->sendQueue);
        dme_block_pool_reset(&remote->receiveQueue);
    }
    return 0;
}
/* localdecomp:end dme_handle_remote_reset */

/* A reliable-channel request as 00168DE8 sees it: the state word, the pool of
 * records still waiting for an acknowledgement at 0x10 and the timer at 0x40. */
typedef struct {
    s32 state;
    u8 pad04[0xC];
    DmeWriteCursor pending;
    u8 pad28[0x18];
    DmeTime timer;
} ReliableRequest;

/* A waiting record's address, also read as a packet header. */
typedef union {
    PacketAddress address;
    struct {
        u8 flags;
        u8 channel;
        u16 length;
    } header;
    u32 word;
} PendingAddress;

extern s32 dme_block_remove(DmeWriteCursor *, DmeBlock *);
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern s32 dme_read_queued_header(u8 *, PacketAddress *);
extern s32 dme_update_retry_timeout(ReliableRequest *, u8, u32);
extern s32 dme_timer_reset(DmeTime *);

/* localdecomp:start dme_handle_keep_alive */
typedef struct {
    ReliableRequest base;
    u8 pad[0x68 - sizeof(ReliableRequest)];
    u32 id;
} KeepAliveRemote;

typedef struct {
    u8 pad00[0x7C];
    u8 channel;
} KeepAliveEndpoint;

extern void *func_0011D534(void *, s32, u32);
extern s32 func_0011D2EC(const void *, const void *, u32);
extern s32 dme_timer_reset(DmeTime *);

/* dme_handle_keep_alive: Check an empty packet header against the endpoint channel and remote
 * ID. Restart the timer for a connected match. Return zero or a state or header error. */
s32 dme_handle_keep_alive(KeepAliveEndpoint *endpoint, DmePacketHeader *header, KeepAliveRemote *remote) {
    DmePacketHeader expected;
    s32 result = 0;
    s32 different;
    s32 state;
    s32 connected; /* the state of an acknowledged request */

    if (remote == 0) {
        return 3;
    }
    func_0011D534(&expected, 0, sizeof(expected));
    expected.channel = endpoint->channel;
    expected.id = remote->id;
    connected = 12;
    different = func_0011D2EC(&expected, header, sizeof(expected));
    state = remote->base.state;
    if (different == 0 && state == connected) {
        dme_timer_reset(&remote->base.timer);
    } else if (state == connected) {
        result = 4;
    } else {
        result = 5;
    }
    return result;
}
/* localdecomp:end dme_handle_keep_alive */
/* localdecomp:start dme_handle_ack */
/* dme_handle_ack: Match the reply flags and sequence to the remote's pending send. Update
 * timing, remove the record and complete any open or close. Return a queue or timing status. */
s32 dme_handle_ack(ReliableRequest *remote, u8 *reply)
{
    PendingAddress entry;
    u32 sequence = 0;
    u8 flags;
    s32 result;
    DmeBlock *block;

    if (remote == 0) {
        return 3;
    }
    /* The sequence starts one byte after the flags and need not be aligned. */
    __builtin_memcpy(&sequence, reply + 1, 4);
    flags = reply[0];
    result = dme_update_retry_timeout(remote, flags, sequence);
    block = dme_block_head(&remote->pending);
    while (block != 0) {
        if (block->size != 0) {
            result = dme_read_queued_header((u8 *)block, &entry.address);
            if (result == 0 && entry.header.flags == flags && entry.address.last == sequence) {
                if (dme_block_remove(&remote->pending, block) != 0) {
                    result = 10;
                }
                if (entry.header.length == 0) {
                    if (entry.header.flags & 0x40) {
                        remote->state = 11;
                    }
                    if (entry.header.flags & 0x10) {
                        remote->state = 4;
                    }
                } else if ((entry.word & 0xFFFF8000) == 0x408000) {
                    remote->state = 11;
                }
                dme_timer_reset(&remote->timer);
                return result;
            }
        }
        block = block->next;
    }
    return result;
}
/* localdecomp:end dme_handle_ack */
/* localdecomp:start dme_queue_received_packet */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 90 diffs: the endpoint, result and pool pointer get other saved registers
 * ($s5/$s4/$s3 for retail's $s3/$s5/$s4), and retail shares one 'error: return 10, else placed =
 * 1 and break' tail between the two insert arms and reloads the packet flags after a duplicate (a
 * shared tail gives 117). Retail's instructions, with symbol names. */
#if 0 /* C version (90 diffs) */
/* The remote as 00168F50 reads it: the receive pool at 0x28, a timer at 0x40,
 * the ordered sequence at 0x74 and the next expected sequence at 0x78. */
typedef struct {
    u8 pad00[0x28];
    DmeWriteCursor receiveQueue;
    DmeTime timer;
    u8 pad48[0x2C];
    u32 lastOrderedSequence;
    u32 lastDelivered;
} ReliableRemote;

extern s32 dme_check_duplicate();
extern s32 dme_send_ack();
extern s32 dme_block_insert(DmeWriteCursor *, DmeBlock *, const void *, u32);
extern s32 dme_block_prepend(DmeWriteCursor *, void *, u32);
extern DmeBlock *dme_block_tail(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);

/* dme_queue_received_packet: Queue the endpoint's incoming packet for the remote, keeping
 * reliable data in sequence and acknowledging duplicates. Return zero or a queue or reply
 * error. */
s32 dme_queue_received_packet(DmeEndpointState *endpoint, DmePacketHeader *packet, ReliableRemote *remote)
{
    DmePacketHeader header;
    DmeWriteCursor *receiveQueue;
    DmeBlock *block;
    DmeBlock *previous = 0;
    s32 placed = 0;
    s32 duplicate = 0;
    s32 result;
    u32 flags;

    dme_timer_reset(&remote->timer);
    result = dme_check_duplicate(remote, packet, &duplicate);
    if (duplicate == 0) {
    flags = packet->flags;
    if (flags & 4) {
        receiveQueue = &remote->receiveQueue;
        for (block = dme_block_head(receiveQueue); block != 0; block = block->next) {
            if (block->size == 0) {
                continue;
            }
            __builtin_memcpy(&header, dme_block_payload((u8 *)block), sizeof(header));
            if (!(header.flags & 4)) {
                continue;
            }
            if ((s32)(header.sequence - packet->sequence) > 0 &&
                ((header.sequence <= 0x7FFFFFFE && packet->sequence <= 0x7FFFFFFE) ||
                 (header.sequence > 0x7FFFFFFE && packet->sequence > 0x7FFFFFFE))) {
                if (previous != 0) {
                    /* Leave room for a full datagram when inserting out of order. */
                    if (remote->receiveQueue.size - remote->receiveQueue.used < 0x5AB) {
                        return result;
                    }
                    if (dme_block_insert(receiveQueue, previous, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                        return 10;
                    }
                    placed = 1;
                    break;
                } else {
                    if (packet->sequence != remote->lastDelivered + 1) {
                        if (remote->receiveQueue.size - remote->receiveQueue.used < 0x5AB) {
                            return result;
                        }
                    }
                    if (dme_block_prepend(receiveQueue, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                        return 10;
                    }
                    placed = 1;
                    break;
                }
            }
            previous = block;
        }
        if (!placed) {
            if (remote->receiveQueue.size - remote->receiveQueue.used < 0x5AB) {
                return result;
            }
            block = dme_block_tail(receiveQueue);
            if (block == 0) {
                return 10;
            }
            if (dme_block_insert(receiveQueue, block, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                return 10;
            }
        }
        result = dme_send_ack(endpoint, remote, packet);
        return result;
    }
    if (remote->receiveQueue.size - remote->receiveQueue.used < 0x5AB) {
        return result;
    }
    if (flags & 2) {
        remote->lastOrderedSequence = packet->sequence;
    }
    block = dme_block_tail(&remote->receiveQueue);
    if (block == 0) {
        return 10;
    }
    if (dme_block_insert(&remote->receiveQueue, block, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
        return 10;
    }
    return result;
    }
    if (packet->flags & 4) {
        result = dme_send_ack(endpoint, remote, packet);
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_queue_received_packet\n"
    ".ent dme_queue_received_packet\n"
    "dme_queue_received_packet:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $6, $0\n"
    "	sd $19, 0x38($sp)\n"
    "	daddu $19, $4, $0\n"
    "	addiu $4, $17, 0x40\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $21, 0x48($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $22, 0x50($sp)\n"
    "	daddu $22, $0, $0\n"
    "	sd $23, 0x58($sp)\n"
    "	daddu $23, $0, $0\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $31, 0x60($sp)\n"
    "	jal dme_timer_reset\n"
    "	sw $0, 0x10($sp)\n"
    "	addiu $6, $sp, 0x10\n"
    "	daddu $4, $17, $0\n"
    "	jal dme_check_duplicate\n"
    "	daddu $5, $18, $0\n"
    "	daddu $21, $2, $0\n"
    "	lw $2, 0x10($sp)\n"
    "	bnel $2, $0, .L001691D0\n"
    "	lbu $2, 0x0($18)\n"
    "	lbu $4, 0x0($18)\n"
    "	andi $2, $4, 0x4\n"
    "	beqz $2, .L00169160\n"
    "	addiu $20, $17, 0x28\n"
    "	jal dme_block_head\n"
    "	daddu $4, $20, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001690F4\n"
    "	nop\n"
    "	lw $2, 0x0($16)\n"
    ".L00168FE0:\n"
    "	beql $2, $0, .L001690EC\n"
    "	lw $16, 0x4($16)\n"
    "	jal dme_block_payload\n"
    "	daddu $4, $16, $0\n"
    "	ldl $3, 0x7($2)\n"
    "	ldr $3, 0x0($2)\n"
    "	lwl $4, 0xB($2)\n"
    "	lwr $4, 0x8($2)\n"
    "	sdl $3, 0x7($sp)\n"
    "	sdr $3, 0x0($sp)\n"
    "	swl $4, 0xB($sp)\n"
    "	swr $4, 0x8($sp)\n"
    "	lbu $2, 0x0($sp)\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L001690E8\n"
    "	lw $5, 0x8($sp)\n"
    "	lw $6, 0x8($18)\n"
    "	subu $2, $5, $6\n"
    "	blezl $2, .L001690E8\n"
    "	daddu $22, $16, $0\n"
    "	lui $4, (0x7FFFFFFE >> 16)\n"
    "	ori $4, $4, (0x7FFFFFFE & 0xFFFF)\n"
    "	sltu $2, $4, $5\n"
    "	bnez $2, .L00169058\n"
    "	sltu $3, $4, $6\n"
    "	beqz $3, .L00169060\n"
    "	nop\n"
    "	b .L001690E8\n"
    "	daddu $22, $16, $0\n"
    "	nop\n"
    ".L00169058:\n"
    "	beql $3, $0, .L001690E8\n"
    "	daddu $22, $16, $0\n"
    ".L00169060:\n"
    "	beql $22, $0, .L001690A0\n"
    "	lw $2, 0x78($17)\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnel $2, $0, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	lhu $7, 0x2($18)\n"
    "	daddu $5, $22, $0\n"
    "	lw $6, 0x48($19)\n"
    "	daddu $4, $20, $0\n"
    "	jal dme_block_insert\n"
    "	addiu $7, $7, 0xC\n"
    "	b .L001690D8\n"
    "	nop\n"
    ".L001690A0:\n"
    "	addiu $2, $2, 0x1\n"
    "	beql $6, $2, .L001690C8\n"
    "	lhu $6, 0x2($18)\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnez $2, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	lhu $6, 0x2($18)\n"
    ".L001690C8:\n"
    "	daddu $4, $20, $0\n"
    "	lw $5, 0x48($19)\n"
    "	jal dme_block_prepend\n"
    "	addiu $6, $6, 0xC\n"
    ".L001690D8:\n"
    "	bnez $2, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	b .L001690F4\n"
    "	addiu $23, $0, 0x1\n"
    ".L001690E8:\n"
    "	lw $16, 0x4($16)\n"
    ".L001690EC:\n"
    "	bnel $16, $0, .L00168FE0\n"
    "	lw $2, 0x0($16)\n"
    ".L001690F4:\n"
    "	bnez $23, .L0016914C\n"
    "	daddu $4, $19, $0\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnel $2, $0, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	jal dme_block_tail\n"
    "	daddu $4, $20, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	lhu $7, 0x2($18)\n"
    "	daddu $4, $20, $0\n"
    "	lw $6, 0x48($19)\n"
    "	daddu $5, $16, $0\n"
    "	jal dme_block_insert\n"
    "	addiu $7, $7, 0xC\n"
    "	bnez $2, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	daddu $4, $19, $0\n"
    ".L0016914C:\n"
    "	daddu $5, $17, $0\n"
    "	jal dme_send_ack\n"
    "	daddu $6, $18, $0\n"
    "	b .L001691EC\n"
    "	daddu $21, $2, $0\n"
    ".L00169160:\n"
    "	lw $2, 0x30($17)\n"
    "	lw $3, 0x34($17)\n"
    "	subu $2, $2, $3\n"
    "	sltiu $2, $2, 0x5AB\n"
    "	bnez $2, .L001691F0\n"
    "	daddu $2, $21, $0\n"
    "	andi $2, $4, 0x2\n"
    "	beql $2, $0, .L00169190\n"
    "	addiu $17, $17, 0x28\n"
    "	lw $2, 0x8($18)\n"
    "	sw $2, 0x74($17)\n"
    "	addiu $17, $17, 0x28\n"
    ".L00169190:\n"
    "	jal dme_block_tail\n"
    "	daddu $4, $17, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001691F0\n"
    "	addiu $2, $0, 0xA\n"
    "	lhu $7, 0x2($18)\n"
    "	daddu $4, $17, $0\n"
    "	lw $6, 0x48($19)\n"
    "	daddu $5, $16, $0\n"
    "	jal dme_block_insert\n"
    "	addiu $7, $7, 0xC\n"
    "	beqz $2, .L001691EC\n"
    "	addiu $2, $0, 0xA\n"
    "	b .L001691F4\n"
    "	ld $16, 0x20($sp)\n"
    "	nop\n"
    ".L001691D0:\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L001691EC\n"
    "	daddu $4, $19, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal dme_send_ack\n"
    "	daddu $6, $18, $0\n"
    "	daddu $21, $2, $0\n"
    ".L001691EC:\n"
    "	daddu $2, $21, $0\n"
    ".L001691F0:\n"
    "	ld $16, 0x20($sp)\n"
    ".L001691F4:\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $21, 0x48($sp)\n"
    "	ld $22, 0x50($sp)\n"
    "	ld $23, 0x58($sp)\n"
    "	ld $31, 0x60($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_queue_received_packet\n"
);
#endif
/* localdecomp:end dme_queue_received_packet */

extern void *func_0011D380(void *, const void *, u32);
extern DmeBlock *dme_block_tail(DmeWriteCursor *);
extern s32 dme_block_insert(DmeWriteCursor *, DmeBlock *, const void *, u32);

/* localdecomp:start dme_queue_unassociated */
/* dme_queue_unassociated: Queue an unassociated packet on the endpoint with its source address,
 * port, header and payload of the given size. Return zero or 10 for a queue error. */
s32 dme_queue_unassociated(DmeEndpointState *endpoint, const void *header, u32 address, u32 port, const void *payload, u32 size) {
    u32 prefix[2];
    u8 *packet;
    u32 length;
    DmeBlock *tail;

    prefix[0] = address;
    prefix[1] = port;
    packet = endpoint->buffer;
    __builtin_memcpy(packet, prefix, sizeof(prefix));
    __builtin_memcpy(packet + 8, header, 12);
    length = 20;
    func_0011D380(packet + length, payload, size);
    length += size;
    tail = dme_block_tail(&endpoint->collection);
    if (tail == 0) {
        return 10;
    }
    return dme_block_insert(&endpoint->collection, tail, packet, length) != 0 ? 10 : 0;
}
/* localdecomp:end dme_queue_unassociated */

/* localdecomp:start dme_match_remote */
/* dme_match_remote: Find an endpoint remote matching the source address, port and header ID.
 * Allow a pending handshake to fill an unset ID. Return the remote or null. */
DmeRemote *dme_match_remote(DmeEndpointState *endpoint, DmePeerInfo *header, u32 address, u32 port) {
    DmeRemote *candidate = 0;
    DmeRemote *remote;
    u32 index;
    u32 state;
    u32 id;
    u32 connectionId;
    u32 alternateId;

    if (!endpoint) {
        return 0;
    }

    remote = endpoint->entries;
    for (index = 0; index < endpoint->count; ++index, ++remote) {
        state = remote->state;
        if (state && address == remote->destination && port == remote->channel) {
            id = header->id;
            connectionId = remote->value;
            if (id == connectionId) {
                return remote;
            }
            alternateId = remote->alternate;
            if (id == alternateId) {
                return remote;
            }
            if (state - 8U < 2U && (!id || !connectionId))
                candidate = remote;
            if (state - 11U < 2U && !alternateId) {
                remote->alternate = id;
                return remote;
            }
        }
    }
    return candidate;
}
/* localdecomp:end dme_match_remote */

typedef struct {
    u8 type;
    u8 playerId;
    u8 reserved[2];
    u32 value;
    u32 extra;
} ControlMessage;
typedef s32 (*SendProc)(DmeItem *, u32, s32, const void *, u32, u32 *);
extern SocketApi *dme_socket_api_00167FF8;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_send_remote_reset */
/* dme_send_remote_reset: Send a 12-byte reset to a known remote using the endpoint's socket and
 * channel. Return zero regardless of send status. */
s32 dme_send_remote_reset(DmeEndpointState *endpoint, DmeRemote *remote) {
    ControlMessage message;
    u32 sent;
    SendProc send;

    sent = 0;
    func_0011D534(&message, 0, 12);
    message.playerId = endpoint->slot.playerId;
    message.type = 8;
    message.value = remote->value;
    send = dme_socket_api_00167FF8->sendTo;
    send(endpoint->handle, remote->destination, remote->channel, &message, 12, &sent);
    return 0;
}
/* localdecomp:end dme_send_remote_reset */

extern SocketApi *dme_socket_api_00167FF8;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_send_address_reset */
/* dme_send_address_reset: Send a reset with the received connection ID to an unknown address
 * and port. Return 2 for a missing endpoint or zero. */
s32 dme_send_address_reset(DmeEndpointState *endpoint, s32 address, s32 port, u32 connectionId) {
    DmePacketHeader packet;
    u32 transferred = 0;

    if (endpoint == 0) {
        return 2;
    }

    func_0011D534(&packet, 0, sizeof(packet));
    packet.flags = 8;
    packet.channel = endpoint->slot.playerId;
    packet.id = connectionId;
    dme_socket_api_00167FF8->sendTo(endpoint->handle, address, port, &packet, sizeof(packet), &transferred);
    return 0;
}
/* localdecomp:end dme_send_address_reset */

/* localdecomp:start dme_send_ack */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: the order of the first header loads and stores (retail loads
 * peer->type, remote->value, then the player id, and stores the id before the length; all 120
 * orders of the five assignments and temporaries for the loaded values give 4 to 7). Retail's
 * instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
extern void *func_0011D380(void *dst, const void *src, u32 size);

/* The five-byte connect reply: the peer's type and its value, unaligned. */
typedef struct {
    u8 type;
    u8 value[4];
} PacketAcknowledgement;

/* DmeHandshakeApi (structs/mp_dme_item.h) with the cipher entry at 0x3C. */
typedef struct {
    u8 pad00[0x3C];
    u32 (*encrypt)(s32, s32, u8 *, u32);
} AckClientApi;

extern AckClientApi *dme_client_api_001694D8;
extern SocketApi *dme_socket_api_00167FF8;
extern s32 dme_queue_packet(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
extern s32 dme_peer_key_mode(void);

/* dme_send_ack: Queue a five-byte acknowledgement of the received packet for the remote. Fall
 * back to the endpoint socket if queuing fails. Return a queue or send status. */
s32 dme_send_ack(DmeEndpointState *endpoint, DmeRemote *remote, DmePeerInfo *received) {
    DmePacketHeader header;
    PacketAcknowledgement reply;
    u32 trailer = 0;
    u32 sent = 0;
    s32 result;
    s32 length;
    s32 error;

    /* The payload echoes the received flags and four-byte sequence. */
    header.flags = 0x20;
    header.channel = endpoint->slot.playerId;
    header.id = remote->value;
    header.length = 5;
    reply.type = received->type;
    header.sequence = 0;
    __builtin_memcpy(reply.value, &received->value, 4);
    result = dme_queue_packet(endpoint, remote, &header, (s32)&reply, 5);
    if (result != 0) {
        __builtin_memcpy(endpoint->buffer, &header, sizeof(header));
        if (dme_peer_key_mode() == 1) {
            length = 0x15;
            trailer = dme_client_api_001694D8->encrypt(-1, remote->handle, (u8 *)&reply, 5);
            __builtin_memcpy(endpoint->buffer + 0xC, &reply, 5);
            __builtin_memcpy(endpoint->buffer + 0x11, &trailer, 4);
        } else {
            length = 0x11;
            __builtin_memcpy(endpoint->buffer + 0xC, &reply, 5);
        }
        error = dme_socket_api_00167FF8->sendTo(endpoint->handle, remote->destination, remote->channel, endpoint->buffer,
                                   length, &sent);
        if (sent != length) {
            result = 12;
        }
        if (error) {
            result = 16;
        }
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_send_ack\n"
    ".ent dme_send_ack\n"
    "dme_send_ack:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	daddu $12, $6, $0\n"
    "	sd $16, 0x30($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x38($sp)\n"
    "	addiu $2, $0, 0x20\n"
    "	sd $18, 0x40($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $20, 0x50($sp)\n"
    "	addiu $20, $sp, 0x10\n"
    "	sd $19, 0x48($sp)\n"
    "	addiu $3, $0, 0x5\n"
    "	sd $31, 0x58($sp)\n"
    "	daddu $6, $sp, $0\n"
    "	daddu $7, $20, $0\n"
    "	lbu $11, 0x0($12)\n"
    "	lw $10, 0x68($18)\n"
    "	lbu $9, 0x7C($16)\n"
    "	sw $10, 0x4($sp)\n"
    "	sb $2, 0x0($sp)\n"
    "	sb $9, 0x1($sp)\n"
    "	sh $3, 0x2($sp)\n"
    "	sb $11, 0x10($sp)\n"
    "	sw $0, 0x20($sp)\n"
    "	sw $0, 0x24($sp)\n"
    "	sw $0, 0x8($sp)\n"
    "	lwl $2, 0xB($12)\n"
    "	lwr $2, 0x8($12)\n"
    "	swl $2, 0x14($sp)\n"
    "	swr $2, 0x11($sp)\n"
    "	jal dme_queue_packet\n"
    "	addiu $8, $0, 0x5\n"
    "	daddu $17, $2, $0\n"
    "	beqz $17, .L0016965C\n"
    "	daddu $2, $17, $0\n"
    "	lw $2, 0x44($16)\n"
    "	ldl $3, 0x7($sp)\n"
    "	ldr $3, 0x0($sp)\n"
    "	lwl $4, 0xB($sp)\n"
    "	lwr $4, 0x8($sp)\n"
    "	sdl $3, 0x7($2)\n"
    "	sdr $3, 0x0($2)\n"
    "	swl $4, 0xB($2)\n"
    "	jal dme_peer_key_mode\n"
    "	swr $4, 0x8($2)\n"
    "	addiu $4, $0, -0x1\n"
    "	addiu $3, $0, 0x1\n"
    "	daddu $6, $20, $0\n"
    "	bne $2, $3, .L001695F8\n"
    "	addiu $7, $0, 0x5\n"
    "	lui $2, %hi(dme_client_api_short)\n"
    "	lw $5, 0x80($18)\n"
    "	lw $3, %lo(dme_client_api_short)($2)\n"
    "	lw $2, 0x3C($3)\n"
    "	jalr $2\n"
    "	addiu $19, $0, 0x15\n"
    "	lw $3, 0x44($16)\n"
    "	sw $2, 0x20($sp)\n"
    "	lwl $9, 0x3($20)\n"
    "	lwr $9, 0x0($20)\n"
    "	lb $10, 0x4($20)\n"
    "	swl $9, 0xF($3)\n"
    "	swr $9, 0xC($3)\n"
    "	sb $10, 0x10($3)\n"
    "	lw $2, 0x44($16)\n"
    "	lwl $5, 0x23($sp)\n"
    "	lwr $5, 0x20($sp)\n"
    "	swl $5, 0x14($2)\n"
    "	swr $5, 0x11($2)\n"
    "	b .L0016961C\n"
    "	lui $2, %hi(dme_socket_api_short)\n"
    "	nop\n"
    ".L001695F8:\n"
    "	lw $2, 0x44($16)\n"
    "	addiu $19, $0, 0x11\n"
    "	lwl $3, 0x3($20)\n"
    "	lwr $3, 0x0($20)\n"
    "	lb $4, 0x4($20)\n"
    "	swl $3, 0xF($2)\n"
    "	swr $3, 0xC($2)\n"
    "	sb $4, 0x10($2)\n"
    "	lui $2, %hi(dme_socket_api_short)\n"
    ".L0016961C:\n"
    "	lw $4, 0x0($16)\n"
    "	lw $3, %lo(dme_socket_api_short)($2)\n"
    "	daddu $8, $19, $0\n"
    "	lw $5, 0x8($18)\n"
    "	addiu $9, $sp, 0x24\n"
    "	lw $2, 0x20($3)\n"
    "	lw $6, 0xC($18)\n"
    "	jalr $2\n"
    "	lw $7, 0x44($16)\n"
    "	addiu $5, $0, 0xC\n"
    "	lw $3, 0x24($sp)\n"
    "	addiu $4, $0, 0x10\n"
    "	xor $3, $3, $19\n"
    "	movn $17, $5, $3\n"
    "	movn $17, $4, $2\n"
    "	daddu $2, $17, $0\n"
    ".L0016965C:\n"
    "	ld $16, 0x30($sp)\n"
    "	ld $17, 0x38($sp)\n"
    "	ld $18, 0x40($sp)\n"
    "	ld $19, 0x48($sp)\n"
    "	ld $20, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_send_ack\n"
);
#endif
/* localdecomp:end dme_send_ack */
/* localdecomp:start dme_check_duplicate */
/* A peer record's first word, also read as its flags byte (bit 1 reliable, bit 2 ack). */
typedef struct {
    union {
        u32 word;
        u8 flags;
    } head;
    u32 id;
    s32 sequence;
} ReceivedSequence;

/* The remote's sequence numbers: last reliable packet and last acknowledgement. */
typedef struct {
    s32 state;
    u8 pad04[0x24];
    DmeWriteCursor receiveQueue;
    u8 pad40[0x34];
    s32 lastOrderedSequence;
    s32 lastDelivered;
} RemoteSequences;

extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);

/* dme_check_duplicate: Check info against the remote's delivered sequence and queued packets.
 * Set duplicate for an acknowledgement already covered or queued, or an old reliable packet.
 * Return zero or 1 for a missing remote. */
s32 dme_check_duplicate(DmeRemote *remote, DmePeerInfo *info, s32 *duplicate) {
    RemoteSequences *sequences = (RemoteSequences *)remote;
    ReceivedSequence *packet = (ReceivedSequence *)info;
    DmeBlock *node;
    DmePacketHeader *header;

    *duplicate = 0;
    if (sequences == 0) {
        return 1;
    }
    if (sequences->state != 0) {
        if ((packet->head.word & 6) == 6 || (packet->head.flags & 4)) {
            if (sequences->lastDelivered - packet->sequence >= 0 && sequences->lastDelivered != 0) {
                *duplicate = 1;
            } else {
                for (node = dme_block_head(&sequences->receiveQueue); node != 0; node = node->next) {
                    if (node->size != 0) {
                        header = (DmePacketHeader *)dme_block_payload((u8 *)node);
                        if ((header->flags & 4) && header->sequence == packet->sequence) {
                            *duplicate = 1;
                            break;
                        }
                    }
                }
            }
        } else if (packet->head.flags & 2) {
            if (sequences->lastOrderedSequence - packet->sequence >= 0) {
                *duplicate = 1;
                if ((u32)sequences->lastOrderedSequence <= 0x7FFFFFFE && packet->sequence < 0) {
                    sequences->lastOrderedSequence = packet->sequence;
                    *duplicate = 0;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end dme_check_duplicate */
/* localdecomp:start dme_update_retry_timeout */
typedef struct {
    u8 pad00[0x50];
    DmeTime timer;
    u32 pending;
    u32 deviation;
    u32 average;
    u32 timeout;
} RoundTripStats;
extern s32 dme_timer_elapsed(DmeTime *, u32 *);

/* dme_update_retry_timeout: Use a matching reliable reply's flags and sequence to update the
 * request's round-trip average and deviation. Return zero or one for a null request. */
s32 dme_update_retry_timeout(ReliableRequest *request, u8 flags, u32 sequence) {
    RoundTripStats *rtt = (RoundTripStats *)request;
    u32 sample;
    u32 average;
    u32 deviation;
    u32 margin;
    u32 timeout;
    s32 difference;

    if (rtt == 0) {
        return 1;
    }
    if ((flags & 4) && rtt->pending != 0 && sequence == rtt->pending) {
        dme_timer_elapsed(&rtt->timer, &sample);
        average = rtt->average;
        deviation = rtt->deviation;
        if (average == 0) {
            average = sample;
            deviation = sample >> 1;
        } else {
            difference = average - sample;
            difference = difference < 0 ? -difference : difference;
            deviation = (deviation * 3 + difference) >> 2;
            average = (average * 7 + sample) >> 3;
        }
        margin = deviation;
        if (margin == 0) {
            margin = 1;
        }
        timeout = average + margin;
        rtt->average = average;
        rtt->deviation = deviation;
        /* Cap the estimated retry interval at half a second. */
        if (timeout > 500) {
            timeout = 500;
        }
        rtt->pending = 0;
        rtt->timeout = timeout;
    }
    return 0;
}
/* localdecomp:end dme_update_retry_timeout */
/* localdecomp:start dme_endpoint_open_socket */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: in the own-socket arm the address of D_001A1B6C and the constant 1
 * for options.flags are computed in the other order (two words swapped). Retail's instructions,
 * with symbol names. */
#if 0 /* C version (2 diffs) */
/* The socket methods at D_001A1B6C used to open an endpoint. */
typedef struct {
    u8 pad00[8];
    s32 (*restart)(void);
    u8 pad0c[8];
    s32 (*connect)(DmeItem **socket, u32 address, s32 port, SocketOptions *options);
    u8 pad18[0x3C - 0x18];
    s32 (*getAddress)(u32 *address);
    u8 pad40[0x54 - 0x40];
    s32 (*getPort)(DmeItem *socket, u32 *port);
} SocketOpenApi;

extern SocketOpenApi *dme_socket_api_00167FF8;
extern DmeItem *dme_shared_socket;
extern u32 dme_shared_port;
extern u8 *dme_shared_send_buffer;
extern u8 *dme_shared_receive_buffer;
extern DmeEndpointState *dme_shared_endpoints[8];
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_heap_calloc(void *, unsigned long);

/* dme_endpoint_open_socket: Bind a datagram socket for the endpoint and save its address and
 * port. Return zero or a capacity, allocation, socket or channel error. */
s32 dme_endpoint_open_socket(DmeEndpointState *endpoint) {
    SocketOptions options;
    DmeEndpointState **slot;
    s32 result;

    /* Channels 0 to 7 share one port and two 1450-byte buffers. */
    if (endpoint->slot.index < 8) {
        if (endpoint->capacity >= 0x59F) {
            return 1;
        }
        if (dme_shared_socket == 0) {
            dme_shared_port = endpoint->port;
            dme_heap_calloc(&dme_shared_send_buffer, 0x5AA);
            if (dme_shared_send_buffer == 0) {
                return 9;
            }
            dme_heap_calloc(&dme_shared_receive_buffer, 0x5AA);
            if (dme_shared_receive_buffer == 0) {
                return 9;
            }
            func_0011D534(dme_shared_endpoints, 0, sizeof(dme_shared_endpoints));
            func_0011D534(&options, 0, sizeof(options));
            options.capacity = 0x5AA;
            options.flags = 1;
            result = dme_socket_api_00167FF8->connect(&dme_shared_socket, 0, dme_shared_port, &options);
            if (result == 5) {
                if (dme_socket_api_00167FF8->restart() != 0) {
                    return 0x10;
                }
                if (dme_socket_api_00167FF8->connect(&dme_shared_socket, 0, dme_shared_port, &options) != 0) {
                    return 0x10;
                }
            } else if (result != 0) {
                return 0x10;
            }
            if (dme_socket_api_00167FF8->getPort(dme_shared_socket, &dme_shared_port) != 0) {
                return 0x10;
            }
            endpoint->port = dme_shared_port;
        }
        /* FAKEMATCH: do { } while (0) groups the slot and port tests (retail's branch forms) */
        do {
            if (dme_shared_endpoints[endpoint->slot.index] != 0) {
                return 0x11;
            }
            if (endpoint->port != dme_shared_port) {
                return 0x10;
            }
        } while (0);
        dme_shared_endpoints[endpoint->slot.index] = endpoint;
        endpoint->handle = dme_shared_socket;
        endpoint->buffer = dme_shared_send_buffer;
        endpoint->receiveBuffer = dme_shared_receive_buffer;
    } else {
        if (endpoint->capacity >= 0x59F) {
            return 1;
        }
        dme_heap_calloc(&endpoint->buffer, endpoint->capacity + 0xC);
        if (endpoint->buffer == 0) {
            return 9;
        }
        dme_heap_calloc(&endpoint->receiveBuffer, endpoint->capacity + 0xC);
        if (endpoint->receiveBuffer == 0) {
            return 9;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.capacity = endpoint->capacity + 0xC;
        options.flags = 1;
        result = dme_socket_api_00167FF8->connect(&endpoint->handle, 0, endpoint->port, &options);
        if (result == 5) {
            if (dme_socket_api_00167FF8->restart() != 0) {
                return 0x10;
            }
            if (dme_socket_api_00167FF8->connect(&endpoint->handle, 0, endpoint->port, &options) != 0) {
                return 0x10;
            }
        } else if (result != 0) {
            return 0x10;
        }
        if (dme_socket_api_00167FF8->getPort(endpoint->handle, &endpoint->port) != 0) {
            return 0x10;
        }
    }
    return dme_socket_api_00167FF8->getAddress(&endpoint->address) != 0 ? 0x10 : 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_endpoint_open_socket\n"
    ".ent dme_endpoint_open_socket\n"
    "dme_endpoint_open_socket:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $18, 0x20($sp)\n"
    "	sd $19, 0x28($sp)\n"
    "	sd $20, 0x30($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $22, 0x40($sp)\n"
    "	sd $23, 0x48($sp)\n"
    "	sd $31, 0x50($sp)\n"
    "	lw $5, 0x7C($17)\n"
    "	sltiu $2, $5, 0x8\n"
    "	beql $2, $0, .L00169A98\n"
    "	lw $5, 0x58($17)\n"
    "	lw $3, 0x58($17)\n"
    "	sltiu $3, $3, 0x59F\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x1\n"
    "	lui $20, %hi(dme_shared_socket_short)\n"
    "	addiu $19, $20, %lo(dme_shared_socket_short)\n"
    "	lw $2, 0x0($19)\n"
    "	bnel $2, $0, .L00169A3C\n"
    "	lui $22, %hi(dme_shared_endpoints_short)\n"
    "	lw $2, 0x78($17)\n"
    "	lui $23, %hi(dme_shared_port_short)\n"
    "	lui $16, %hi(dme_shared_send_buffer_short)\n"
    "	addiu $18, $23, %lo(dme_shared_port_short)\n"
    "	addiu $16, $16, %lo(dme_shared_send_buffer_short)\n"
    "	sw $2, 0x0($18)\n"
    "	daddu $4, $16, $0\n"
    "	jal dme_heap_calloc\n"
    "	addiu $5, $0, 0x5AA\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	lui $16, %hi(dme_shared_receive_buffer_short)\n"
    "	addiu $5, $0, 0x5AA\n"
    "	addiu $16, $16, %lo(dme_shared_receive_buffer_short)\n"
    "	jal dme_heap_calloc\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	lui $22, %hi(dme_shared_endpoints_short)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0x20\n"
    "	jal func_0011D534\n"
    "	addiu $4, $22, %lo(dme_shared_endpoints_short)\n"
    "	daddu $5, $0, $0\n"
    "	daddu $4, $sp, $0\n"
    "	addiu $6, $0, 0xC\n"
    "	jal func_0011D534\n"
    "	lui $21, %hi(dme_socket_api_short)\n"
    "	addiu $16, $21, %lo(dme_socket_api_short)\n"
    "	addiu $3, $0, 0x5AA\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $6, 0x0($16)\n"
    "	sw $3, 0x4($sp)\n"
    "	daddu $4, $19, $0\n"
    "	sw $2, 0x0($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($6)\n"
    "	daddu $7, $sp, $0\n"
    "	jalr $2\n"
    "	lw $6, 0x0($18)\n"
    "	daddu $3, $2, $0\n"
    "	addiu $2, $0, 0x5\n"
    "	bne $3, $2, .L00169A08\n"
    "	nop\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	nop\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $3, 0x0($16)\n"
    "	daddu $4, $19, $0\n"
    "	lw $6, 0x0($18)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	jalr $2\n"
    "	daddu $7, $sp, $0\n"
    "	beqz $2, .L00169A14\n"
    "	lw $3, %lo(dme_socket_api_short)($21)\n"
    "	b .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	nop\n"
    ".L00169A08:\n"
    "	bnez $3, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $3, %lo(dme_socket_api_short)($21)\n"
    ".L00169A14:\n"
    "	addiu $16, $23, %lo(dme_shared_port_short)\n"
    "	lw $4, %lo(dme_shared_socket_short)($20)\n"
    "	lw $2, 0x54($3)\n"
    "	jalr $2\n"
    "	daddu $5, $16, $0\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $2, 0x0($16)\n"
    "	lw $5, 0x7C($17)\n"
    "	sw $2, 0x78($17)\n"
    ".L00169A3C:\n"
    "	addiu $2, $22, %lo(dme_shared_endpoints_short)\n"
    "	sll $3, $5, 2\n"
    "	addu $5, $3, $2\n"
    "	lw $4, 0x0($5)\n"
    "	bnel $4, $0, .L00169BD0\n"
    "	addiu $2, $0, 0x11\n"
    "	lui $2, %hi(dme_shared_port_short)\n"
    "	lw $4, 0x78($17)\n"
    "	lw $3, %lo(dme_shared_port_short)($2)\n"
    "	bne $4, $3, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $2, %lo(dme_shared_socket_short)($20)\n"
    "	lui $3, %hi(dme_shared_send_buffer_short)\n"
    "	sw $17, 0x0($5)\n"
    "	lui $4, %hi(dme_shared_receive_buffer_short)\n"
    "	sw $2, 0x0($17)\n"
    "	lui $21, %hi(dme_socket_api_short)\n"
    "	lw $2, %lo(dme_shared_send_buffer_short)($3)\n"
    "	sw $2, 0x44($17)\n"
    "	lw $3, %lo(dme_shared_receive_buffer_short)($4)\n"
    "	b .L00169BB4\n"
    "	sw $3, 0x48($17)\n"
    "	nop\n"
    ".L00169A98:\n"
    "	sltiu $3, $5, 0x59F\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $5, $5, 0xC\n"
    "	addiu $16, $17, 0x44\n"
    "	dsll32 $5, $5, 0\n"
    "	daddu $4, $16, $0\n"
    "	jal dme_heap_calloc\n"
    "	dsrl32 $5, $5, 0\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	lw $5, 0x58($17)\n"
    "	addiu $16, $17, 0x48\n"
    "	daddu $4, $16, $0\n"
    "	addiu $5, $5, 0xC\n"
    "	dsll32 $5, $5, 0\n"
    "	jal dme_heap_calloc\n"
    "	dsrl32 $5, $5, 0\n"
    "	lw $3, 0x0($16)\n"
    "	beqz $3, .L00169BD0\n"
    "	addiu $2, $0, 0x9\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0xC\n"
    "	jal func_0011D534\n"
    "	lui $21, %hi(dme_socket_api_short)\n"
    "	lw $3, 0x58($17)\n"
    "	addiu $16, $21, %lo(dme_socket_api_short)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $3, $3, 0xC\n"
    "	lw $6, 0x0($16)\n"
    "	sw $3, 0x4($sp)\n"
    "	daddu $4, $17, $0\n"
    "	sw $2, 0x0($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($6)\n"
    "	daddu $7, $sp, $0\n"
    "	lw $6, 0x78($17)\n"
    "	jalr $2\n"
    "	daddu $18, $21, $0\n"
    "	daddu $3, $2, $0\n"
    "	addiu $2, $0, 0x5\n"
    "	bne $3, $2, .L00169B90\n"
    "	nop\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	nop\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $3, 0x0($16)\n"
    "	daddu $4, $17, $0\n"
    "	lw $6, 0x78($17)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	jalr $2\n"
    "	daddu $7, $sp, $0\n"
    "	beqz $2, .L00169B98\n"
    "	addiu $2, $0, 0x10\n"
    "	b .L00169BD4\n"
    "	ld $16, 0x10($sp)\n"
    ".L00169B90:\n"
    "	bnez $3, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    ".L00169B98:\n"
    "	lw $3, %lo(dme_socket_api_short)($18)\n"
    "	addiu $5, $17, 0x78\n"
    "	lw $2, 0x54($3)\n"
    "	jalr $2\n"
    "	lw $4, 0x0($17)\n"
    "	bnez $2, .L00169BD0\n"
    "	addiu $2, $0, 0x10\n"
    ".L00169BB4:\n"
    "	lw $3, %lo(dme_socket_api_short)($21)\n"
    "	lw $2, 0x3C($3)\n"
    "	jalr $2\n"
    "	addiu $4, $17, 0x74\n"
    "	addiu $3, $0, 0x10\n"
    "	movz $3, $0, $2\n"
    "	daddu $2, $3, $0\n"
    ".L00169BD0:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00169BD4:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $31, 0x50($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_endpoint_open_socket\n"
);
#endif
/* localdecomp:end dme_endpoint_open_socket */

extern SocketApi *dme_socket_api_00167FF8;
extern DmeEndpointState *dme_shared_endpoints[8];
extern DmeItem *dme_shared_socket;
extern u32 dme_shared_port;
extern void *dme_shared_send_buffer_00169C00;
extern void *dme_shared_receive_buffer_00169C00;
extern DmeRequest *dme_shared_discovery_request;
extern s32 dme_shared_discovery_started;
extern s32 dme_heap_free(void *);
extern s32 net_destroy_discovery(DmeRequest *);

/* localdecomp:start dme_endpoint_close_socket */
/* dme_endpoint_close_socket: Release the endpoint socket, buffers and discovery request. Free
 * shared resources only when the last channel leaves. Return zero. */
s32 dme_endpoint_close_socket(DmeEndpointState *endpoint) {
    u32 channel;
    s32 empty = 1;

    if (endpoint->slot.index < 8U) {
        dme_shared_endpoints[endpoint->slot.index] = 0;
        for (channel = 0; channel < 8U; channel++) {
            if (dme_shared_endpoints[channel] != 0)
                empty = 0;
        }
        if (empty) {
            dme_socket_api_00167FF8->close(dme_shared_socket);
            dme_shared_socket = 0;
            dme_shared_port = 0;
            dme_heap_free(&dme_shared_send_buffer_00169C00);
            dme_heap_free(&dme_shared_receive_buffer_00169C00);
            if (dme_shared_discovery_request != 0) {
                net_destroy_discovery(dme_shared_discovery_request);
                dme_shared_discovery_request = 0;
                dme_shared_discovery_started = 0;
            }
        }
    } else {
        dme_socket_api_00167FF8->close(endpoint->handle);
        dme_heap_free(&endpoint->buffer);
        dme_heap_free(&endpoint->receiveBuffer);
        if (endpoint->request != 0) {
            net_destroy_discovery(endpoint->request);
            endpoint->request = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_endpoint_close_socket */

/* localdecomp:start dme_endpoint_discovery_complete */
/* dme_endpoint_discovery_complete: Map the discovery status to event 5 on the endpoint in the
 * callback context or on all shared waiters. The request, ID, address and port are unused. */
void dme_endpoint_discovery_complete(DmeRequest *unusedRequest, s32 status, s32 unusedId, s32 unusedAddress, s32 unusedPort, void *context) {
    DmeEndpointState *endpoint = context;
    u32 channel;
    DmeEndpointState *current;

    if (endpoint == 0) {
        return;
    }

    if (endpoint->slot.index < 8) {
        dme_shared_discovery_started = 0;
        for (channel = 0; channel < 8; channel++) {
            current = dme_shared_endpoints[channel];
            if (current != 0 && current->active != 0) {
                current->active = 0;
                current->callback(endpoint, 0, 5, status ? 15 : 0, current->context);
            }
        }
    } else {
        endpoint->active = 0;
        endpoint->callback(endpoint, 0, 5, status ? 15 : 0, endpoint->context);
    }
}
/* localdecomp:end dme_endpoint_discovery_complete */
