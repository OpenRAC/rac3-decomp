/* Near miss of func_00168F50 (src/mp_core/168D30.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 90 diff (tools/check.py --target mp_core).
   What differs: endpoint, result and the pool pointer are in $s5/$s4/$s3 where retail has
   $s3/$s5/$s4, the duplicate test is scheduled differently around it, and the
   `previous == 0` arm's exit (`b` and its slot) is laid out differently. The remote's layout
   (pool at 0x28, timer at 0x40, ordered sequence at 0x74, expected sequence at 0x78) is a
   local type, as it is not DmeRemote's. Measured only; no further wording was tried. */
#include "structs/mp_dme_item.h"

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_001532C8(DmeTime *);
/* The remote as 00168F50 reads it: the receive pool at 0x28, a timer at 0x40,
 * the ordered sequence at 0x74 and the next expected sequence at 0x78. */
typedef struct {
    u8 pad00[0x28];
    DmeWriteCursor second;
    DmeTime timer;
    u8 pad48[0x2C];
    u32 ordered;
    u32 detail;
} ReliableRemote;

extern s32 func_00169680(ReliableRemote *, DmePacketHeader *, s32 *);
extern s32 func_001694D8(DmeEndpointState *, ReliableRemote *, DmePacketHeader *);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);
extern s32 func_00162100(DmeWriteCursor *, void *, u32);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);

s32 func_00168F50(DmeEndpointState *endpoint, DmePacketHeader *packet, ReliableRemote *remote)
{
    DmePacketHeader header;
    DmeWriteCursor *pool;
    DmeBlock *block;
    DmeBlock *previous = 0;
    s32 placed = 0;
    s32 duplicate = 0;
    s32 result;
    u32 flags;

    func_001532C8(&remote->timer);
    result = func_00169680(remote, packet, &duplicate);
    if (duplicate == 0) {
    flags = packet->flags;
    if (flags & 4) {
        pool = &remote->second;
        for (block = func_00162300(pool); block != 0; block = block->next) {
            if (block->size == 0) {
                continue;
            }
            __builtin_memcpy(&header, func_00162610((u8 *)block), sizeof(header));
            if (!(header.flags & 4)) {
                continue;
            }
            if ((s32)(header.sequence - packet->sequence) > 0 &&
                ((header.sequence <= 0x7FFFFFFE && packet->sequence <= 0x7FFFFFFE) ||
                 (header.sequence > 0x7FFFFFFE && packet->sequence > 0x7FFFFFFE))) {
                if (previous != 0) {
                    if (remote->second.size - remote->second.used < 0x5AB) {
                        return result;
                    }
                    if (func_00161F78(pool, previous, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                        return 10;
                    }
                    placed = 1;
                    break;
                } else {
                    if (packet->sequence != remote->detail + 1) {
                        if (remote->second.size - remote->second.used < 0x5AB) {
                            return result;
                        }
                    }
                    if (func_00162100(pool, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                        return 10;
                    }
                    placed = 1;
                    break;
                }
            }
            previous = block;
        }
        if (!placed) {
            if (remote->second.size - remote->second.used < 0x5AB) {
                return result;
            }
            block = func_00162338(pool);
            if (block == 0) {
                return 10;
            }
            if (func_00161F78(pool, block, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
                return 10;
            }
        }
        result = func_001694D8(endpoint, remote, packet);
        return result;
    }
    if (remote->second.size - remote->second.used < 0x5AB) {
        return result;
    }
    if (flags & 2) {
        remote->ordered = packet->sequence;
    }
    block = func_00162338(&remote->second);
    if (block == 0) {
        return 10;
    }
    if (func_00161F78(&remote->second, block, endpoint->receiveBuffer, packet->length + 0xC) != 0) {
        return 10;
    }
    return result;
    }
    if (packet->flags & 4) {
        result = func_001694D8(endpoint, remote, packet);
    }
    return result;
}
