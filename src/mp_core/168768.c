#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00168768(DmeEndpointState *, DmeRemote *, DmeHandshake *);
extern s32 func_00168A10(DmeEndpointState *session, DmePeerInfo *peer, u32 destination, u32 channel);
extern s32 func_001688B8(DmeEndpointState *session, DmePeerInfo *peer, DmeRemote *conn);
/* --- end of declarations from other files --- */

/* A queued record's address, also read as a packet header (as in 00168DE8). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} Entry_168768;

/* The remote as 00168A10 fills it: the timer at 0x40 and the fields after it. */
typedef struct {
    s32 state;
    u8 pad04[4];
    u32 destination;
    u32 channel;
    DmeWriteCursor first;
    DmeWriteCursor second;
    DmeTime timer;
    u8 pad48[0x18];
    u32 elapsed;
    u32 interval;
    u32 value;
    u32 alternate;
    u32 sequence;
    u32 field74;
    u32 detail;
} Remote_168A10;

/* The two buffer sizes at 0x50 and the connect flag at 0x6C of the session. */
typedef struct {
    u8 pad00[0x50];
    u32 firstSize;
    u32 secondSize;
    u8 pad58[0x14];
    s32 connect;
} Session_168A10;

extern void *func_0011D380(void *, const void *, u32);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
extern s32 func_00167978();
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_00167B68();
extern s32 func_00167BC8(DmeBlock *, u8 **, u32 *);
extern s32 func_00161E28(DmeWriteCursor *, u32);
extern s32 func_001532B0(DmeTime *);
extern s32 func_00165910(void);
extern DmeRemote *func_001674C8(void);
extern s32 func_00167A98(u8 *, const PacketAddress *);
extern s32 func_001693A8(DmeEndpointState *, DmeRemote *);
extern s32 func_001694D8(DmeEndpointState *, DmeRemote *, DmePeerInfo *);

/* localdecomp:start func_00168768 */
/* Answers a handshake: when the first queued record of the peer is a 0x40-byte reply, the
   message is copied into it and 0 is returned; otherwise a new 0x40-byte packet (flags 0x40,
   channel bit 0x80) carrying the message is sent. */
s32 func_00168768(DmeEndpointState *ctx, DmeRemote *peer, DmeHandshake *message) {
    Entry_168768 entry;
    u8 from[12];
    u8 *data;
    u32 size;
    DmeBlock *node;

    for (;;) {
        size = 0;
        node = func_00162300(&peer->first);
        if (node == 0 || node->size == 0) {
            break;
        }
        data = func_00162610((u8 *)node);
        func_00167978(node, from);
        func_00167A40((u8 *)node, &entry.address);
        func_00167BC8(node, &data, &size);
        if ((entry.word & 0xFFFF8000) != 0x408000) {
            break;
        }
        func_00167B68(node, 0);
        size = 0x40;
        func_0011D380(data, message, size);
        return 0;
    }
    func_00167530(ctx, peer, 4, &entry.header);
    entry.header.flags |= 0x40;
    entry.header.channel |= 0x80;
    entry.header.length = 0x40;
    return func_00167608(ctx, peer, &entry.header, (s32)message, 0x40);
}
/* localdecomp:end func_00168768 */
/* localdecomp:start func_001688B8 */
/* Takes the peer's id for a connection in states 8/9 that has none yet, then runs the state
   step for states 8, 9, 11 and 12; any other state but 7 is reset to 1. */
s32 func_001688B8(DmeEndpointState *session, DmePeerInfo *peer, DmeRemote *conn) {
    PacketAddress info;
    DmeBlock *endpoint;
    s32 result = 0;

    if (conn == 0) {
        return 7;
    }
    if (peer->id == 0) {
        return 0;
    }
    if (conn->value == 0) {
        if (conn->state == 8 || conn->state == 9) {
            conn->value = peer->id;
            conn->detail = peer->value;
            endpoint = func_00162300(&conn->first);
            if (endpoint == 0) {
                conn->state = 6;
                func_001693A8(session, conn);
                return 7;
            }
            func_00167A40((u8 *)endpoint, &info);
            info.id = conn->value;
            func_00167A98((u8 *)endpoint, &info);
        }
    }
    if (conn->state == 7) {
        return 0;
    }
    switch ((u32)conn->state) {
    case 8:
    case 9:
    case 11:
    case 12:
        if (conn->detail == 0) {
            conn->detail = peer->value;
        }
        result = func_001694D8(session, conn, peer);
        break;
    default:
        conn->state = 1;
        func_001693A8(session, conn);
        break;
    }
    return result;
}
/* localdecomp:end func_001688B8 */
/* localdecomp:start func_00168A10 */
/* Opens a connection to a peer: takes a free remote, sets it up and runs its first state step
   (state 0 sends the connect packet when the session asks for it). Returns 0 or an error. */
s32 func_00168A10(DmeEndpointState *session, DmePeerInfo *peer, u32 destination, u32 channel) {
    DmePacketHeader header;
    Remote_168A10 *conn;
    s32 result = 0;

    if (peer->id == 0) {
        return 0;
    }
    for (;;) {
        conn = (Remote_168A10 *)func_001674C8();
        if (conn == 0) {
            result = 7;
            break;
        }
        conn->value = peer->id;
        conn->sequence = func_00165910();
        conn->field74 = 0;
        conn->detail = peer->value;
        conn->channel = channel;
        conn->destination = destination;
        func_001532B0(&conn->timer);
        conn->interval = 1000;
        conn->elapsed = 0;
        if (func_00161E28(&conn->first, ((Session_168A10 *)session)->firstSize) != 0
            || func_00161E28(&conn->second, ((Session_168A10 *)session)->secondSize) != 0) {
            conn->state = 6;
            func_001693A8(session, (DmeRemote *)conn);
            result = 7;
        }
        break;
    }
    if (result != 0) {
        return result;
    }
    switch ((u32)conn->state) {
    case 0:
        if (((Session_168A10 *)session)->connect == 0) {
            conn->state = 7;
            break;
        }
        conn->state = 9;
        func_00167530(session, (DmeRemote *)conn, 4, &header);
        header.flags |= 0x40;
        result = func_00167608(session, (DmeRemote *)conn, &header, 0, 0);
        if (result != 0) {
            conn->state = 1;
            func_001693A8(session, (DmeRemote *)conn);
            return result;
        }
        result = func_001694D8(session, (DmeRemote *)conn, peer);
        break;
    case 8:
    case 9:
    case 11:
    case 12:
        result = func_001694D8(session, (DmeRemote *)conn, peer);
        break;
    default:
        conn->state = 1;
        result = func_001693A8(session, (DmeRemote *)conn);
        break;
    }
    return result;
}
/* localdecomp:end func_00168A10 */
