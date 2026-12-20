#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001767C8(void *);
extern s32 func_00176BE0(PeerState *ctx, u32 address, u32 port, u8 *buffer, s32 length);
/* --- end of declarations from other files --- */

typedef struct PeerEntry {
    struct PeerEntry *prev;
    struct PeerEntry *next;
    void *context;
    s32 state;
    u32 time;
    s32 count;
    u8 pad18[8];
    u32 address;
    u32 altAddress;
    u32 port;
    u32 altPort;
    u32 channel;
    u32 id;
} PeerEntry;

typedef struct {
    u8 pad[0x74];
    s32 notify;
} PeerNotify;

typedef struct {
    u8 type;
    u8 channel;
    u16 length;
    u16 id;
    u16 sequence;
} PeerHeader;

extern u32 func_0017C370(void);
extern LobbyNode *func_0017B668(LobbyNode *first, u32 id);
extern void func_00178228(PeerState *ctx, u32 id);
extern void func_0017B450(LobbyNode *obj, s32 id);
extern void *func_00177330(s32 *session, s32 index);
extern s32 func_0017B508();
extern s32 func_001781C8(PeerState *peer, u16 first, s32 target, u16 second);
extern s32 func_001799C8();
extern s32 func_00179CB0();
extern s32 func_00179F80();

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001767C8);
/* localdecomp:start func_00176950 */
/* Resends to the peers whose timer ran out (1500 ticks once connected, 200 before), and sets flag 2
 * once every peer is connected. The two arms are the same code: retail keeps the count test (its
 * sltiu stays) after gcc merges them. */
s32 func_00176950(PeerState *ctx) {
    PeerEntry *e = (PeerEntry *)ctx->entries;
    s32 busy = 0;
    s32 idle = 0;
    u32 now = func_0017C370();
    u32 diff;

    for (e = e->next; e != 0 && e != (PeerEntry *)ctx->record; e = e->next) {
        if (e->state == 0) {
            idle = 1;
        } else {
            busy = 1;
        }
        diff = now - e->time;
        if ((e->state && diff < 1500) || (!e->state && diff < 200)) {
            continue;
        }
        if ((e->state && (u32)e->count < 30) || (!e->state && (u32)e->count < 100)) {
            func_00178228(ctx, e->id);
            e->time = now;
            e->count++;
        } else {
            func_00178228(ctx, e->id);
            e->time = now;
            e->count++;
        }
    }
    if (!(ctx->flags & 2) && busy && !idle) {
        ctx->flags |= 2;
    }
    return 0;
}
/* localdecomp:end func_00176950 */
/* localdecomp:start func_00176A68 */
typedef struct {
    u8 bytes[16];
} ChannelHeader_176A68;

typedef struct {
    u16 field00;
    u16 index;
    u8 data[0x40];
} ChannelInfo_176A68;

extern void *func_00179088(void *);
extern u8 *func_00179118(u8 *);
extern s32 func_001205B0(const char *, const char *);
extern s32 func_00177A10(PeerState *, s32);
extern void *func_001772F0();
extern void func_001790E8(char *, const char *);
extern void func_0017AE08();
extern void func_00179448();
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);

s32 func_00176A68(PeerState *ctx, u32 arg, s32 *id, char *name) {
    ChannelHeader_176A68 header;
    ChannelInfo_176A68 info;
    void *link = ctx->channels;
    LobbyNode *node;

    if (id == 0 || name == 0 || name[0] == 0) {
        return 1;
    }
    *id = 1;
    while (func_00177330((s32 *)ctx, *id) != 0) {
        *id = *id + 1;
    }
    while ((link = func_00179088(link)) != 0 && link != ctx->channels) {
        if (func_001205B0((char *)func_00179118(link), name) == 0) {
            return 1;
        }
    }
    if (ctx->current > 0) {
        func_00177A10(ctx, ctx->current);
        ctx->current = 0;
    }
    link = func_001772F0(ctx, *id, arg);
    func_001790E8(link, name);
    node = func_0017B668(ctx->entries, ctx->localId);
    func_0017AE08(link, node);
    func_00179448(link, &info);
    func_001794F0(ctx->channels, header.bytes, 6, sizeof(info));
    ctx->current = info.index;
    func_0017B450(node, ctx->current);
    return func_00179128(ctx->channels, ctx->localId, header.bytes, &info, sizeof(info));
}
/* localdecomp:end func_00176A68 */
/* localdecomp:start func_00176BE0 */
s32 func_00176BE0(PeerState *ctx, u32 address, u32 port, u8 *buffer, s32 length) {
    PeerHeader header;
    PeerEntry *peer;
    PeerEntry *start;
    PeerEntry *target;
    void *channel;
    u32 now;
    u32 id;
    s32 result;

    now = func_0017C370();
    if ((u32)length < 8) {
        return -1;
    }
    header = *(PeerHeader *)buffer;
    if (header.type & 0x80) {
        header.type &= 0x7F;
        __builtin_memcpy(buffer, &header, sizeof(header));
        peer = (PeerEntry *)func_0017B668(ctx->entries, header.id);
        if (peer != 0 && peer->state == 0) {
            if (peer->address == address) {
                peer->port = port;
                peer->state = 2;
            } else if (peer->altAddress == address) {
                peer->altPort = port;
                peer->state = 1;
            } else {
                peer = 0;
            }
        }
    } else {
        start = (PeerEntry *)ctx->entries;
        peer = start;
        while (peer != 0) {
            if (peer->address == address && peer->port == port) {
                if (peer->state == 0) {
                    peer->state = 2;
                }
                break;
            }
            if (peer->altAddress == address && peer->altPort == port) {
                if (peer->state == 0) {
                    peer->state = 1;
                }
                break;
            }
            peer = peer->next;
            if (peer == start) {
                peer = 0;
            }
        }
    }
    if (peer == 0) {
        return 0;
    }
    peer->time = now;
    peer->count = 0;
    id = peer->id;
    target = (PeerEntry *)func_0017B668(ctx->entries, header.id);
    if (target == 0) {
        return 0;
    }
    switch (header.type) {
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x2F:
    case 0x30:
        if (header.length != length - 12) {
            return -1;
        }
        break;
    default:
        if (header.length != length - 8) {
            return -1;
        }
        break;
    }
    if (header.id == ctx->localId) {
        return 0;
    }
    if (header.channel != 0) {
        if (header.channel != target->channel || header.channel != ctx->current) {
            func_00178228(ctx, target->id);
            target->time = now;
            target->count++;
            if (header.channel != ctx->current) {
                return 0;
            }
            func_0017B450((LobbyNode *)target, header.channel);
        }
    }
    channel = func_00177330((s32 *)ctx, header.channel);
    if (channel == 0) {
        return 0;
    }
    result = func_0017B508(target, &header, id);
    if (result != 0xFFFF && result != id) {
        if (((PeerNotify *)ctx)->notify != 0) {
            func_001781C8(ctx, header.channel, id, header.id);
        }
        return 0;
    }
    if (header.channel != 0) {
        if ((u8)(header.type - 0x20) < 4 || header.type == 0x2F) {
            return func_001799C8(channel, &header, peer, buffer, length);
        }
        if (header.type == 0x30) {
            return func_00179CB0(channel, &header, peer, buffer, length);
        }
    }
    return func_00179F80(channel, &header, peer, buffer, length);
}
/* localdecomp:end func_00176BE0 */
