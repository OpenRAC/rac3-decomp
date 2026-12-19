/* PAL mp_core near miss for src/mp_core/1799C8.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 5 differing words (tools/check.py), all register choices: the `delta >= -16` test
 * lands in $v1 (retail $v0) and the `tag + 1` temporary in $v0 (retail $v1). It needs
 * ChannelObject's fields at 0x844 (decoder), 0x854 (sequence), 0x858 (rawSize) and
 * 0x85C (raw), added to the file's layout below. Writing link as one conditional
 * expression took the earlier draft from 25 to 5. */
#include "structs/mp_dme_item.h"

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
    u8 pad3c[0x844 - 0x3C];
    void *decoder;
    void *stream;
    u8 pad84c[8];
    u32 sequence;
    s32 rawSize;
    void *raw;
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

extern s32 func_001520D8(void *out, unsigned long size);
extern void *func_0017C8A8(void);
extern void func_0017C948(void *ring, u32 sequence, void *data, u32 size);
extern s32 func_0017CA38(void *ring);
extern void *func_0011D380(void *, const void *, u32);

s32 func_00179CB0(PeerRoom *room, ChannelHeader *header, ChannelPeer *peer, u8 *data, s32 size) {
    u32 tag;
    u32 now;
    s32 tracked;
    ChannelLink *link;
    LobbyRequest *request;
    ChannelObject *object;
    s32 i;
    s32 k;
    s32 delta;

    now = func_0017C370();
    object = (ChannelObject *)func_001773A0((void **)room->transport, header->id);
    if (object == 0) {
        return -1;
    }
    if (header->type != 0x30) {
        return -1;
    }
    tracked = 0;
    if (room->enabled != 0) {
        func_0017B778(&room->chain);
        tracked = 1;
    }
    link = tracked ? func_0017B730(&room->chain, header->id) : 0;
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
    if (object->flags & 1) {
        return 0;
    }
    data += 8;
    __builtin_memcpy(&tag, data, sizeof(tag));
    size -= 12;
    data += 4;
    if ((tag & 0x60000000) != 0x60000000) {
        if (object->decoder == 0) {
            object->decoder = func_0017C8A8();
            if (object->decoder == 0) {
                return -1;
            }
        }
    } else if (object->decoder == 0) {
        goto raw;
    }
    func_0017C948(object->decoder, tag, data, size);
    if (func_0017CA38(object->decoder) != 0) {
        func_0017B4E0((u32 *)object, 0x40000000);
    }
    goto done;
raw:
    delta = tag - object->sequence;
    if (delta < 0) {
        if (delta >= -16) {
            return 0;
        }
    }
    if ((u32)size > 0x800) {
        return -1;
    }
    if (object->raw == 0) {
        func_001520D8(&object->raw, 0x800);
        if (object->raw == 0) {
            return 0;
        }
    }
    func_0011D380(object->raw, data, size);
    object->rawSize = size;
    func_0017B4E0((u32 *)object, 0x40000000);
    object->sequence = tag + 1;
done:
    return 0;
}
