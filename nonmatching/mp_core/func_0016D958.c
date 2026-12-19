/* Near miss of func_0016D958 (src/mp_core/16D650.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 5 diff (tools/check.py --target mp_core).
   What differs: `lw $a0, 0x7C($a0)` (the context) is scheduled before the four lbu, where
   retail puts it in the jalr's delay slot. Same 5 with the callback in a local, the bytes in
   u8 locals, a callback type with u8 parameters, &data[4]. */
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

s32 func_0016D958(TransportHandlers *conn, s32 type, u8 *data, u32 size)
{
    if (conn->onAddress != 0) {
        conn->onAddress(conn->base.context, data[0], data[1], data[2], data[3], size - 4, data + 4);
    }
    return 0;
}
