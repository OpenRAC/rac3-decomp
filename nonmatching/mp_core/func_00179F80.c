/* Near miss of func_00179F80 (src/mp_core/1799C8.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 544 diff (tools/check.py --target mp_core), with the same instructions in the same
   order but other registers almost everywhere.
   What differs: the original hoists the constant 2 of the first loop's state test into
   $fp. That leaves no saved register for the forwarding flag, which lives in $t0 and is
   kept across func_00177100 with sq/lq in a 16-byte slot at 0x70 (frame 0xD0). Here the
   constant stays in the loop, the flag gets a saved register, the frame is 0xC0 and the
   registers of the whole function shift. loop.c moves the constant only when the loop is
   a few insns shorter (dropping the time/status stores does it), so the original loop must
   be written a little more compactly. A continue chain, nested ifs, an else-if, a while
   loop, index expressions, a separate pointer and both store orders all give 544.
   It handles the room messages of a channel: it counts a forwarded message (3), forwards
   types 3, 5, 6, 9, 10, 15 and 16 to the other active members when the room is open, and
   refreshes the sender's entry. Then per type: version and channel answers (1, 2), echo
   (3), latency smoothing (4), joins and the pending join (5), new or renamed rooms (6,
   11), room descriptions (7), member slots and their eviction (8, 12, 14), room changes
   (9, 15), leaving (10), departures (16), the two flag bits (17) and the owner list (18). */
#include "common.h"
#include "structs/mp_dme_item.h"

typedef struct {
    u8 type;
    u8 channel;
    u16 length;
    u16 id;
    u16 sequence;
} ChannelHeader;

extern u32 func_0017C370(void);
extern s32 func_00177100(void *arg0, void *arg1, s32 initial, LobbyNode *entry);
extern LobbyNode *func_001773A0(void **session, u32 id);
extern u32 func_00175F58(const u32 *state);

/* The payload after the 8-byte header, as the room messages read it. */
typedef union {
    u32 count;
    struct {
        u16 channel;
        u16 target;
        u16 value;
        u16 pad06;
        char name[0x40];
    } room;
    struct {
        u32 flags;
        s32 time;
    } word;
    struct {
        u32 first;
        u32 second;
        u32 address;
    } pending;
} RoomMessage_179F80;

/* The room description sent back for message 7. */
typedef struct {
    u16 size;
    u16 type;
    u16 id;
    u16 owner;
    char name[0x3C];
} RoomInfo_179F80;

extern u32 func_00177CB0(const u32 *);
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00176F48(PeerState *, u32, const void *, const void *, u32);
extern void func_0017B450(LobbyNode *, s32);
extern void func_0017AE08(PeerRoom *, LobbyNode *);
extern void *func_00177330(s32 *, s32);
extern void *func_001772F0(void **, void *, u32);
extern s32 func_00179570(PeerRoom *room);
extern void func_00178E30(PeerState *, LobbyRequest *, u32, u32);
extern u32 func_00178DB0(void);
extern void func_00178E10(u32 *);
extern void func_0017B1E8(PeerRoom *);
extern void func_0017B0F8(ChannelOwner *, u32);
extern s32 func_0017AC70(PeerRoom *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_0017AB18(PeerRoom *room, u32 target, s32 force);
extern void func_00178228(PeerState *ctx, u32 id);
extern void func_0017AF38(PeerRoom *, s32);
extern void func_0017BDD8(u32, void *);
extern void func_0017C058(u32, void *);
extern void func_00177F18(PeerState *, u32);
extern void func_0017B158(ChannelOwner *list, s32 id, s32 key);

s32 func_00179F80(PeerRoom *room, ChannelHeader *header, LobbyNode *peer, u8 *data, s32 size) {
    u8 msg[16];
    RoomInfo_179F80 info;
    u16 version;
    u16 channel;
    RoomMessage_179F80 *body;
    LobbyRequest *request;
    LobbyNode *node;
    PeerRoom *other;
    s32 forward;
    s32 result;
    s32 now;
    s32 i;
    u32 id;
    u32 bits;

    body = (RoomMessage_179F80 *)(data + 8);
    now = func_0017C370();
    forward = 0;
    result = 0;
    if (room->id != 0 && room->enabled != 0) {
        switch (header->type) {
        case 3:
            body->count++;
            forward = 1;
            break;
        case 0:
        case 1:
        case 2:
        case 4:
        case 7:
            forward = 0;
            break;
        case 5:
        case 6:
        case 9:
        case 10:
        case 15:
        case 16:
            forward = 1;
            break;
        }
    }
    for (i = 0; i < room->count; i++) {
        LobbyRequest *entry = &room->entries[i];

        if (entry->flags != 2) {
            continue;
        }
        if (entry->id == peer->payload.params.id) {
            entry->time = now;
            entry->status = 0;
            continue;
        }
        if (entry->id == header->id) {
            continue;
        }
        if (forward) {
            func_00177100(room->transport, data, size, entry->entry);
        }
    }
    switch (header->type) {
    case 0:
        break;
    case 1:
        version = func_00177CB0((u32 *)room->transport);
        func_001794F0(room, msg, 2, 2);
        func_00176F48(room->transport, peer->payload.params.id, msg, &version, 2);
    case 2:
        if (peer->payload.params.field10 != body->room.channel) {
            func_0017B450(peer, body->room.channel);
        }
        break;
    case 3:
        func_001794F0(room, msg, 4, 8);
        func_00176F48(room->transport, header->id, msg, body, 8);
        break;
    case 4:
        peer->payload.params.reserved -= (s32)(peer->payload.params.reserved + body->word.time - now) >> 3;
        break;
    case 15:
        result = func_0017AB18(room, header->id, 0);
        break;
    case 5:
        node = func_001773A0((void **)room->transport, header->id);
        if (node->payload.params.field10 != body->room.target) {
            func_0017B450(node, body->room.target);
        }
        if (room->id == 0) {
            func_0017AE08(room, node);
            if (body->room.target != 0) {
                other = func_00177330((s32 *)room->transport, body->room.target);
                if (other == 0) {
                    other = func_001772F0((void **)room->transport, (void *)(u32)body->room.target, 3);
                    channel = body->room.target;
                    func_001794F0(other, msg, 7, 2);
                    func_00176F48(other->transport, header->id, msg, &channel, 2);
                }
                func_0017AE08(other, node);
            }
        }
        for (i = 0; i < room->count; i++) {
            if (room->entries[i].flags == 2 && room->entries[i].id == header->id) {
                break;
            }
        }
        if (i < room->count) {
            break;
        }
        for (i = 0; i < room->count; i++) {
            request = &room->entries[i];
            if (request->flags == 0 || request->id == header->id) {
                break;
            }
        }
        if (i >= room->count) {
            if (room->enabled != 0) {
                break;
            }
            func_00179570(room);
            request = &room->entries[i];
        }
        if (body->room.value != 0) {
            func_00178E30(room->transport, request, 1, header->id);
            func_001794F0(room, msg, 8, 0);
            func_00176F48(room->transport, header->id, msg, 0, 0);
        } else {
            room->pendingTime = now;
            __builtin_memcpy(&room->pending, &body->pending, sizeof(room->pending));
        }
        break;
    case 8:
        request = 0;
        for (i = 0; i < room->count; i++) {
            request = &room->entries[i];
            if (request->flags != 2 || request->id == header->id) {
                break;
            }
        }
        if (i >= room->count && room->enabled == 0) {
            func_00179570(room);
            request = &room->entries[i];
        }
        if (i >= room->count) {
            request = &room->entries[(s32)func_00178DB0() % room->count];
            id = request->id;
            func_001794F0(room, msg, 14, 0);
            func_00176F48(room->transport, id, msg, 0, 0);
            func_00178E10((u32 *)request);
            if (room->enabled != 0) {
                func_0017B1E8(room);
                func_0017B0F8((ChannelOwner *)room, id);
            }
        }
        func_00178E30(room->transport, request, 2, header->id);
        func_001794F0(room, msg, 12, 0);
        func_00176F48(room->transport, header->id, msg, 0, 0);
        break;
    case 12:
        for (i = 0; i < room->count; i++) {
            request = &room->entries[i];
            if (request->id == header->id && (request->flags == 1 || request->flags == 2)) {
                break;
            }
        }
        if (i < room->count) {
            request->flags = 2;
            request->time = now;
            request->status = 0;
            break;
        }
        func_001794F0(room, msg, 14, 0);
        func_00176F48(room->transport, header->id, msg, 0, 0);
        break;
    case 14:
        for (i = 0; i < room->count; i++) {
            if (room->entries[i].id == header->id) {
                func_00178E10((u32 *)&room->entries[i]);
                if (room->enabled != 0) {
                    func_0017B1E8(room);
                    func_0017AC70(room);
                    func_0017B0F8((ChannelOwner *)room, header->id);
                }
                break;
            }
        }
        break;
    case 6:
        if (func_00177330((s32 *)room->transport, body->room.target) != 0) {
            break;
        }
        node = func_001773A0((void **)room->transport, header->id);
        other = func_001772F0((void **)room->transport, (void *)(u32)body->room.target, body->room.value);
        func_00120D28(((ChannelOwner *)other)->name, body->room.name, 0x40);
        ((ChannelOwner *)other)->name[0x3F] = 0;
        func_0017B450(node, body->room.target);
        break;
    case 7:
        other = func_00177330((s32 *)room->transport, body->room.channel);
        if (other == 0) {
            break;
        }
        info.size = 0x44;
        info.type = ((ChannelOwner *)other)->type;
        info.id = info.owner = ((ChannelOwner *)other)->id;
        func_00120D28(info.name, ((ChannelOwner *)other)->name, 0x3C);
        info.name[0x3B] = 0;
        func_001794F0(other, msg, 11, 0x44);
        func_00176F48(other->transport, header->id, msg, &info, 0x44);
        break;
    case 11:
        other = func_00177330((s32 *)room->transport, body->room.target);
        if (other == 0) {
            break;
        }
        func_00120D28(((ChannelOwner *)other)->name, body->room.name, 0x40);
        if (body->room.value != 0) {
            break;
        }
        if (other->enabled == 0) {
            break;
        }
        other->enabled = 0;
        func_00179570(other);
        break;
    case 9:
        if (body->room.channel == 0) {
            break;
        }
        node = func_001773A0((void **)room->transport, header->id);
        if (node == 0) {
            break;
        }
        if ((s32)node->payload.params.field10 > 0 && node->payload.params.field10 != body->room.channel) {
            other = func_00177330((s32 *)room->transport, node->payload.params.field10);
            if (other != 0) {
                func_0017AF38(other, node->payload.params.id);
            }
        }
        other = func_00177330((s32 *)room->transport, body->room.channel);
        if (other == 0) {
            break;
        }
        if (node->payload.params.field10 != other->id) {
            func_0017B450(node, other->id);
        }
        if (func_00177CB0((u32 *)other->transport) != other->id) {
            break;
        }
        if (other->enabled != 0) {
            result = func_0017AB18(other, header->id, 1);
            break;
        }
        func_00178228(other->transport, header->id);
        break;
    case 10:
        if (body->room.channel == 0) {
            break;
        }
        node = func_001773A0((void **)room->transport, header->id);
        if (func_00177330((s32 *)room->transport, body->room.channel) == 0) {
            break;
        }
        if (node == 0) {
            break;
        }
        if (node->binding != 0) {
            func_0017BDD8(func_00175F58((u32 *)node->context), node->binding);
            node->binding = 0;
        }
        if (node->attachment != 0) {
            func_0017C058(func_00175F58((u32 *)node->context), node->attachment);
            node->attachment = 0;
        }
        func_0017B450(node, 0);
        break;
    case 16:
        func_00177F18(room->transport, header->id);
        break;
    case 17:
        bits = peer->payload.params.flags;
        if (body->word.flags & 1) {
            bits |= 0x10000;
        } else {
            bits &= ~0x10000;
        }
        if (body->word.flags & 2) {
            bits |= 0x20000;
        } else {
            bits &= ~0x20000;
        }
        peer->payload.params.flags = bits;
        break;
    case 18:
        if (body->room.channel == 0) {
            break;
        }
        other = func_00177330((s32 *)room->transport, body->room.channel);
        if (body->room.target == 0xFFFF) {
            func_0017B0F8((ChannelOwner *)other, header->id);
            break;
        }
        func_0017B158((ChannelOwner *)other, header->id, body->room.target);
        break;
    }
    return result;
}
