#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001799C8();
extern s32 func_00179CB0();
extern s32 func_00179F80();
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 channel;
    u16 length;
    u16 id;
    u16 sequence;
} ChannelHeader;

typedef struct {
    u8 pad00[0x34];
    u32 id;
} ChannelPeer;

typedef struct {
    u8 pad00[0x1C];
    u32 time;
    u8 pad20[0x18];
    u32 flags;
    u8 pad3c[0x80C];
    void *stream;
} ChannelObject;

extern u32 func_0017C370(void);
extern s32 func_0017B778(void *p);
extern ChannelLink *func_0017B730(ChannelChain *chain, s32 id);
extern s32 func_00177100(void *arg0, void *arg1, s32 initial, LobbyNode *entry);
extern LobbyNode *func_001773A0(void **session, u32 id);
extern u32 func_00175F58(const u32 *state);
extern void *func_0017BF08();
extern u32 func_0017B4D8(const u32 *session);
extern void func_0017B4E0(u32 *session, u32 mask);
extern void func_0017B4F0(u32 *session, u32 mask);
extern s32 func_0017C5A8();

/* localdecomp:start func_001799C8 */
s32 func_001799C8(PeerRoom *room, ChannelHeader *header, ChannelPeer *peer, u8 *data, s32 size) {
    u32 tag;
    s32 kind;
    u32 now;
    s32 tracked;
    ChannelLink *link;
    LobbyRequest *request;
    ChannelObject *object;
    s32 i;
    s32 k;
    u32 flags;

    now = func_0017C370();
    switch (header->type) {
    case 0x20:
        kind = 0x21;
        break;
    case 0x21:
        kind = 0x22;
        break;
    case 0x22:
        kind = 0x23;
        break;
    case 0x23:
        kind = 0x24;
        break;
    case 0x2F:
        kind = 0x3F;
        break;
    default:
        return -1;
    }
    tracked = 0;
    if (room->enabled != 0) {
        func_0017B778(&room->chain);
        tracked = 1;
    }
    link = 0;
    if (tracked) {
        link = func_0017B730(&room->chain, header->id);
    }
    for (i = 0; i < room->count; i++) {
        request = &room->entries[i];
        if (request->flags != 2) {
            continue;
        }
        if (request->id == peer->id) {
            request->time = now;
            request->status = 0;
            continue;
        }
        if (request->id == header->id) {
            continue;
        }
        if (!tracked) {
            continue;
        }
        if (link != 0) {
            for (k = 3; k >= 0; k--) {
                if (link->slots[k] == request->id) {
                    break;
                }
            }
            if (k >= 0) {
                continue;
            }
        }
        func_00177100(room->transport, data, size, request->entry);
    }
    object = (ChannelObject *)func_001773A0((void **)room->transport, header->id);
    if (object == 0 || (object->flags & 2)) {
        return 0;
    }
    data += 8;
    size -= 12;
    __builtin_memcpy(&tag, data, sizeof(tag));
    data += 4;
    if (object->stream == 0) {
        object->stream = func_0017BF08(func_00175F58((u32 *)room->transport));
        if (object->stream == 0) {
            return 0;
        }
    }
    flags = func_0017B4D8((u32 *)object);
    if (size != 0) {
        object->time = now;
        if (!(flags & 0x4000)) {
            func_0017B4F0((u32 *)object, 0x1000);
            func_0017B4E0((u32 *)object, 0x4000);
        }
    } else {
        object->time = 0;
        func_0017B4F0((u32 *)object, 0x4000);
    }
    func_0017B4E0((u32 *)object, 0x2000);
    func_0017C5A8(object->stream, kind, tag, data, size);
    return 0;
}
/* localdecomp:end func_001799C8 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00179CB0);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00179F80);
