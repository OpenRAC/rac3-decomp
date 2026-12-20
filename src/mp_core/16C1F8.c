#include "structs/mp_dme_transport.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0016C468(s32);
extern s32 func_0016C1F8(s32 *outId, u32 mode, u32 incomingSize, u32 outgoingSize);
/* --- end of declarations from other files --- */

/* The buffer pointer at 0x34 of a TransportConnection (inside its padding). */
typedef struct {
    u8 pad00[0x34];
    void *buffer;
} TransportConnectionBuffer;

extern ClientApi *D_001A1DE0;
extern void **D_001A2AB0;
extern s32 func_001521C0(void *);
extern void func_0016B938(u32);
extern void func_0016C1B8(void *);
extern s32 func_0016C5D8(u32);
extern void *func_0016C630(u32);
extern s32 func_0016C6A0(s32);

/* localdecomp:start func_0016C1F8 */
/* The key at 0x5C of a TransportConnection (inside its padding). */
typedef struct {
    u8 pad00[0x5C];
    s32 key;
} TransportConnectionKey;

/* The type and key words of a new transport peer. */
typedef struct {
    s32 type;
    u8 pad04[8];
    s32 key;
} TransportPeerKey;

extern u32 D_001A2AAC;
extern s32 func_00152150(void *, unsigned long);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_0016A6C8(void);
extern TransportPeer *func_0016C110(u32, u32, u32);
extern s32 func_0016E588(u32 size);

s32 func_0016C1F8(s32 *outId, u32 mode, u32 incomingSize, u32 outgoingSize)
{
    void **table = 0;
    TransportConnection *conn;
    TransportPeer *peer;
    u32 i = 0;
    u32 count;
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
    if (D_001A2AAC != 0) {
        for (i = 0; i < D_001A2AAC; i++) {
            if (D_001A2AB0[i] == 0) {
                break;
            }
        }
    } else {
        i = 0;
    }
    if (i == D_001A2AAC) {
        count = i + 10;
        table = 0;
        if (func_00152150(&table, count * 4) != 0) {
            return 8;
        }
        if (D_001A2AB0 != 0) {
            func_0011D380(table, D_001A2AB0, D_001A2AAC * 4);
            func_001521C0(&D_001A2AB0);
        }
        D_001A2AAC = count;
        D_001A2AB0 = table;
    }
    if (func_00152150(&conn, 0x94) != 0) {
        return 8;
    }
    D_001A2AB0[i] = conn;
    conn->id = i;
    conn->mode = mode;
    ((TransportConnectionKey *)conn)->key = func_0016A6C8();
    conn->state = 0;
    if (mode == 1) {
        incomingSize >>= 1;
        outgoingSize >>= 1;
    }
    if (incomingSize < 0x248) {
        incomingSize = 0x248;
    }
    if (outgoingSize < 0x248) {
        outgoingSize = 0x248;
    }
    if (mode < 2) {
        peer = func_0016C110(i, incomingSize, outgoingSize);
        if (peer == 0) {
            return 8;
        }
        ((TransportPeerKey *)peer)->type = 0;
        ((TransportPeerKey *)peer)->key = ((TransportConnectionKey *)conn)->key;
        conn->peers[0] = peer;
    }
    if (mode == 1) {
        peer = func_0016C110(i, incomingSize, outgoingSize);
        if (peer == 0) {
            return 8;
        }
        ((TransportPeerKey *)peer)->type = mode;
        ((TransportPeerKey *)peer)->key = ((TransportConnectionKey *)conn)->key;
        conn->peers[1] = peer;
    }
    result = func_0016E588(incomingSize);
    if (result != 0) {
        return result;
    }
    result = func_0016E588(outgoingSize);
    if (result != 0) {
        return result;
    }
    *outId = i;
    conn->state = 1;
    return 0;
}
/* localdecomp:end func_0016C1F8 */
/* localdecomp:start func_0016C468 */
void func_0016C468(s32 id)
{
    TransportConnection *conn;
    u32 i;

    conn = func_0016C630(id);
    if (conn == 0) {
        return;
    }
    if (func_0016C5D8(id)) {
        func_0016B938(id);
    }
    for (i = 0; i < 2; i++) {
        func_0016C1B8(conn->peers[i]);
    }
    func_001521C0(&((TransportConnectionBuffer *)conn)->buffer);
    func_001521C0(&D_001A2AB0[id]);
    if (D_001A1DE0 != 0) {
        D_001A1DE0->stopFirst(id & 0x7FFFFFFF);
    }
}
/* localdecomp:end func_0016C468 */
/* localdecomp:start func_0016C530 */
s32 func_0016C530(TransportConnection *conn)
{
    u32 i;
    TransportPeer *peer;

    if (conn == 0) {
        return 0;
    }
    if ((u32)conn->state < 2) {
        return 0;
    }
    if (!func_0016C6A0((s32)conn->session)) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        peer = conn->peers[i];
        if (peer != 0) {
            if (conn->id != peer->id) {
                return 0;
            }
            if (!func_0016C6A0((s32)peer)) {
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_0016C530 */
