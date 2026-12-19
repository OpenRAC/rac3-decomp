/* Near miss of func_0016D888 (src/mp_core/16D650.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 7 diff (tools/check.py --target mp_core).
   What differs: data and size are in $s3/$s2 where retail has $s2/$s3 (and an addiu/move
   pair after the address call is in the other order). Same 7 with `size < offset + 16`,
   &data[offset], an s32 offset, the offset declared first; constants without the offset
   variable give 34, advancing data and size 44. */
#include "structs/mp_dme_item.h"

/* A transport connection with its message callbacks (0x84 to 0x90). */
typedef struct {
    TransportConnection base;
    void (*onData)(void *, u32, u8 *, u32);
    void (*onState)(void *);
    void (*onStatus)(void *, s32);
    void (*onAddress)(void *, s32, s32, s32, s32, u32, u8 *);
} TransportHandlers;

/* The client key table at D_001A1DE0 (only the entry used here). */
typedef struct {
    u8 pad00[0x2C];
    void (*setKey)(u32 id, u32 channel, u8 *key);
} ClientKeyApi;

extern ClientKeyApi *D_001A1DE0;

/* The address fields of a transport peer (0x10 and 0x14 in TransportPeer's padding). */
typedef struct {
    u8 pad00[4];
    s32 active;
    u8 pad08[8];
    u32 address;
    u32 port;
} PeerEndpoint;

extern u32 func_00151FA8(const char *);
extern s32 func_0016C908(TransportHandlers *, PeerEndpoint *);
extern s32 func_00152440(u8 *, u16 *);
extern s32 func_0016C710(TransportHandlers *);
extern s32 func_0016C5D8(u32);

s32 func_0016D888(TransportHandlers *conn, s32 type, u8 *data, u32 size)
{
    u16 port;
    s32 mode;
    PeerEndpoint *peer;
    u32 offset = 0;
    s32 result;

    mode = conn->base.mode;
    if (mode != 1) {
        return 1;
    }
    peer = (PeerEndpoint *)conn->base.peers[1];
    if (peer == 0) {
        return 9;
    }
    if (size < 16) {
        return 1;
    }
    peer->address = func_00151FA8((char *)data + offset);
    offset += 16;
    if (size <= offset + 1) {
        return 1;
    }
    func_00152440(data + offset, &port);
    peer->port = port;
    if (peer->port == 0) {
        return 1;
    }
    peer->active = mode;
    result = func_0016C908(conn, peer);
    if (result == 0) {
        conn->base.state = 6;
    }
    return result;
}
