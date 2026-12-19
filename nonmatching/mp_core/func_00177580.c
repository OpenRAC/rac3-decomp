/* PAL mp_core near miss for src/mp_core/1773E0.c, flags `@ee296 @newas -O2 -G0` (the file's),
 * with the callees' real prototypes. 1 differing word (tools/check.py): at 00177754
 * retail has `blez $s0` with `move $v0, $s6` (the running total) in its delay slot,
 * ours `blezl`. The while (1) and goto loop forms give the same word; for (;;) with
 * break and a while condition reorder the function (39 words), one shared return
 * label 51. */
#include "structs/mp_dme_item.h"

extern void *func_001778D0(s32 *state);
extern s32 func_00179120(void *p);
extern u32 func_00175FA0(u32 *state);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);

typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_177580;

typedef struct {
    u8 pad00[0x5C];
    u32 owner;
    LobbyNode *stream;
    u8 pad64[0x78 - 0x64];
    u32 localId;
    u8 pad7c[0x90 - 0x7C];
    s32 type;
} Session_177580;

extern s32 func_0017AFE0(u8 *record);
extern void *func_0017BAD8(void *pool, s32 type, s32 size);
extern void func_00175F60(u32 *state);
extern s32 func_001785E0(void *p);
extern s32 func_001785E8(LobbyNode *stream, void *data, s32 size, void *buffer, s32 capacity);
extern void func_0017BDD8(u32 address, void *item);
extern PeerRoom *func_00177868(PeerState *ctx);

s32 func_00177580(PeerState *ctx, s32 type, void *data, s32 size) {
    Session_177580 *session = (Session_177580 *)ctx;
    PeerHeader_177580 header;
    u8 buffer[0x1E0];
    void *channel;
    LobbyNode *stream;
    s32 total = 0;
    s32 capacity;
    s32 n;
    u16 sequence;

    channel = func_00177868(ctx);
    if (channel == 0) {
        return 0;
    }
    stream = session->stream;
    if (size != 0) {
        if (session->type != type) {
            if (stream != 0) {
                func_0017BDD8(session->owner, stream);
                session->stream = 0;
                stream = 0;
            }
            session->type = 0;
        }
        if (stream == 0) {
            session->stream = func_0017BAD8((void *)session->owner, type, func_0017AFE0((u8 *)channel));
            if (session->stream == 0) {
                session->type = 0;
                return 0;
            }
            session->type = type;
            func_00175F60((u32 *)ctx);
            stream = session->stream;
        }
    }
    capacity = 0x88;
    if (stream != 0) {
        capacity = func_001785E0(stream) * 4;
    }
    switch (type) {
    case 0x21:
        header.type = 0x20;
        capacity = 0xF0;
        break;
    case 0x22:
        header.type = 0x21;
        break;
    case 0x24:
        header.type = 0x23;
        break;
    case 0x23:
        header.type = 0x22;
        break;
    case 0x3F:
    default:
        header.type = 0x2F;
        capacity = 0x1E0;
        break;
    }
    header.type |= 0x80;
    header.source = session->localId;
    header.flags = func_00179120(channel);
    if (size == 0) {
        header.sequence = func_00175FA0((u32 *)ctx);
        header.size = 0;
        func_00179128(channel, session->localId, (u8 *)&header, buffer, 0);
        if (session->stream != 0) {
            func_0017BDD8(session->owner, session->stream);
            session->stream = 0;
        }
        session->type = 0;
        return 0;
    }
    if (size == -1) {
        size = 0;
    }
    while (1) {
        n = func_001785E8(session->stream, data, size, buffer, capacity);
        size = 0;
        if (n <= 0) {
            return total;
        }
        total += n;
        sequence = func_00175FA0((u32 *)ctx);
        header.size = n;
        header.sequence = sequence;
        func_00179128(channel, session->localId, (u8 *)&header, buffer, header.size);
    }
}
