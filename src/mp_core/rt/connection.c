#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void rt_free_connection(s32);
extern s32 rt_open_connection(void *, s32);
extern s32 rt_poll_connection(u32, s32);
extern s32 rt_drain_discovery(void);
/* --- end of declarations from other files --- */

/* localdecomp:start rt_open_connection */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: with $a1 pinned for the 0x248 capacity of the mode 1 connect, the
 * mode 0 connect still stores options.flags = 0 before loading the connect pointer (retail:
 * after). Under #if 0 the function takes (s32 *, TransportOpenParams *), where the file's
 * declaration says (void *, s32). Retail's instructions, with symbol names. */
#if 0 /* C version (2 diffs) */
/* What func_0016B620 opens a connection with: copied whole into the connection at 0x0C. */
typedef struct {
    u32 mode;
    u32 address;
    s32 port;
    u32 worldId;
    s32 localPort;
    u32 channel;
    u32 echoInterval;
    u32 flushPeriod;
    u32 incomingSize;
    u32 outgoingSize;
    u8 *data;
    u32 length;
    void *context;
    void *callback;
    void *onState;
    void *onData;
    void *onStatus;
    void *onAddress;
} TransportOpenParams;

/* A TransportConnection with the copy of its open parameters (0x0C to 0x54) and its handlers. */
typedef struct {
    s32 id;
    s32 mode;
    s32 state;
    u8 pad0c[0x34 - 0x0C];
    u8 *data;
    u32 length;
    u8 pad3c[0x60 - 0x3C];
    s32 acceptedAddress;
    u8 pad64[0x70 - 0x64];
    TransportPeer *peers[2];
    TransportPeer *session;
    void *context;
    EntryCallback callback;
    void (*onData)(void *, u32, u8 *, u32);
    void (*onState)(void *);
    void (*onStatus)(void *, s32);
    void (*onAddress)(void *, s32, s32, s32, s32, u32, u8 *);
} TransportOpenConnection;

/* The TransportPeer fields reset when a connection opens. */
typedef struct {
    u8 pad00[4];
    s32 active;
    s32 id;
    u8 pad0c[4];
    u32 address;
    s32 port;
    DmeItem *handle;
    DmeTime flushTimer;
    DmeTime receiveTimer;
    u32 echoInterval;
    DmeTime echoTimer;
    u32 outstandingEchoes;
    u32 flushPeriod;
    u32 flushPending;
    u8 pad44[0x50 - 0x44];
    DmeRing incoming;
    DmeRing outgoing;
    u8 pad80[8];
    u32 messageLength;
    u32 messagePending;
} TransportOpenPeer;

/* The client table at D_001A1DE0 (the two entries used here). */
typedef struct {
    u8 pad00[0x14];
    s32 (*setChannel)(u32 id, u32 flushTimer, u32 channel);
    u8 pad18[0x5C - 0x18];
    s32 (*open)(u32 id);
} ClientOpenApi;

extern ClientOpenApi *dme_client_api;
extern SocketApi *dme_socket_api;
extern u32 rt_connection_slots;
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_ring_clear(DmeRing *);
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_timer_start(DmeTime *);
extern s32 rt_poll_stream_connect(TransportConnection *);
extern s32 rt_allocate_connection(s32 *outId, u32 mode, u32 incomingSize, u32 outgoingSize);
extern void *rt_connection_at(u32);
extern s32 rt_socket_status(s32);

/* rt_open_connection: Allocate the connection from the supplied parameters, copy callbacks and
 * payload, open the selected sockets and write its ID. Return zero or a setup or poll error. */
s32 rt_open_connection(s32 *connectionId, TransportOpenParams *params) {
    s32 id;
    TransportOpenConnection *connection;
    TransportOpenPeer *peer;
    SocketOptions options;
    s32 result;
    u32 index;
    s32 mode;
    u32 requestedMode;

    id = 0;
    if (params->port == 0) {
        return 2;
    }
    if (params->callback == 0) {
        return 2;
    }
    requestedMode = params->mode;
    if (requestedMode >= 2) {
        return 2;
    }
    *connectionId = rt_connection_slots + 1;
    result = rt_allocate_connection(&id, requestedMode, params->incomingSize, params->outgoingSize);
    if (result != 0) {
        return result;
    }
    *connectionId = id;
    if (dme_client_api != 0) {
        dme_client_api->open(id & 0x7FFFFFFF);
        dme_client_api->setChannel(id & 0x7FFFFFFF, 0, params->channel);
    }
    connection = rt_connection_at(id);
    connection->state = 0;
    func_0011D380(&connection->pad0c, params, sizeof(*params));
    if (params->data != 0 && params->length != 0) {
        if (dme_heap_calloc(&connection->data, params->length) != 0) {
            return 8;
        }
        func_0011D380(connection->data, params->data, params->length);
        connection->length = params->length;
    } else {
        connection->data = 0;
        connection->length = 0;
    }
    connection->callback = params->callback;
    connection->onData = params->onData;
    connection->onState = params->onState;
    connection->onStatus = params->onStatus;
    connection->onAddress = params->onAddress;
    connection->context = params->context;
    connection->acceptedAddress = 0;
    for (index = 0; index < 2; index++) {
        peer = (TransportOpenPeer *)connection->peers[index];
        if (peer != 0) {
            peer->messageLength = 0;
            peer->messagePending = 0;
            dme_timer_start(&peer->flushTimer);
            dme_timer_start(&peer->receiveTimer);
            peer->echoInterval = params->echoInterval;
            peer->outstandingEchoes = 0;
            dme_timer_start(&peer->echoTimer);
            peer->flushPeriod = params->flushPeriod;
            peer->flushPending = 0;
            dme_ring_clear(&peer->incoming);
            dme_ring_clear(&peer->outgoing);
        }
    }
    connection->state = 2;
    mode = connection->mode;
    /* The optional UDP channel stays inactive until the server accepts it. */
    if (mode == 1) {
        peer = (TransportOpenPeer *)connection->peers[1];
        if (peer == 0) {
            return 9;
        }
        func_0011D534(&options, 0, sizeof(options));
        {
            /* FAKEMATCH: register pin: retail keeps the capacity in $a1 */
            register u32 capacity __asm__("$5") = 0x248;
            options.capacity = capacity;
        }
        options.flags = mode;
        result = rt_socket_status(dme_socket_api->connect(&peer->handle, 0, params->localPort, &options));
        if (result != 0) {
            return result;
        }
        peer->active = 0;
        mode = connection->mode;
    }
    if (mode < 2U) {
        peer = (TransportOpenPeer *)connection->peers[0];
        if (peer == 0) {
            return 9;
        }
        peer->address = params->address;
        peer->port = params->port;
        func_0011D534(&options, 0, sizeof(options));
        /* Start the stream connection without blocking for completion. */
        options.field08 = 1;
        options.flags = 0;
        result = rt_socket_status(dme_socket_api->connect(&peer->handle, params->address, params->port, &options));
        if (result != 0) {
            return result;
        }
        peer->active = 1;
        connection->session = (TransportPeer *)peer;
    }
    if (connection->session == 0) {
        return 9;
    }
    if (connection->id != connection->session->id) {
        return 1;
    }
    return rt_poll_stream_connect((TransportConnection *)connection);
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl rt_open_connection\n"
    ".ent rt_open_connection\n"
    "rt_open_connection:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $16, 0x20($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $18, 0x30($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $17, 0x28($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	lw $3, 0x8($18)\n"
    "	beqz $3, .L0016B914\n"
    "	sw $0, 0x10($sp)\n"
    "	lw $3, 0x34($18)\n"
    "	beql $3, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $5, 0x0($18)\n"
    "	sltiu $3, $5, 0x2\n"
    "	beql $3, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	lui $3, %hi(rt_connection_slots_short)\n"
    "	addiu $4, $sp, 0x10\n"
    "	lw $2, %lo(rt_connection_slots_short)($3)\n"
    "	addiu $2, $2, 0x1\n"
    "	sw $2, 0x0($16)\n"
    "	lw $6, 0x20($18)\n"
    "	jal rt_allocate_connection\n"
    "	lw $7, 0x24($18)\n"
    "	bnel $2, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $4, 0x10($sp)\n"
    "	lui $2, %hi(dme_client_api_short)\n"
    "	addiu $17, $2, %lo(dme_client_api_short)\n"
    "	sw $4, 0x0($16)\n"
    "	lw $2, 0x0($17)\n"
    "	beqz $2, .L0016B6E8\n"
    "	nop\n"
    "	lui $16, (0x7FFFFFFF >> 16)\n"
    "	lw $2, 0x5C($2)\n"
    "	ori $16, $16, (0x7FFFFFFF & 0xFFFF)\n"
    "	jalr $2\n"
    "	and $4, $4, $16\n"
    "	lw $3, 0x0($17)\n"
    "	lw $4, 0x10($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	lw $6, 0x14($18)\n"
    "	jalr $2\n"
    "	and $4, $4, $16\n"
    "	lw $4, 0x10($sp)\n"
    ".L0016B6E8:\n"
    "	jal rt_connection_at\n"
    "	nop\n"
    "	daddu $5, $18, $0\n"
    "	daddu $17, $2, $0\n"
    "	addiu $6, $0, 0x48\n"
    "	sw $0, 0x8($17)\n"
    "	jal func_0011D380\n"
    "	addiu $4, $17, 0xC\n"
    "	lw $3, 0x28($18)\n"
    "	beql $3, $0, .L0016B75C\n"
    "	sw $0, 0x34($17)\n"
    "	lw $5, 0x2C($18)\n"
    "	beqz $5, .L0016B758\n"
    "	dsll32 $5, $5, 0\n"
    "	addiu $16, $17, 0x34\n"
    "	dsrl32 $5, $5, 0\n"
    "	jal dme_heap_calloc\n"
    "	daddu $4, $16, $0\n"
    "	bnez $2, .L0016B914\n"
    "	addiu $2, $0, 0x8\n"
    "	lw $4, 0x0($16)\n"
    "	lw $5, 0x28($18)\n"
    "	jal func_0011D380\n"
    "	lw $6, 0x2C($18)\n"
    "	lw $3, 0x2C($18)\n"
    "	b .L0016B760\n"
    "	sw $3, 0x38($17)\n"
    "	nop\n"
    ".L0016B758:\n"
    "	sw $0, 0x34($17)\n"
    ".L0016B75C:\n"
    "	sw $0, 0x38($17)\n"
    ".L0016B760:\n"
    "	lw $7, 0x34($18)\n"
    "	daddu $20, $0, $0\n"
    "	lw $6, 0x3C($18)\n"
    "	addiu $19, $17, 0x70\n"
    "	lw $2, 0x38($18)\n"
    "	lw $3, 0x40($18)\n"
    "	lw $4, 0x44($18)\n"
    "	lw $5, 0x30($18)\n"
    "	sw $7, 0x80($17)\n"
    "	sw $6, 0x84($17)\n"
    "	sw $2, 0x88($17)\n"
    "	sw $3, 0x8C($17)\n"
    "	sw $4, 0x90($17)\n"
    "	sw $5, 0x7C($17)\n"
    "	sw $0, 0x60($17)\n"
    "	lw $16, 0x0($19)\n"
    ".L0016B7A0:\n"
    "	addiu $19, $19, 0x4\n"
    "	beqz $16, .L0016B7F0\n"
    "	addiu $4, $16, 0x1C\n"
    "	sw $0, 0x88($16)\n"
    "	jal dme_timer_start\n"
    "	sw $0, 0x8C($16)\n"
    "	jal dme_timer_start\n"
    "	addiu $4, $16, 0x24\n"
    "	lw $3, 0x18($18)\n"
    "	sw $0, 0x38($16)\n"
    "	addiu $4, $16, 0x30\n"
    "	jal dme_timer_start\n"
    "	sw $3, 0x2C($16)\n"
    "	lw $3, 0x1C($18)\n"
    "	sw $0, 0x40($16)\n"
    "	addiu $4, $16, 0x50\n"
    "	jal dme_ring_clear\n"
    "	sw $3, 0x3C($16)\n"
    "	jal dme_ring_clear\n"
    "	addiu $4, $16, 0x68\n"
    ".L0016B7F0:\n"
    "	addiu $20, $20, 0x1\n"
    "	sltiu $2, $20, 0x2\n"
    "	bnel $2, $0, .L0016B7A0\n"
    "	lw $16, 0x0($19)\n"
    "	lw $19, 0x4($17)\n"
    "	addiu $2, $0, 0x2\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $19, $3, .L0016B874\n"
    "	sw $2, 0x8($17)\n"
    "	lw $16, 0x74($17)\n"
    "	beqz $16, .L0016B914\n"
    "	addiu $2, $0, 0x9\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0xC\n"
    "	addiu $5, $0, 0x248\n"
    "	lui $2, %hi(dme_socket_api_short)\n"
    "	sw $5, 0x4($sp)\n"
    "	lw $3, %lo(dme_socket_api_short)($2)\n"
    "	addiu $4, $16, 0x18\n"
    "	sw $19, 0x0($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	daddu $7, $sp, $0\n"
    "	jalr $2\n"
    "	lw $6, 0x10($18)\n"
    "	jal rt_socket_status\n"
    "	daddu $4, $2, $0\n"
    "	bnel $2, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	sw $0, 0x4($16)\n"
    "	lw $19, 0x4($17)\n"
    ".L0016B874:\n"
    "	sltiu $2, $19, 0x2\n"
    "	beql $2, $0, .L0016B8F4\n"
    "	lw $3, 0x78($17)\n"
    "	lw $16, 0x70($17)\n"
    "	beqz $16, .L0016B914\n"
    "	addiu $2, $0, 0x9\n"
    "	lw $2, 0x4($18)\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0xC\n"
    "	sw $2, 0x10($16)\n"
    "	addiu $19, $0, 0x1\n"
    "	lw $2, 0x8($18)\n"
    "	jal func_0011D534\n"
    "	sw $2, 0x14($16)\n"
    "	lui $3, %hi(dme_socket_api_short)\n"
    "	lw $5, %lo(dme_socket_api_short)($3)\n"
    "	addiu $4, $16, 0x18\n"
    "	sw $19, 0x8($sp)\n"
    "	daddu $7, $sp, $0\n"
    "	lw $2, 0x14($5)\n"
    "	sw $0, 0x0($sp)\n"
    "	lw $6, 0x8($18)\n"
    "	jalr $2\n"
    "	lw $5, 0x4($18)\n"
    "	jal rt_socket_status\n"
    "	daddu $4, $2, $0\n"
    "	bnel $2, $0, .L0016B918\n"
    "	ld $16, 0x20($sp)\n"
    "	sw $19, 0x4($16)\n"
    "	sw $16, 0x78($17)\n"
    "	lw $3, 0x78($17)\n"
    ".L0016B8F4:\n"
    "	beqz $3, .L0016B914\n"
    "	addiu $2, $0, 0x9\n"
    "	lw $4, 0x8($3)\n"
    "	lw $3, 0x0($17)\n"
    "	bne $3, $4, .L0016B914\n"
    "	addiu $2, $0, 0x1\n"
    "	jal rt_poll_stream_connect\n"
    "	daddu $4, $17, $0\n"
    ".L0016B914:\n"
    "	ld $16, 0x20($sp)\n"
    ".L0016B918:\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end rt_open_connection\n"
);
#endif
/* localdecomp:end rt_open_connection */
/* localdecomp:start rt_close_connection */
/* A TransportConnection (structs/mp_dme_item.h) seen from its links: the peers and the session
   share one layout, the socket at 0x18 and the outgoing ring at 0x68 (0016C1B8 frees both rings). */
typedef struct {
    u8 pad00[0x18];
    DmeItem *handle;
    u8 pad1c[0x68 - 0x1C];
    DmeRing outgoing;
} ClosingLink;

typedef struct {
    s32 id;
    s32 mode;
    s32 state;
    u8 pad0c[0x64];
    ClosingLink *peers[2];
    ClosingLink *session;
} ClosingConnection;

extern SocketApi *dme_socket_api;
extern u8 *rt_message_scratch;
extern void *rt_connection_at(u32);
extern s32 dme_ring_used(DmeRing *, u32 *);
extern s32 dme_ring_peek(u8 *, DmeRing *, u32);
extern s32 rt_ensure_scratch(u32 size);
extern s32 rt_send_with_timeout(void *context, u8 *buffer, u32 remaining, u32 timeout);

/* rt_close_connection: Close both sockets of a live connection slot and restore state 1. In
 * state 8, first flush the outgoing ring up to twice and send a three-byte type 1 disconnect
 * notice. */
void rt_close_connection(u32 slot) {
    struct {
        u8 type;
        u8 pad[3];
    } message;
    u32 length;
    ClosingConnection *connection;
    ClosingLink *link;
    u32 index;

    connection = rt_connection_at(slot);
    if (connection == 0)
        return;
    if (connection->state == 1)
        return;
    if (connection->state == 8) {
        link = connection->session;
        if (link != 0) {
            length = 0;
            dme_ring_used(&link->outgoing, &length);
            if (length != 0) {
                rt_ensure_scratch(length);
                if (dme_ring_peek(rt_message_scratch, &link->outgoing, length) == 0) {
                    rt_send_with_timeout(link, rt_message_scratch, length, 10000);
                    if (dme_ring_used(&link->outgoing, &length) == 0 && length != 0) {
                        rt_ensure_scratch(length);
                        if (dme_ring_peek(rt_message_scratch, &link->outgoing, length) == 0)
                            rt_send_with_timeout(link, rt_message_scratch, length, 10000);
                    }
                }
            }
            connection->state = 9;
            *(u32 *)&message = 0;
            message.type = 1;
            rt_send_with_timeout(link, (u8 *)&message, 3, 10000);
        }
    }
    connection->state = 10;
    for (index = 0; index < 2; index++) {
        link = connection->peers[index];
        if (link != 0)
            dme_socket_api->close(link->handle);
    }
    connection->state = 1;
}
/* localdecomp:end rt_close_connection */

extern void *rt_live_connection(u32);
extern s32 rt_update_connection(TransportConnection *, s32);
extern s32 rt_connection_slot_active(u32);
extern AddressOps *dme_socket_api_0016BAC8;
extern s32 rt_poll_stream_connect(TransportConnection *);
extern s32 rt_update_sender(TransportConnection *, TransportPeer *);
extern s32 rt_fill_incoming(TransportPeer *);
extern s32 rt_parse_frames(TransportConnection *, TransportPeer *);
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 rt_socket_status(s32);
extern s32 dme_timer_start(DmeTime *);
extern s32 rt_has_server_key(u32);
extern s32 rt_send_public_key(void *);
extern s32 rt_send_connect_request(TransportConnection *);

/* localdecomp:start rt_poll_connection */
/* rt_poll_connection: Service the connection ID and optionally check events. Report setup
 * failures through the callback and return 11 if it freed the connection, otherwise the update
 * status. */
s32 rt_poll_connection(u32 connectionId, s32 checkEvents) {
    TransportConnection *connection;
    s32 result;
    s32 state;
    EntryCallback callback;

    connection = rt_live_connection(connectionId);
    if (!connection) {
        return 2;
    }

    result = rt_update_connection(connection, checkEvents);
    if (result && checkEvents) {
        state = connection->state;
        if (state == 2 || state == 4 || state == 3 || state == 5 ||
            state == 6 || state == 7 || state == 9 || state == 10) {
            callback = connection->callback;
            if (callback != 0) {
                s32 savedId = connection->id;
                callback(connection->context, 0, 0, 0, 1);
                if (!rt_connection_slot_active(savedId)) {
                    return 11;
                }
            }
            connection->state = 11;
        }
    }
    return result;
}
/* localdecomp:end rt_poll_connection */

/* localdecomp:start rt_update_connection */
/* rt_update_connection: Poll the connection, flush active peers and pump sockets. Read and
 * optionally dispatch incoming frames. Return 25 on a 30 second timeout or the update status. */
s32 rt_update_connection(TransportConnection *connection, s32 checkEvents) {
    s32 result;
    u32 index;
    TransportPeer *peer;
    u32 elapsed;

    if (connection->state == 2) {
        result = rt_poll_stream_connect(connection);
        if (result || connection->state == 2) {
            return result;
        }
    }

    for (index = 0; index < 2U; ++index) {
        peer = connection->peers[index];
        if (peer && peer->active) {
            result = rt_update_sender(connection, peer);
            if (result) {
                return result;
            }
        }
    }

    dme_socket_api_0016BAC8->update();

    for (index = 0; index < 2U; ++index) {
        peer = connection->peers[index];
        if (peer && peer->active) {
            result = rt_fill_incoming(peer);
            if (result) {
                return result;
            }
            if (checkEvents) {
                result = rt_parse_frames(connection, peer);
                if (result) {
                    return result;
                }
            }
        }
    }

    if (connection->state == 8) {
        if (connection->session->running) {
            elapsed = 0;
            dme_timer_elapsed(&connection->session->timer, &elapsed);
            if (elapsed > 30000U) {
                return 25;
            }
        }
    }
    return 0;
}
/* localdecomp:end rt_update_connection */

/* localdecomp:start rt_poll_stream_connect */
/* rt_poll_stream_connect: Check the connection's stream for readiness. Start timers and queue a
 * public key or connect request when ready. Return zero while pending or the operation status. */
s32 rt_poll_stream_connect(TransportConnection *connection) {
    s32 ready = 0;
    s32 result;
    u32 index;
    TransportPeer *peer;

    result = rt_socket_status(dme_socket_api_0016BAC8->poll(connection->session->handle, &ready));
    if (result != 0) {
        return result;
    }
    if (ready != 0) {
        for (index = 0; index < 2; index++) {
            peer = connection->peers[index];
            if (peer != 0) {
                dme_timer_start(&peer->first);
                dme_timer_start(&peer->second);
                dme_timer_start(&peer->third);
            }
        }
        if (rt_has_server_key(connection->id)) {
            result = rt_send_public_key(connection->session);
            if (result != 0) {
                return result;
            }
            /* Wait for the server key before sending the connect request. */
            connection->state = 3;
        } else {
            result = rt_send_connect_request(connection);
            if (result != 0) {
                return result;
            }
            connection->state = 4;
        }
    }
    return 0;
}
/* localdecomp:end rt_poll_stream_connect */

/* localdecomp:start rt_update_sender */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: gcc loads conn->state before the ping byte's store, where retail
 * stores first (volatile on either access, a barrier, other statement orders give 2 to 40). The
 * file's flags row is @ee296 @newas -O2 -G0 (retail is ee-gcc 2.96 code). Retail's instructions,
 * with symbol names. */
#if 0 /* C version (2 diffs) */
/* TransportPeer (structs/mp_dme_item.h) as the update pass reads it: the keep-alive period
   and its timer, the flush period, the pending acknowledgement and its port. */
typedef struct {
    s32 kind;
    u8 pad04[0x18];
    DmeTime flushTimer;
    u8 pad24[8];
    u32 echoInterval;
    DmeTime echoTimer;
    u32 outstandingEchoes;
    u32 flushPeriod;
    s32 flushPending;
    u32 flushTarget;
    u8 pad48[0x20];
    DmeRing outgoing;
} SendingPeer;

/* TransportConnection with the hello timer at 0x68. */
typedef struct {
    u8 pad00[8];
    s32 state;
    u8 pad0c[0x5C];
    DmeTime helloTimer;
} ConnectingSession;

extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 dme_timer_start(DmeTime *);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);
extern s32 rt_send_udp_hello();
extern s32 dme_write_le16(u8 *dst, u16 value);
extern s32 rt_commit_frame();
extern s32 rt_flush_outgoing(TransportPeer *);
extern s32 dme_ring_used(DmeRing *, u32 *);
extern s32 dme_ring_repack(DmeRing *, s32, u8 *);

/* rt_update_sender: Update a connection's active transport peer. Queue echoes, retry UDP hello
 * and flush aggregated frames when due. Return zero or the send or queue error. */
s32 rt_update_sender(TransportConnection *connection, TransportPeer *transportPeer) {
    ConnectingSession *session = (ConnectingSession *)connection;
    SendingPeer *peer = (SendingPeer *)transportPeer;
    u8 echo[16];
    u8 targetBytes[16];
    u32 elapsed;
    u32 used;
    s32 flush = 0;
    s32 retryQueue = 0;
    s32 type;
    u8 *data;
    u32 size;
    s32 result;

    {
        s32 echoByte = 0xA5; /* an s32 gives retail's positive constant */
        echo[0] = echoByte;
    }
    used = 0;
    elapsed = 0;
    if (session->state == 8) {
        if (peer->echoInterval) {
            dme_timer_elapsed(&peer->echoTimer, &elapsed);
            if (peer->echoInterval < elapsed) {
                result = rt_queue_frame(peer, 5, 0xFFFF, echo, 1, 0);
                if (result != 0) {
                    return result;
                }
                dme_timer_start(&peer->echoTimer);
                peer->outstandingEchoes++;
            }
        }
    } else if (session->state == 6 && peer->kind == 1) {
        dme_timer_elapsed(&session->helloTimer, &elapsed);
        if (elapsed > 200) {
            result = rt_send_udp_hello(session, peer);
            if (result != 0) {
                return result;
            }
        }
    }
    if (peer->flushPending && peer->flushTarget != 0xFFFF) {
        /* Type 15 flushes all clients. Type 16 names a single client. */
        if (peer->flushTarget == 0xFFFE) {
            type = 15;
            data = 0;
            size = 0;
        } else {
            type = 16;
            dme_write_le16(targetBytes, peer->flushTarget);
            data = targetBytes;
            size = 2;
        }
        result = rt_queue_frame(peer, type, 0xFFFF, data, size, 0);
        if (result != 0) {
            return result;
        }
    }
    dme_timer_elapsed(&peer->flushTimer, &elapsed);
    if (peer->flushPeriod < elapsed || peer->flushPeriod == 0 || peer->flushPending
        || session->state != 8) {
        flush = 1;
        if (rt_commit_frame(peer) == 8) {
            retryQueue = 1;
        } else {
            peer->flushPending = 0;
        }
    }
    dme_ring_used(&peer->outgoing, &used);
    if (!used) {
        return 0;
    }
    if (flush) {
        result = rt_flush_outgoing((TransportPeer *)peer);
        if (result != 0) {
            return result;
        }
        if (dme_ring_repack(&peer->outgoing, 0, 0) != 0) {
            return 21;
        }
    }
    if (retryQueue) {
        if (rt_commit_frame(peer) != 8) {
            peer->flushPending = 0;
        }
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl rt_update_sender\n"
    ".ent rt_update_sender\n"
    "rt_update_sender:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	addiu $2, $0, 0xA5\n"
    "	sd $17, 0x38($sp)\n"
    "	daddu $17, $5, $0\n"
    "	sd $19, 0x48($sp)\n"
    "	daddu $19, $4, $0\n"
    "	sd $20, 0x50($sp)\n"
    "	daddu $20, $0, $0\n"
    "	sd $21, 0x58($sp)\n"
    "	daddu $21, $0, $0\n"
    "	sd $16, 0x30($sp)\n"
    "	addiu $3, $0, 0x8\n"
    "	sd $18, 0x40($sp)\n"
    "	sd $31, 0x60($sp)\n"
    "	sb $2, 0x0($sp)\n"
    "	lw $4, 0x8($19)\n"
    "	sw $0, 0x24($sp)\n"
    "	bne $4, $3, .L0016BEC0\n"
    "	sw $0, 0x20($sp)\n"
    "	lw $2, 0x2C($17)\n"
    "	beqz $2, .L0016BF0C\n"
    "	addiu $16, $17, 0x30\n"
    "	addiu $5, $sp, 0x20\n"
    "	jal dme_timer_elapsed\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x2C($17)\n"
    "	lw $2, 0x20($sp)\n"
    "	sltu $3, $3, $2\n"
    "	beql $3, $0, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	daddu $4, $17, $0\n"
    "	addiu $5, $0, 0x5\n"
    "	ori $6, $0, 0xFFFF\n"
    "	daddu $7, $sp, $0\n"
    "	addiu $8, $0, 0x1\n"
    "	jal rt_queue_frame\n"
    "	daddu $9, $0, $0\n"
    "	bnel $2, $0, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    "	jal dme_timer_start\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x38($17)\n"
    "	addiu $3, $3, 0x1\n"
    "	b .L0016BF0C\n"
    "	sw $3, 0x38($17)\n"
    "	nop\n"
    ".L0016BEC0:\n"
    "	addiu $2, $0, 0x6\n"
    "	bnel $4, $2, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	lw $3, 0x0($17)\n"
    "	addiu $2, $0, 0x1\n"
    "	bnel $3, $2, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	addiu $4, $19, 0x68\n"
    "	jal dme_timer_elapsed\n"
    "	addiu $5, $sp, 0x20\n"
    "	lw $3, 0x20($sp)\n"
    "	sltiu $3, $3, 0xC9\n"
    "	bnel $3, $0, .L0016BF10\n"
    "	lw $2, 0x40($17)\n"
    "	daddu $4, $19, $0\n"
    "	jal rt_send_udp_hello\n"
    "	daddu $5, $17, $0\n"
    "	bnez $2, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    ".L0016BF0C:\n"
    "	lw $2, 0x40($17)\n"
    ".L0016BF10:\n"
    "	beqz $2, .L0016BF80\n"
    "	addiu $4, $17, 0x1C\n"
    "	lw $3, 0x44($17)\n"
    "	ori $2, $0, 0xFFFF\n"
    "	beq $3, $2, .L0016BF80\n"
    "	nop\n"
    "	ori $2, $0, 0xFFFE\n"
    "	bne $3, $2, .L0016BF48\n"
    "	addiu $16, $sp, 0x10\n"
    "	addiu $18, $0, 0xF\n"
    "	daddu $7, $0, $0\n"
    "	b .L0016BF60\n"
    "	daddu $8, $0, $0\n"
    "	nop\n"
    ".L0016BF48:\n"
    "	lhu $5, 0x44($17)\n"
    "	daddu $4, $16, $0\n"
    "	jal dme_write_le16\n"
    "	addiu $18, $0, 0x10\n"
    "	daddu $7, $16, $0\n"
    "	addiu $8, $0, 0x2\n"
    ".L0016BF60:\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $17, $0\n"
    "	ori $6, $0, 0xFFFF\n"
    "	jal rt_queue_frame\n"
    "	daddu $9, $0, $0\n"
    "	bnez $2, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    "	addiu $4, $17, 0x1C\n"
    ".L0016BF80:\n"
    "	jal dme_timer_elapsed\n"
    "	addiu $5, $sp, 0x20\n"
    "	lw $3, 0x3C($17)\n"
    "	lw $2, 0x20($sp)\n"
    "	sltu $2, $3, $2\n"
    "	bnez $2, .L0016BFBC\n"
    "	daddu $4, $17, $0\n"
    "	beqz $3, .L0016BFBC\n"
    "	nop\n"
    "	lw $2, 0x40($17)\n"
    "	bnez $2, .L0016BFBC\n"
    "	addiu $2, $0, 0x8\n"
    "	lw $3, 0x8($19)\n"
    "	beq $3, $2, .L0016BFD8\n"
    "	addiu $16, $17, 0x68\n"
    ".L0016BFBC:\n"
    "	jal rt_commit_frame\n"
    "	addiu $20, $0, 0x1\n"
    "	addiu $3, $0, 0x8\n"
    "	bnel $2, $3, .L0016BFD4\n"
    "	sw $0, 0x40($17)\n"
    "	addiu $21, $0, 0x1\n"
    ".L0016BFD4:\n"
    "	addiu $16, $17, 0x68\n"
    ".L0016BFD8:\n"
    "	addiu $5, $sp, 0x24\n"
    "	jal dme_ring_used\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x24($sp)\n"
    "	beqz $3, .L0016C040\n"
    "	daddu $2, $0, $0\n"
    "	beqz $20, .L0016C020\n"
    "	nop\n"
    "	jal rt_flush_outgoing\n"
    "	daddu $4, $17, $0\n"
    "	bnel $2, $0, .L0016C044\n"
    "	ld $16, 0x30($sp)\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal dme_ring_repack\n"
    "	daddu $6, $0, $0\n"
    "	bnez $2, .L0016C040\n"
    "	addiu $2, $0, 0x15\n"
    ".L0016C020:\n"
    "	beqz $21, .L0016C040\n"
    "	daddu $2, $0, $0\n"
    "	jal rt_commit_frame\n"
    "	daddu $4, $17, $0\n"
    "	addiu $3, $0, 0x8\n"
    "	bnel $2, $3, .L0016C03C\n"
    "	sw $0, 0x40($17)\n"
    ".L0016C03C:\n"
    "	daddu $2, $0, $0\n"
    ".L0016C040:\n"
    "	ld $16, 0x30($sp)\n"
    ".L0016C044:\n"
    "	ld $17, 0x38($sp)\n"
    "	ld $18, 0x40($sp)\n"
    "	ld $19, 0x48($sp)\n"
    "	ld $20, 0x50($sp)\n"
    "	ld $21, 0x58($sp)\n"
    "	ld $31, 0x60($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end rt_update_sender\n"
);
#endif
/* localdecomp:end rt_update_sender */

extern AddressState rt_address_discovery;
extern AddressOps *dme_socket_api_0016BAC8;
extern s32 rt_socket_status(s32);

/* localdecomp:start rt_drain_discovery */
/* rt_drain_discovery: Poll the active discovery socket until empty and invoke its callback with
 * each address and port. Return zero or a discovery error. */
s32 rt_drain_discovery(void) {
    s32 found;
    void *address;
    s32 port;
    s32 result;

    port = 0;
    found = 0;
    if (!rt_address_discovery.active) {
        return 5;
    }

    do {
        result = rt_socket_status(dme_socket_api_0016BAC8->receiveEvent(rt_address_discovery.handle, &found, &address, &port));
        if (result != 0) {
            return result;
        }
        if (found) {
            if (rt_address_discovery.callback)
                rt_address_discovery.callback(address, port);
        }
    } while (found);

    return 0;
}
/* localdecomp:end rt_drain_discovery */

/* A transport peer as 0016C110 builds it (0x2D8 bytes). */
typedef struct {
    u32 pad00[2];
    u32 id;
    u32 pad0c[15];
    u32 incomingSize;
    u32 outgoingSize;
    DmeRing incoming;
    DmeRing outgoing;
    u32 pad80[0x96];
} TransportPeerBuffers;

extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_ring_init(DmeRing *, u32, u8 *);
extern void rt_free_transport_peer(u8 *);

/* localdecomp:start rt_allocate_transport_peer */
/* rt_allocate_transport_peer: Create a peer for the connection ID with two ring buffers. The
 * incoming size argument sizes the outgoing ring and vice versa. Return the peer or null. */
TransportPeerBuffers *rt_allocate_transport_peer(u32 id, u32 incomingSize, u32 outgoingSize)
{
    TransportPeerBuffers *peer = 0;
    TransportPeerBuffers *allocated;

    while (1) {
        dme_heap_calloc(&peer, sizeof(TransportPeerBuffers));
        allocated = peer;
        if (allocated == 0) {
            break;
        }
        allocated->id = id;
        if (dme_ring_init(&allocated->outgoing, incomingSize, 0) != 0) {
            break;
        }
        allocated = peer;
        allocated->incomingSize = incomingSize;
        if (dme_ring_init(&allocated->incoming, outgoingSize, 0) != 0) {
            break;
        }
        peer->outgoingSize = outgoingSize;
        return peer;
    }
    rt_free_transport_peer(peer);
    return 0;
}
/* localdecomp:end rt_allocate_transport_peer */

extern s32 dme_heap_free(void *);
extern s32 dme_ring_destroy(DmeRing *);

/* localdecomp:start rt_free_transport_peer */
/* rt_free_transport_peer: Destroy the transport peer's two rings and release its allocation if
 * present. */
void rt_free_transport_peer(u8 *peer) {
    if (peer) {
        dme_ring_destroy((DmeRing *)(peer + 0x50));
        dme_ring_destroy((DmeRing *)(peer + 0x68));
        dme_heap_free(&peer);
    }
}
/* localdecomp:end rt_free_transport_peer */

/* The buffer pointer at 0x34 of a TransportConnection (inside its padding). */
typedef struct {
    u8 pad00[0x34];
    void *buffer;
} ConnectionPayload;

extern ClientApi *dme_client_api_0016C1F8;
extern void **rt_connections;
extern s32 dme_heap_free(void *);
extern void rt_close_connection(u32);
extern void rt_free_transport_peer(u8 *);
extern s32 rt_connection_slot_active(u32);
extern void *rt_connection_at(u32);
extern s32 rt_valid_peer_pointer(s32);

/* localdecomp:start rt_allocate_connection */
/* The key at 0x5C of a TransportConnection (inside its padding). */
typedef struct {
    u8 pad00[0x5C];
    s32 keyMode;
} ConnectionKeyMode;

/* The type and key words of a new transport peer. */
typedef struct {
    s32 type;
    u8 pad04[8];
    s32 keyMode;
} PeerKeyMode;

extern u32 rt_connection_slots;
extern s32 dme_heap_calloc(void *, unsigned long);
extern void *func_0011D380(void *, const void *, u32);
extern s32 rt_message_key_mode(void);
extern TransportPeerBuffers *rt_allocate_transport_peer(u32, u32, u32);
extern s32 rt_ensure_scratch(u32 size);

/* rt_allocate_connection: Reserve a connection ID for the mode and buffer sizes. Allocate a
 * stream and optional UDP peer and return zero or a setup error. */
s32 rt_allocate_connection(s32 *outId, u32 mode, u32 incomingSize, u32 outgoingSize)
{
    void **newTable = 0;
    TransportConnection *connection;
    TransportPeer *peer;
    u32 slot = 0;
    u32 newCount;
    s32 result;

    if (mode >= 2) {
        return 2;
    }
    if (incomingSize == 0) {
        return 2;
    }
    if (outgoingSize == 0) {
        return 2;
    }
    if (rt_connection_slots != 0) {
        for (slot = 0; slot < rt_connection_slots; slot++) {
            if (rt_connections[slot] == 0) {
                break;
            }
        }
    } else {
        slot = 0;
    }
    if (slot == rt_connection_slots) {
        /* Grow the connection table ten slots at a time. */
        newCount = slot + 10;
        newTable = 0;
        if (dme_heap_calloc(&newTable, newCount * 4) != 0) {
            return 8;
        }
        if (rt_connections != 0) {
            func_0011D380(newTable, rt_connections, rt_connection_slots * 4);
            dme_heap_free(&rt_connections);
        }
        rt_connection_slots = newCount;
        rt_connections = newTable;
    }
    if (dme_heap_calloc(&connection, 0x94) != 0) {
        return 8;
    }
    rt_connections[slot] = connection;
    connection->id = slot;
    connection->mode = mode;
    ((ConnectionKeyMode *)connection)->keyMode = rt_message_key_mode();
    connection->state = 0;
    if (mode == 1) {
        incomingSize >>= 1;
        outgoingSize >>= 1;
    }
    /* Each channel needs room for at least one 584-byte record. */
    if (incomingSize < 0x248) {
        incomingSize = 0x248;
    }
    if (outgoingSize < 0x248) {
        outgoingSize = 0x248;
    }
    if (mode < 2) {
        peer = rt_allocate_transport_peer(slot, incomingSize, outgoingSize);
        if (peer == 0) {
            return 8;
        }
        ((PeerKeyMode *)peer)->type = 0;
        ((PeerKeyMode *)peer)->keyMode = ((ConnectionKeyMode *)connection)->keyMode;
        connection->peers[0] = peer;
    }
    if (mode == 1) {
        peer = rt_allocate_transport_peer(slot, incomingSize, outgoingSize);
        if (peer == 0) {
            return 8;
        }
        ((PeerKeyMode *)peer)->type = mode;
        ((PeerKeyMode *)peer)->keyMode = ((ConnectionKeyMode *)connection)->keyMode;
        connection->peers[1] = peer;
    }
    result = rt_ensure_scratch(incomingSize);
    if (result != 0) {
        return result;
    }
    result = rt_ensure_scratch(outgoingSize);
    if (result != 0) {
        return result;
    }
    *outId = slot;
    connection->state = 1;
    return 0;
}
/* localdecomp:end rt_allocate_connection */
/* localdecomp:start rt_free_connection */
/* rt_free_connection: Close the connection ID if live and release its two peers, copied
 * payload, table entry and client key records. */
void rt_free_connection(s32 id)
{
    TransportConnection *connection;
    u32 index;

    connection = rt_connection_at(id);
    if (connection == 0) {
        return;
    }
    if (rt_connection_slot_active(id)) {
        rt_close_connection(id);
    }
    for (index = 0; index < 2; index++) {
        rt_free_transport_peer(connection->peers[index]);
    }
    dme_heap_free(&((ConnectionPayload *)connection)->buffer);
    dme_heap_free(&rt_connections[id]);
    if (dme_client_api_0016C1F8 != 0) {
        dme_client_api_0016C1F8->stopFirst(id & 0x7FFFFFFF);
    }
}
/* localdecomp:end rt_free_connection */
/* localdecomp:start rt_connection_is_live */
/* rt_connection_is_live: Return one when the connection has started and its session and peers
 * have valid addresses and matching IDs. Return zero otherwise. */
s32 rt_connection_is_live(TransportConnection *connection)
{
    u32 index;
    TransportPeer *peer;

    if (connection == 0) {
        return 0;
    }
    if ((u32)connection->state < 2) {
        return 0;
    }
    if (!rt_valid_peer_pointer((s32)connection->session)) {
        return 0;
    }
    for (index = 0; index < 2; index++) {
        peer = connection->peers[index];
        if (peer != 0) {
            if (connection->id != peer->id) {
                return 0;
            }
            if (!rt_valid_peer_pointer((s32)peer)) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end rt_connection_is_live */

extern void **rt_connections;
extern u32 rt_connection_slots;
extern s32 rt_connection_is_live(TransportConnection *);

/* localdecomp:start rt_connection_slot_active */
/* rt_connection_slot_active: Return one for a live connection at the table index or zero if
 * missing, out of range or inactive. */
s32 rt_connection_slot_active(u32 index) {
    if (!rt_connections) {
        return 0;
    }
    if (index >= rt_connection_slots) {
        return 0;
    }
    return rt_connection_is_live(rt_connections[index]);
}
/* localdecomp:end rt_connection_slot_active */

extern void **rt_connections;
extern u32 rt_connection_slots;

/* localdecomp:start rt_connection_at */
/* rt_connection_at: Return the connection pointer in the given table slot or null for a missing
 * table or invalid slot. */
void *rt_connection_at(u32 slot) {
    if (!rt_connections) {
        return 0;
    }
    if (slot >= rt_connection_slots) {
        return 0;
    }
    return rt_connections[slot];
}
/* localdecomp:end rt_connection_at */

extern void *rt_connection_at(u32);
extern s32 rt_connection_is_live(TransportConnection *);

/* localdecomp:start rt_live_connection */
/* rt_live_connection: Return the connection in the requested slot if it passes the live check,
 * otherwise null. */
void * rt_live_connection(u32 slot) {
    void *connection = rt_connection_at(slot);

    return rt_connection_is_live(connection) ? connection : 0;
}
/* localdecomp:end rt_live_connection */

/* localdecomp:start rt_valid_peer_pointer */
/* rt_valid_peer_pointer: Return zero for a null peer address or the two sentinel values -80 and
 * -104. Return one otherwise. */
s32 rt_valid_peer_pointer(s32 address) {
    if (!address) {
        return 0;
    }
    if (address == -80) {
        return 0;
    }
    return address != -104;
}
/* localdecomp:end rt_valid_peer_pointer */
