/* Near miss of func_00166530 (src/mp_core/166530.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 132 diff (tools/check.py --target mp_core).
   The control flow, checks and calls are the original's (the entry checks merge as
   `!data || !length || capacity < length`); what differs is register allocation. The
   original gives $s6 to data, $s7 to the 0xFFFF00FF mask and $fp to flags & 2, and keeps
   0x50020 in no register (lui/ori again in the loop). This C hoists 0x50020 out of the loop
   (both loop passes move it), and its lui/ori split gives it 5 references, ranking it above
   data in the allocation order. Tried without success: field compares (flags == 0x20 &&
   length == 5), a switch, an inline helper, mask/single/ack as locals in any order, the ack
   test first, for (;;), do/while and a goto loop.
   It queues data for a remote: it looks for a pending block it can append to (same channel
   bits, room left) or an acknowledgement block to reuse, else starts a new packet. */
#include "structs/mp_dme_item.h"

typedef struct {
    u8 data[12];
} AddressBytes_166530;

/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} Entry_166530;

typedef struct {
    u8 pad00[0x58];
    u32 waitSequence;
    u8 pad5c[0x7C - 0x5C];
    u32 orderedCount;
} RemoteView_166530;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_00167978(DmeBlock *, AddressBytes_166530 *);
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_00167738(DmeEndpointState *, DmeRemote *, u8, DmeBlock *, s32, s32);
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

s32 func_00166530(DmeEndpointState *ctx, DmeRemote *remote, u8 flags, s32 data, s32 length)
{
    Entry_166530 entry;
    AddressBytes_166530 address;
    DmeBlock *node;
    DmeBlock *found = 0;
    s32 result;

    if (!ctx) {
        return 2;
    }
    if (!remote) {
        return 3;
    }
    if (remote->state != 12) {
        return 3;
    }
    if (!data || !length || ctx->capacity < (u32)length) {
        return 1;
    }
    node = func_00162300(&remote->first);
    if (!node) {
        return 10;
    }
    for (; node; node = node ? node->next : 0) {
        if (func_00167978(node, &address)) {
            continue;
        }
        if (func_00167A40((u8 *)node, &entry.address)) {
            continue;
        }
        if (address.data[0]) {
            continue;
        }
        if (entry.word & 0x81) {
            continue;
        }
        if (found && (flags & 2) && (entry.header.flags & 2)) {
            found = 0;
        }
        if (((flags ^ entry.header.flags) & 7) == 0 && !found) {
            if (entry.header.length + length <= ctx->capacity) {
                found = node;
            }
        } else if ((entry.word & 0xFFFF00FF) == 0x50020) {
            found = node;
            break;
        }
    }
    if (found) {
        result = func_00167738(ctx, remote, flags, found, data, length);
        if (result) {
            return result;
        }
    } else {
        func_00167530(ctx, remote, flags, &entry.header);
        entry.header.flags |= 0x40;
        entry.header.length = length;
        result = func_00167608(ctx, remote, &entry.header, data, length);
        if (result) {
            return result;
        }
        if (((RemoteView_166530 *)remote)->waitSequence == 0 && (flags & 4)) {
            ((RemoteView_166530 *)remote)->waitSequence = entry.header.sequence;
        }
    }
    if (flags & 1) {
        ((RemoteView_166530 *)remote)->orderedCount++;
    }
    return 0;
}
