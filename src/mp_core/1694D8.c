#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001698A8();
extern s32 func_001694D8(DmeEndpointState *, DmeRemote *, DmePeerInfo *);
extern s32 func_00169680(DmeRemote *, DmePeerInfo *, s32 *);
typedef struct {
    s32 state;
    u8 pad04[0xC];
    DmeWriteCursor pending;
    u8 pad28[0x18];
    DmeTime timer;
} ReliableRequest;
extern s32 func_001697D8(ReliableRequest *, u8, u32);
/* --- end of declarations from other files --- */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001694D8);
/* localdecomp:start func_00169680 */
/* A peer record's first word, also read as its flags byte (bit 1 reliable, bit 2 ack). */
typedef struct {
    union {
        u32 word;
        u8 flags;
    } head;
    u32 id;
    s32 sequence;
} PeerView_169680;

/* The remote's sequence numbers: last reliable packet and last acknowledgement. */
typedef struct {
    s32 state;
    u8 pad04[0x24];
    DmeWriteCursor second;
    u8 pad40[0x34];
    s32 reliableSequence;
    s32 ackSequence;
} RemoteSeq_169680;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);

/* Tells whether a packet from a peer is a duplicate: *duplicate is set to 1 when an
   acknowledgement is already covered or still queued, or a reliable packet is old. */
s32 func_00169680(DmeRemote *remote, DmePeerInfo *info, s32 *duplicate) {
    RemoteSeq_169680 *conn = (RemoteSeq_169680 *)remote;
    PeerView_169680 *peer = (PeerView_169680 *)info;
    DmeBlock *node;
    DmePacketHeader *header;

    *duplicate = 0;
    if (conn == 0) {
        return 1;
    }
    if (conn->state != 0) {
        if ((peer->head.word & 6) == 6 || (peer->head.flags & 4)) {
            if (conn->ackSequence - peer->sequence >= 0 && conn->ackSequence != 0) {
                *duplicate = 1;
            } else {
                for (node = func_00162300(&conn->second); node != 0; node = node->next) {
                    if (node->size != 0) {
                        header = (DmePacketHeader *)func_00162610((u8 *)node);
                        if ((header->flags & 4) && header->sequence == peer->sequence) {
                            *duplicate = 1;
                            break;
                        }
                    }
                }
            }
        } else if (peer->head.flags & 2) {
            if (conn->reliableSequence - peer->sequence >= 0) {
                *duplicate = 1;
                if ((u32)conn->reliableSequence <= 0x7FFFFFFE && peer->sequence < 0) {
                    conn->reliableSequence = peer->sequence;
                    *duplicate = 0;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00169680 */
/* localdecomp:start func_001697D8 */
typedef struct {
    u8 pad00[0x50];
    DmeTime timer;
    u32 pending;
    u32 deviation;
    u32 average;
    u32 timeout;
} Rtt_001697D8;
extern s32 func_001532E0(DmeTime *, u32 *);

s32 func_001697D8(ReliableRequest *request, u8 flags, u32 sequence) {
    Rtt_001697D8 *rtt = (Rtt_001697D8 *)request;
    u32 sample;
    u32 average;
    u32 deviation;
    u32 margin;
    u32 timeout;
    s32 diff;

    if (rtt == 0) {
        return 1;
    }
    if ((flags & 4) && rtt->pending != 0 && sequence == rtt->pending) {
        func_001532E0(&rtt->timer, &sample);
        average = rtt->average;
        deviation = rtt->deviation;
        if (average == 0) {
            average = sample;
            deviation = sample >> 1;
        } else {
            diff = average - sample;
            diff = diff < 0 ? -diff : diff;
            deviation = (deviation * 3 + diff) >> 2;
            average = (average * 7 + sample) >> 3;
        }
        margin = deviation;
        if (margin == 0) {
            margin = 1;
        }
        timeout = average + margin;
        rtt->average = average;
        rtt->deviation = deviation;
        if (timeout > 500) {
            timeout = 500;
        }
        rtt->pending = 0;
        rtt->timeout = timeout;
    }
    return 0;
}
/* localdecomp:end func_001697D8 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001698A8);
