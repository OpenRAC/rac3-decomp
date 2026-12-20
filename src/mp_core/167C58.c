#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00167C58(DmeEndpointState *, DmeRemote *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00167C58 */
/* The first 12 bytes of a queued record: how many times it was sent and when last. */
typedef struct {
    u8 count;
    u8 pad01[3];
    DmeTime timer;
} Retry_167C58;

/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} Entry_167C58;

/* The key entries of the client API, 0x2C to 0x3C (the cipher at 0x3C as in 0016E618). */
typedef struct {
    u8 pad00[0x2C];
    void (*restoreKey)(s32 handle, s32 client, u8 *key);
    void (*saveKey)(s32 handle, s32 client, u8 *key);
    u8 pad34[4];
    void (*resetKey)(s32 handle, s32 client);
    u32 (*encrypt)(s32 handle, s32 client, u8 *data, u32 length);
} ClientApi_167C58;

/* SocketApi (structs/mp_socket.h) as far as sendTo (as in 00166FD8). */
typedef struct {
    u8 pad00[0x20];
    s32 (*sendTo)(DmeItem *socket, u32 address, s32 port, const void *data, u32 length, u32 *sent);
} SocketApi_167C58;

extern ClientApi_167C58 *D_001A1DE0;
extern SocketApi_167C58 *D_001A1B6C;
extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern s32 func_001532C8(DmeTime *timer);
extern s32 func_001532B0(DmeTime *timer);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);
extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);
extern s32 func_001658B8(void);
extern s32 func_00167978();
extern s32 func_001679E8(u8 *record, const PacketAddress *address);
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_00167A98(u8 *, const PacketAddress *);
extern s32 func_00167AF0(DmeBlock *buf, u32 *out);
extern s32 func_00167B68();
extern s32 func_00167BC8(DmeBlock *, u8 **, u32 *);

/* Sends the queued records of a remote, once its timer is past the endpoint's interval or
 * it has records pending. A record already sent waits remote->interval times its send count
 * before it is sent again. The first send of a record is encrypted when func_001658B8 says so
 * (with the key reset around it for a 0x408000 handshake). A record marked for an ack (flag 4)
 * stays queued with its count and time; the others are freed once sent. Returns 16 when the
 * socket fails or sends less than the record, else 0. */
s32 func_00167C58(DmeEndpointState *ctx, DmeRemote *remote) {
    Retry_167C58 retry;
    Entry_167C58 entry;
    u8 key[64];
    u32 elapsed;
    u32 waited;
    u8 *data = 0;
    u32 size = 0;
    u32 check = 0;
    u32 sent;
    DmeBlock *node;
    DmeBlock *done = 0;
    s32 resend;
    u32 length;
    s32 result;

    if (remote->state == 0) {
        return 0;
    }
    func_001532E0(&remote->timer, &elapsed);
    if (elapsed <= ctx->interval && remote->pending == 0) {
        return 0;
    }
    node = func_00162300(&remote->first);
    while (node != 0) {
        if (func_00167978(node, &retry) != 0) {
            goto next;
        }
        resend = 0;
        if (retry.count != 0) {
            func_001532E0(&retry.timer, &waited);
            if (remote->interval * retry.count >= waited) {
                node = node ? node->next : 0;
                continue;
            }
            resend = 1;
        }
        func_00167A40((u8 *)node, &entry.address);
        func_00167BC8(node, &data, &size);
        if (entry.header.length != size) {
            goto next;
        }
        sent = 0;
        func_00167AF0(node, &check);
        if (check == 0 && func_001658B8() == 1) {
            if ((entry.word & 0xFFFF8000) == 0x408000) {
                D_001A1DE0->saveKey(-1, remote->handle, key);
                D_001A1DE0->resetKey(-1, remote->handle);
                check = D_001A1DE0->encrypt(-1, remote->handle, data, size);
                D_001A1DE0->restoreKey(-1, remote->handle, key);
            } else if (entry.header.length != 0) {
                check = D_001A1DE0->encrypt(-1, remote->handle, data, size);
            }
            if (check != 0) {
                func_00167B68(node, check);
                entry.header.flags |= 0x80;
                func_00167A98((u8 *)node, &entry.address);
            }
        }
        length = size + 12;
        if (check != 0) {
            length = size + 16;
        }
        result = D_001A1B6C->sendTo(ctx->handle, remote->destination, remote->channel,
                                    func_00162610((u8 *)node) + 12, length, &sent);
        if (sent == 0) {
            break;
        }
        if (result != 0 || length != sent) {
            return 16;
        }
        if (entry.header.sequence == remote->ackSequence) {
            if (resend) {
                remote->ackSequence = 0;
            } else {
                func_001532B0(&remote->ackTimer);
            }
        }
        if (entry.header.flags & 4) {
            if (retry.count == 0) {
                retry.count = 2;
            } else {
                retry.count++;
            }
            func_001532B0(&retry.timer);
            func_001679E8((u8 *)node, (PacketAddress *)&retry);
        } else {
            done = node;
        }
        if (!resend && (entry.header.flags & 1)) {
            remote->pending--;
        }
        func_001532C8(&remote->timer);
    next:
        node = node ? node->next : 0;
        if (done != 0) {
            func_001621E8(&remote->first, done);
            done = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_00167C58 */
