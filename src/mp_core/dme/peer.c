#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_peer_send(DmeService *svc, s32 target, u8 flags, const void *data, u32 size);
extern s32 dme_peer_set_player_id();
extern s32 dme_peer_send_address();
extern s32 dme_peer_get_capacity();
extern s32 dme_peer_set_capacity();
extern void dme_peer_dispatch_event();
/* --- end of declarations from other files --- */

/* The word at 0x1A4 of a DmeService (inside its padding): this player's id. */
typedef struct {
    u8 pad000[0x1A4];
    u32 playerId;
} DmeServiceId;

typedef struct {
    u32 magic;
    u32 type;
    u32 playerId;
} DmePlayerIdMessage;

/* A DmePeerRef's link flags (0x1C and 0x20, inside its padding). */
typedef struct {
    u8 pad00[0x1C];
    s32 linked;
    s32 shared;
} DmePeerLink;

/* Whether a DmeService may broadcast through its endpoint (0x1A8, inside its
 * padding). */
typedef struct {
    u8 pad000[0x1A8];
    s32 broadcast;
} DmeServiceBroadcast;

extern s32 dme_endpoint_broadcast(DmeEndpointState *ctx, u8 flags, const void *data, u32 size);
extern s32 dme_peer_send_route(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);

/* localdecomp:start dme_peer_send */
/* dme_peer_send: Send the given data, size and flags to one peer index or to all connected
 * peers for target -1. Return the send status. */
s32 dme_peer_send(DmeService *service, s32 target, u8 flags, const void *data, u32 size)
{
    DmePeerRef *peer;
    u32 index;
    s32 result = 0;
    s32 broadcast = 0;

    if (service == 0) {
        return 2;
    }
    if (target == -1) {
        peer = service->entries;
        for (index = 0; index < service->count; index++, peer++) {
            if (((DmePeerLink *)peer)->linked == 0) {
                continue;
            }
            /* Shared routes can use one queued broadcast unless flag 4 requests reliable delivery. */
            if (((DmePeerLink *)peer)->shared != 0 && !(flags & 4) &&
                ((DmeServiceBroadcast *)service)->broadcast != 0) {
                broadcast = 1;
                continue;
            }
            if (peer->type == 3 || peer->type == 4) {
                result = dme_peer_send_route(service, peer, flags, (s32)data, size);
            }
            if (result != 0 && result != 6) {
                return result;
            }
        }
        if (broadcast) {
            result = dme_endpoint_broadcast(service->context, flags, data, size);
            if (result != 0) {
                return 7;
            }
        }
    } else {
        if ((u32)target >= service->count) {
            return 8;
        }
        peer = &service->entries[target];
        if (peer->type == 3 || peer->type == 4) {
            result = dme_peer_send_route(service, peer, flags, (s32)data, size);
        }
    }
    return result;
}
/* localdecomp:end dme_peer_send */
/* localdecomp:start dme_peer_set_player_id */
/* dme_peer_set_player_id: Save the service's player ID and send it to connected peers in a type
 * 2 message. Return zero or the first error other than a missing route. */
s32 dme_peer_set_player_id(DmeService *service, u32 playerId)
{
    DmePlayerIdMessage message;
    DmePeerRef *peer;
    u32 index;
    s32 result = 0;

    message.magic = 0xEFF0CDAB;
    message.type = 2;
    message.playerId = playerId;
    if (service == 0) {
        return 2;
    }
    ((DmeServiceId *)service)->playerId = playerId;
    peer = service->entries;
    for (index = 0; index < service->count; index++, peer++) {
        if (peer->type == 3 || peer->type == 4) {
            result = dme_peer_send_route(service, peer, 7, (s32)&message, sizeof(message));
        }
        if (result != 0 && result != 6) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end dme_peer_set_player_id */

extern s32 dme_endpoint_send_to(void *, u32);

/* localdecomp:start dme_peer_send_address */
/* dme_peer_send_address: Forward the destination address through the service's direct send
 * slot. Return 2 for a null service, 7 for a send failure or zero. */
s32 dme_peer_send_address(void **service, u32 address) {
    if (!service) {
        return 2;
    }
    return dme_endpoint_send_to(service[96], address) ? 7 : 0;
}
/* localdecomp:end dme_peer_send_address */

/* localdecomp:start dme_peer_get_capacity */
/* dme_peer_get_capacity: Write the service's current peer limit. Return zero on success or 2
 * for a missing argument. */
s32 dme_peer_get_capacity(u32 *service, u32 *limit) {
    if (!limit) {
        return 2;
    }
    *limit = 0;
    if (!service) {
        return 2;
    }
    *limit = service[98];
    return 0;
}
/* localdecomp:end dme_peer_get_capacity */

/* localdecomp:start dme_peer_set_capacity */
/* dme_peer_set_capacity: Set the service's peer limit within the 256 allocated slots. Return
 * zero on success or 2 for an invalid limit or service. */
s32 dme_peer_set_capacity(u32 *service, u32 limit) {
    if (!service) {
        return 2;
    }
    if (limit > 256) {
        return 2;
    }
    service[98] = limit;
    return 0;
}
/* localdecomp:end dme_peer_set_capacity */

typedef void (*DmeEventHandler)(DmeService *, DmeRemote *, s32);

extern void dme_peer_mark_readable(DmeService *ctx, DmeRemote *peer);
extern void dme_peer_mark_active(DmeService *ctx, DmeRemote *item);
extern void dme_peer_on_request(DmeService *, DmeRemote *, s32);
extern void dme_peer_ignore_event(void);
extern void dme_peer_on_connect(DmeService *, DmeRemote *, s32);
extern void dme_peer_on_resolution(DmeService *ctx, s32 unused, s32 status);
extern void dme_peer_on_route_loss(DmeService *ctx, DmeRemote *peer, s32 arg);
extern void dme_peer_on_disconnect(DmeService *service, DmeRemote *remote, s32 value);

/* localdecomp:start dme_peer_dispatch_event */
/* dme_peer_dispatch_event: Route a transport event, remote and detail word to the service
 * handler. The first callback argument is unused. Ignore unrecognized events. */
void dme_peer_dispatch_event(void *unused, DmeRemote *remote, u32 event, s32 detail, DmeService *service)
{
    DmeEventHandler handler = 0;

    switch (event) {
    case 0:
        handler = (DmeEventHandler)dme_peer_mark_readable;
        break;
    case 1:
        handler = (DmeEventHandler)dme_peer_mark_active;
        break;
    case 2:
        handler = dme_peer_on_request;
        break;
    case 3:
        handler = (DmeEventHandler)dme_peer_ignore_event;
        break;
    case 4:
        handler = dme_peer_on_connect;
        break;
    case 5:
        handler = (DmeEventHandler)dme_peer_on_resolution;
        break;
    /* Events 6 through 8 all retire a route before dropping the whole peer. */
    case 6:
    case 7:
    case 8:
        handler = dme_peer_on_route_loss;
        break;
    case 9:
        handler = dme_peer_on_disconnect;
        break;
    }
    if (handler != 0) {
        handler(service, remote, detail);
    }
}
/* localdecomp:end dme_peer_dispatch_event */

extern s32 dme_peer_find_remote(DmeService *, DmeRemote *);
extern void dme_endpoint_close_remote(DmeEndpointState *, DmeRemote *);

/* localdecomp:start dme_peer_mark_readable */
/* dme_peer_mark_readable: Flag data waiting on the remote's peer or the service's unassociated
 * queue for a null remote. Close unknown routes. */
void dme_peer_mark_readable(DmeService *service, DmeRemote *remote) {
    s32 index;

    if (remote == 0) {
        service->active = 1;
        return;
    }

    index = dme_peer_find_remote(service, remote);
    if (index == -2) {
        dme_endpoint_close_remote(service->context, remote);
        return;
    }

    service->entries[index].ready = 1;
}
/* localdecomp:end dme_peer_mark_readable */

extern s32 dme_peer_find_remote(DmeService *, DmeRemote *);
extern void dme_endpoint_close_remote(DmeEndpointState *, DmeRemote *);

/* localdecomp:start dme_peer_mark_active */
/* dme_peer_mark_active: Mark the remote's service entry active on event 1. Release a remote
 * that has no peer slot. */
void dme_peer_mark_active(DmeService *service, DmeRemote *remote) {
    s32 index = dme_peer_find_remote(service, remote);

    if (index == -2) {
        dme_endpoint_close_remote(service->context, remote);
        return;
    }

    service->entries[index].active = 1;
}
/* localdecomp:end dme_peer_mark_active */

/* localdecomp:start dme_peer_on_request */
/* DmeHandshakeApi (structs/mp_dme_item.h) with the key maker at 0x54. */
typedef struct {
    u8 pad00[0x2C];
    void (*setKey)(s32 handle, s32 slot, u8 *key);
    u8 pad30[0x54 - 0x30];
    void (*makeKey)(u8 *key);
} PeerAdmissionKeys;

extern PeerAdmissionKeys *dme_client_api;
extern void dme_peer_local_state(DmeService *, s32 *, s32 *);
extern s32 dme_peer_take_slot(DmeService *ctx);
extern void dme_remote_set_peer_index();
extern s32 dme_endpoint_accept(DmeEndpointState *ctx, DmeRemote *conn);
extern s32 dme_endpoint_reject(DmeEndpointState *, DmeRemote *);
extern s32 dme_timer_elapsed(DmeTime *timer, u32 *elapsed);
extern s32 dme_timer_start(DmeTime *timer);

/* dme_peer_on_request: Handle a new remote on this service. A host (type 7) accepts it with a
 * fresh key if a slot is free. Other peers hold up to 32 requests for a matching hello for up
 * to 30 seconds. Refuse excess requests. Event detail is unused. */
void dme_peer_on_request(DmeService *service, DmeRemote *remote, s32 unused) {
    u8 key[0x40];
    s32 localType = 0;
    s32 localIndex = -2;
    u32 elapsed;
    DmeSlot *slot;
    DmePeerRef *ref;
    u32 slotIndex;
    u32 freeSlot;
    s32 peerIndex;

    dme_peer_local_state(service, &localType, &localIndex);
    if (localType == 7) {
        peerIndex = dme_peer_take_slot(service);
        if (peerIndex != -2) {
            ref = &service->entries[peerIndex];
            ref->type = 2;
            ref->first = remote;
            ref->second = 0;
            dme_remote_set_peer_index(remote, peerIndex);
            if (dme_client_api != 0) {
                dme_client_api->makeKey(key);
                dme_client_api->setKey(-1, peerIndex, key);
            }
            dme_endpoint_accept(service->context, remote);
        } else {
            dme_endpoint_reject(service->context, remote);
        }
        return;
    }
    freeSlot = 32;
    for (slotIndex = 0, slot = service->slots; slotIndex < 32; slotIndex++, slot++) {
        if (slot->handle == remote) {
            dme_timer_elapsed(&slot->timer, &elapsed);
            /* Allow 30 seconds for the host to introduce this remote. */
            if (elapsed <= 30000)
                return;
            dme_endpoint_reject(service->context, remote);
            slot->handle = 0;
            return;
        }
        if (slot->handle == 0 && freeSlot == 32)
            freeSlot = slotIndex;
    }
    if (freeSlot != 32) {
        service->slots[freeSlot].handle = remote;
        dme_timer_start(&service->slots[freeSlot].timer);
    } else {
        dme_endpoint_reject(service->context, remote);
    }
}
/* localdecomp:end dme_peer_on_request */

/* localdecomp:start dme_peer_ignore_event */
/* dme_peer_ignore_event: Leave transport event 3 unhandled. The service installs this empty
 * callback in its event switch. */
void dme_peer_ignore_event(void) {
}
/* localdecomp:end dme_peer_ignore_event */

/* localdecomp:start dme_peer_on_connect */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 5 diffs: only the entry test of the loop over the peers: retail compares
 * func_00164808's result (known 0) against count with `sltu`, this C tests `beqz count` (seeding i
 * from the result, a do-while with a guard and other loop forms give 5-15). Retail's instructions,
 * with symbol names. */
#if 0 /* C version (5 diffs) */

extern void dme_peer_local_state(DmeService *, s32 *, s32 *);
extern s32 dme_timer_start(DmeTime *timer);

/* The hello func_00164808 builds (DmeHelloMessage in 164808.c); `last` marks the final one
   sent to a new peer. */
typedef struct {
    u32 magic;
    u32 type;
    u32 address[2];
    u16 port[2];
    s16 peer;
    u8 local;
    u8 last;
    u8 data[0x40];
} PeerIntroduction;

extern s32 dme_peer_find_remote(DmeService *, DmeRemote *);
extern void dme_endpoint_close_remote(DmeEndpointState *, DmeRemote *);
extern s32 dme_peer_build_hello(); /* DmeHelloMessage * in 164808.c; unprototyped so the two struct names do not conflict */
extern s32 dme_peer_send_player_id(DmeService *svc, u32 index);
extern s32 dme_peer_send_route(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);

/* dme_peer_on_connect: Enable the connected remote's route in the service. A newly added peer
 * moves from type 2 to 3 and the host exchanges introductions. An outgoing connection moves
 * from type 1 to 4. Event detail is unused. */
void dme_peer_on_connect(DmeService *service, DmeRemote *remote, s32 unused) {
    PeerIntroduction hello;
    PeerIntroduction otherHello;
    s32 localType = 0;
    s32 localIndex = -2;
    s32 peerIndex;
    DmePeerRef *ref;
    DmePeerRef *entry;
    u32 index;

    dme_peer_local_state(service, &localType, &localIndex);
    peerIndex = dme_peer_find_remote(service, remote);
    if (peerIndex == -2) {
        dme_endpoint_close_remote(service->context, remote);
        return;
    }
    ref = &service->entries[peerIndex];
    if (ref->first == remote) {
        ref->primaryEnabled = 1;
        dme_timer_start(&service->pendingTimer);
        service->pending = 0;
    } else if (ref->second == remote) {
        ref->secondaryEnabled = 1;
        dme_timer_start(&service->pendingTimer);
        service->pending = 0;
    }
    if (ref->type == 2) {
        ref->type = 3;
        if (localType == 7) {
            if (localIndex) {
                if (dme_peer_build_hello(service, localIndex, &hello)) {
                    return;
                }
                if (dme_peer_send_route(service, ref, 7, (s32)&hello, sizeof(hello))) {
                    return;
                }
            }
            if (dme_peer_build_hello(service, peerIndex, &hello)) {
                return;
            }
            for (index = 0, entry = service->entries; index < service->count; index++, entry++) {
                if (entry->type == 3 && index != peerIndex && index != localIndex) {
                    dme_peer_build_hello(service, index, &otherHello);
                    if (dme_peer_send_route(service, ref, 7, (s32)&otherHello, sizeof(otherHello))) {
                        return;
                    }
                    if (dme_peer_send_route(service, entry, 7, (s32)&hello, sizeof(hello))) {
                        return;
                    }
                }
            }
            /* The last introduction tells the joining client which slot is its own. */
            hello.last = 1;
            if (dme_peer_send_route(service, ref, 7, (s32)&hello, sizeof(hello))) {
                return;
            }
        }
    } else if (ref->type == 1) {
        ref->type = 4;
    } else {
        return;
    }
    dme_peer_send_player_id(service, peerIndex);
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_peer_on_connect\n"
    ".ent dme_peer_on_connect\n"
    "dme_peer_on_connect:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x110\n"
    "	sd $16, 0xD0($sp)\n"
    "	addiu $16, $0, -0x2\n"
    "	sd $17, 0xD8($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $18, 0xE0($sp)\n"
    "	daddu $18, $5, $0\n"
    "	addiu $6, $sp, 0xC4\n"
    "	addiu $5, $sp, 0xC0\n"
    "	sd $20, 0xF0($sp)\n"
    "	sd $19, 0xE8($sp)\n"
    "	sd $21, 0xF8($sp)\n"
    "	sd $22, 0x100($sp)\n"
    "	sd $31, 0x108($sp)\n"
    "	sw $0, 0xC0($sp)\n"
    "	jal dme_peer_local_state\n"
    "	sw $16, 0xC4($sp)\n"
    "	daddu $4, $17, $0\n"
    "	jal dme_peer_find_remote\n"
    "	daddu $5, $18, $0\n"
    "	daddu $20, $2, $0\n"
    "	bnel $20, $16, .L00164220\n"
    "	sll $2, $20, 1\n"
    "	lw $4, 0x180($17)\n"
    "	jal dme_endpoint_close_remote\n"
    "	daddu $5, $18, $0\n"
    "	b .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    ".L00164220:\n"
    "	lw $4, 0x184($17)\n"
    "	addu $2, $2, $20\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $20\n"
    "	sll $2, $2, 2\n"
    "	addu $19, $4, $2\n"
    "	lw $3, 0x4($19)\n"
    "	bnel $3, $18, .L00164258\n"
    "	lw $2, 0x8($19)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $4, $17, 0x198\n"
    "	b .L0016426C\n"
    "	sw $2, 0xC($19)\n"
    "	nop\n"
    ".L00164258:\n"
    "	bnel $2, $18, .L0016427C\n"
    "	lw $3, 0x0($19)\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $4, $17, 0x198\n"
    "	sw $2, 0x10($19)\n"
    ".L0016426C:\n"
    "	jal dme_timer_start\n"
    "	nop\n"
    "	sw $0, 0x194($17)\n"
    "	lw $3, 0x0($19)\n"
    ".L0016427C:\n"
    "	addiu $2, $0, 0x2\n"
    "	bne $3, $2, .L001643C0\n"
    "	addiu $2, $0, 0x1\n"
    "	addiu $2, $0, 0x3\n"
    "	addiu $4, $0, 0x7\n"
    "	sw $2, 0x0($19)\n"
    "	lw $3, 0xC0($sp)\n"
    "	bne $3, $4, .L001643D4\n"
    "	daddu $4, $17, $0\n"
    "	lw $5, 0xC4($sp)\n"
    "	beql $5, $0, .L001642E4\n"
    "	daddu $5, $20, $0\n"
    "	jal dme_peer_build_hello\n"
    "	daddu $6, $sp, $0\n"
    "	bnez $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $19, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $sp, $0\n"
    "	jal dme_peer_send_route\n"
    "	addiu $8, $0, 0x58\n"
    "	bnez $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $20, $0\n"
    ".L001642E4:\n"
    "	jal dme_peer_build_hello\n"
    "	daddu $6, $sp, $0\n"
    "	bnez $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	lw $3, 0x188($17)\n"
    "	daddu $18, $0, $0\n"
    "	sltu $2, $2, $3\n"
    "	beqz $2, .L0016438C\n"
    "	lw $16, 0x184($17)\n"
    "	addiu $22, $0, 0x3\n"
    "	addiu $21, $sp, 0x60\n"
    ".L00164310:\n"
    "	lw $2, 0x0($16)\n"
    "	bnel $2, $22, .L00164380\n"
    "	addiu $18, $18, 0x1\n"
    "	beq $18, $20, .L0016437C\n"
    "	lw $2, 0xC4($sp)\n"
    "	beq $18, $2, .L0016437C\n"
    "	daddu $5, $18, $0\n"
    "	daddu $6, $21, $0\n"
    "	jal dme_peer_build_hello\n"
    "	daddu $4, $17, $0\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $19, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $21, $0\n"
    "	jal dme_peer_send_route\n"
    "	addiu $8, $0, 0x58\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $16, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $sp, $0\n"
    "	bnez $2, .L001643DC\n"
    "	addiu $8, $0, 0x58\n"
    "	jal dme_peer_send_route\n"
    "	nop\n"
    "	bnel $2, $0, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	lw $3, 0x188($17)\n"
    ".L0016437C:\n"
    "	addiu $18, $18, 0x1\n"
    ".L00164380:\n"
    "	sltu $2, $18, $3\n"
    "	bnez $2, .L00164310\n"
    "	addiu $16, $16, 0x34\n"
    ".L0016438C:\n"
    "	addiu $2, $0, 0x1\n"
    "	daddu $5, $19, $0\n"
    "	daddu $4, $17, $0\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $7, $sp, $0\n"
    "	addiu $8, $0, 0x58\n"
    "	jal dme_peer_send_route\n"
    "	sb $2, 0x17($sp)\n"
    "	beqz $2, .L001643D0\n"
    "	ld $16, 0xD0($sp)\n"
    "	b .L001643E4\n"
    "	ld $17, 0xD8($sp)\n"
    "	nop\n"
    ".L001643C0:\n"
    "	bne $3, $2, .L001643E0\n"
    "	ld $16, 0xD0($sp)\n"
    "	addiu $2, $0, 0x4\n"
    "	sw $2, 0x0($19)\n"
    ".L001643D0:\n"
    "	daddu $4, $17, $0\n"
    ".L001643D4:\n"
    "	jal dme_peer_send_player_id\n"
    "	daddu $5, $20, $0\n"
    ".L001643DC:\n"
    "	ld $16, 0xD0($sp)\n"
    ".L001643E0:\n"
    "	ld $17, 0xD8($sp)\n"
    ".L001643E4:\n"
    "	ld $18, 0xE0($sp)\n"
    "	ld $19, 0xE8($sp)\n"
    "	ld $20, 0xF0($sp)\n"
    "	ld $21, 0xF8($sp)\n"
    "	ld $22, 0x100($sp)\n"
    "	ld $31, 0x108($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x110\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_peer_on_connect\n"
);
#endif
/* localdecomp:end dme_peer_on_connect */

extern s32 dme_endpoint_public_address(DmeEndpointState *, u32 *, s32 *);

/* localdecomp:start dme_peer_on_resolution */
/* dme_peer_on_resolution: Report the discovered address and port to the service callback on
 * successful status, or error 5 on failure. The remote argument is unused. */
void dme_peer_on_resolution(DmeService *service, s32 unused, s32 status) {
    u32 address = 0;
    s32 port = 0;

    if (status == 0) {
        if (dme_endpoint_public_address(service->context, &address, &port) == 0) {
            service->callback((void *)address, port, 0);
        }
    } else {
        service->callback(0, 0, 5);
    }
}
/* localdecomp:end dme_peer_on_resolution */

extern s32 dme_endpoint_remote_address(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern s32 dme_peer_find_remote(DmeService *, DmeRemote *);
extern void dme_endpoint_close_remote(DmeEndpointState *, DmeRemote *);
extern s32 dme_peer_remove(DmeService *, DmeRemote *, s32);

/* localdecomp:start dme_peer_on_route_loss */
/* dme_peer_on_route_loss: Cache the lost remote's address in the service. Retire only that
 * route if another remains, otherwise forward the disconnect reason. */
void dme_peer_on_route_loss(DmeService *service, DmeRemote *remote, s32 reason) {
    u32 address;
    u32 port;
    s32 index;

    if (dme_endpoint_remote_address(service->context, remote, &address, &port) == 0) {
        index = dme_peer_find_remote(service, remote);
        if (index == -2) {
            dme_endpoint_close_remote(service->context, remote);
        } else if (remote == service->entries[index].first) {
            service->entries[index].valueA = address;
            service->entries[index].valueB = port;
            if (service->entries[index].second == 0) {
                dme_peer_remove(service, remote, reason);
            } else {
                dme_endpoint_close_remote(service->context, remote);
                service->entries[index].first = 0;
            }
        } else if (remote == service->entries[index].second) {
            service->entries[index].valueA = address;
            service->entries[index].valueB = port;
            if (service->entries[index].first == 0) {
                dme_peer_remove(service, remote, reason);
            } else {
                dme_endpoint_close_remote(service->context, remote);
                service->entries[index].second = 0;
            }
        }
    }
}
/* localdecomp:end dme_peer_on_route_loss */
