#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* A reliable-channel request as 00168DE8 sees it: the state word, the pool of
 * records still waiting for an acknowledgement at 0x10 and the timer at 0x40. */
typedef struct {
    s32 state;
    u8 pad04[0xC];
    DmeWriteCursor pending;
    u8 pad28[0x18];
    DmeTime timer;
} ReliableRequest;

/* A waiting record's address, also read as a packet header. */
typedef union {
    PacketAddress address;
    struct {
        u8 flags;
        u8 channel;
        u16 length;
    } header;
    u32 word;
} PendingAddress;

extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_001697D8(ReliableRequest *, u8, u32);
extern s32 func_001532C8(DmeTime *);

/* localdecomp:start func_00168D30 */
typedef struct {
    ReliableRequest base;
    u8 pad[0x68 - sizeof(ReliableRequest)];
    u32 id;
} ReliableRequestId_00168D30;

typedef struct {
    u8 pad00[0x7C];
    u8 channel;
} Channel_00168D30;

extern void *func_0011D534(void *, s32, u32);
extern s32 func_0011D2EC(const void *, const void *, u32);
extern s32 func_001532C8(DmeTime *);

s32 func_00168D30(Channel_00168D30 *channel, DmePacketHeader *header, ReliableRequestId_00168D30 *request) {
    DmePacketHeader expected;
    s32 result = 0;
    s32 different;
    s32 state;
    s32 acked; /* the state of an acknowledged request */

    if (request == 0) {
        return 3;
    }
    func_0011D534(&expected, 0, sizeof(expected));
    expected.channel = channel->channel;
    expected.id = request->id;
    acked = 12;
    different = func_0011D2EC(&expected, header, sizeof(expected));
    state = request->base.state;
    if (different == 0 && state == acked) {
        func_001532C8(&request->base.timer);
    } else if (state == acked) {
        result = 4;
    } else {
        result = 5;
    }
    return result;
}
/* localdecomp:end func_00168D30 */
/* localdecomp:start func_00168DE8 */
s32 func_00168DE8(ReliableRequest *request, u8 *reply)
{
    PendingAddress entry;
    u32 id = 0;
    u8 flags;
    s32 result;
    DmeBlock *block;

    if (request == 0) {
        return 3;
    }
    __builtin_memcpy(&id, reply + 1, 4);
    flags = reply[0];
    result = func_001697D8(request, flags, id);
    block = func_00162300(&request->pending);
    while (block != 0) {
        if (block->size != 0) {
            result = func_00167A40((u8 *)block, &entry.address);
            if (result == 0 && entry.header.flags == flags && entry.address.last == id) {
                if (func_001621E8(&request->pending, block) != 0) {
                    result = 10;
                }
                if (entry.header.length == 0) {
                    if (entry.header.flags & 0x40) {
                        request->state = 11;
                    }
                    if (entry.header.flags & 0x10) {
                        request->state = 4;
                    }
                } else if ((entry.word & 0xFFFF8000) == 0x408000) {
                    request->state = 11;
                }
                func_001532C8(&request->timer);
                return result;
            }
        }
        block = block->next;
    }
    return result;
}
/* localdecomp:end func_00168DE8 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00168F50);
