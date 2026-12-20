/* Near miss of func_0016B620 (src/mp_core/16B620.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 6 diff (tools/check.py --target mp_core, with the file's `extern s32
   func_0016B620(void *, s32);` loosened to `extern s32 func_0016B620();`, as the caller
   16AA80.c passes an s32 where this C takes the parameter block).
   What differs: in the mode 1 connect the 0x248 capacity gets $v1 and D_001A1B6C $a2 where
   retail has $a1 and $v1; in the mode 0 connect the `options.flags = 0` store comes before the
   connect pointer's load (retail after). Same 6 with the options stores in either order, a
   literal 1 for the flags, the connect result in a separate statement, a local options type;
   scoped options per block give 136.
   What closed the rest: the parameter block's handler fields are `void *` and the
   connection's are typed function pointers (different alias sets, so all six loads come
   before the stores, as in retail); each peer copies the parameter before clearing the field
   next to it; D_001A1DE0's two entries return s32 (the pointer then reuses $v0). */
#include "structs/mp_dme_item.h"

/* What func_0016B620 opens a connection with: copied whole into the connection at 0x0C. */
typedef struct {
    u32 mode;
    u32 address;
    s32 port;
    u32 field0C;
    s32 localPort;
    u32 channel;
    u32 resendDelay;
    u32 timeout;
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
    s32 field60;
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
    DmeTime first;
    DmeTime second;
    u32 resendDelay;
    DmeTime third;
    u32 field38;
    u32 timeout;
    u32 field40;
    u8 pad44[0x50 - 0x44];
    DmeRing incoming;
    DmeRing outgoing;
    u8 pad80[8];
    u32 field88;
    u32 field8C;
} TransportOpenPeer;

/* The client table at D_001A1DE0 (the two entries used here). */
typedef struct {
    u8 pad00[0x14];
    s32 (*setChannel)(u32 id, u32 first, u32 channel);
    u8 pad18[0x5C - 0x18];
    s32 (*open)(u32 id);
} ClientOpenApi;

extern ClientOpenApi *D_001A1DE0;
extern SocketApi *D_001A1B6C;
extern u32 D_001A2AAC;
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00151688(DmeRing *);
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0016BD10(TransportConnection *);
extern s32 func_0016C1F8(s32 *outId, u32 mode, u32 incomingSize, u32 outgoingSize);
extern void *func_0016C630(u32);
extern s32 func_0016E578(s32);

s32 func_0016B620(s32 *out, TransportOpenParams *params) {
    s32 id;
    TransportOpenConnection *conn;
    TransportOpenPeer *peer;
    SocketOptions options;
    s32 result;
    u32 i;
    s32 mode;
    u32 kind;

    id = 0;
    if (params->port == 0) {
        return 2;
    }
    if (params->callback == 0) {
        return 2;
    }
    kind = params->mode;
    if (kind >= 2) {
        return 2;
    }
    *out = D_001A2AAC + 1;
    result = func_0016C1F8(&id, kind, params->incomingSize, params->outgoingSize);
    if (result != 0) {
        return result;
    }
    *out = id;
    if (D_001A1DE0 != 0) {
        D_001A1DE0->open(id & 0x7FFFFFFF);
        D_001A1DE0->setChannel(id & 0x7FFFFFFF, 0, params->channel);
    }
    conn = func_0016C630(id);
    conn->state = 0;
    func_0011D380(&conn->pad0c, params, sizeof(*params));
    if (params->data != 0 && params->length != 0) {
        if (func_00152150(&conn->data, params->length) != 0) {
            return 8;
        }
        func_0011D380(conn->data, params->data, params->length);
        conn->length = params->length;
    } else {
        conn->data = 0;
        conn->length = 0;
    }
    conn->callback = params->callback;
    conn->onData = params->onData;
    conn->onState = params->onState;
    conn->onStatus = params->onStatus;
    conn->onAddress = params->onAddress;
    conn->context = params->context;
    conn->field60 = 0;
    for (i = 0; i < 2; i++) {
        peer = (TransportOpenPeer *)conn->peers[i];
        if (peer != 0) {
            peer->field88 = 0;
            peer->field8C = 0;
            func_001532B0(&peer->first);
            func_001532B0(&peer->second);
            peer->resendDelay = params->resendDelay;
            peer->field38 = 0;
            func_001532B0(&peer->third);
            peer->timeout = params->timeout;
            peer->field40 = 0;
            func_00151688(&peer->incoming);
            func_00151688(&peer->outgoing);
        }
    }
    conn->state = 2;
    mode = conn->mode;
    if (mode == 1) {
        peer = (TransportOpenPeer *)conn->peers[1];
        if (peer == 0) {
            return 9;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.capacity = 0x248;
        options.flags = mode;
        result = func_0016E578(D_001A1B6C->connect(&peer->handle, 0, params->localPort, &options));
        if (result != 0) {
            return result;
        }
        peer->active = 0;
        mode = conn->mode;
    }
    if (mode < 2U) {
        peer = (TransportOpenPeer *)conn->peers[0];
        if (peer == 0) {
            return 9;
        }
        peer->address = params->address;
        peer->port = params->port;
        func_0011D534(&options, 0, sizeof(options));
        options.field08 = 1;
        options.flags = 0;
        result = func_0016E578(D_001A1B6C->connect(&peer->handle, params->address, params->port, &options));
        if (result != 0) {
            return result;
        }
        peer->active = 1;
        conn->session = (TransportPeer *)peer;
    }
    if (conn->session == 0) {
        return 9;
    }
    if (conn->id != conn->session->id) {
        return 1;
    }
    return func_0016BD10((TransportConnection *)conn);
}
