/* Near miss of func_00166A40 (src/mp_core/166A40.c, with func_00166C90).
   Committed flags of 166A40.c (-O2 -G8 -fopt-stack -mno-check-zero-division): 143 diff
   (tools/check.py --target mp_core --no-context). The retail code is ee-gcc 2.96's (daddu moves,
   unfilled delay slots, no $gp): with @ee296 @newas -O2 -G0 on 166A40.c's line it gives 19 diff.
   The flags line was not changed, as the function does not match either way.
   What differs (@ee296): only the registers of buffer and queue, which swap $s5/$s6 (19 words).
   The shared tail (func_001621E8 and return 0) is reached by goto as retail's layout shows; the
   copies are written out in each arm as retail has them twice. Tried without closing the swap:
   queue declared last, the state test before or after the queue assignment, a while loop,
   one combined argument test (148 diff). 164808.c declares this function with
   (void *, void *, u32 *, u32, u32 *); a match would declare it with these types there. */
#include "structs/mp_dme_item.h"

/* A record of the session's own queue: the length at 0xA and the data at 0x14. */
typedef struct {
    u8 pad00[0xA];
    u16 length;
    u8 pad0c[8];
    u8 data[1];
} Record_166A40;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);

s32 func_00166A40(DmeEndpointState *ctx, DmeRemote *remote, void *buffer, u32 size, u32 *outSize) {
    DmeWriteCursor *queue;
    DmeBlock *node;
    DmePacketHeader *header;
    Record_166A40 *record;
    u32 length;
    u32 sequence;

    *outSize = 0;
    if (!ctx) {
        return 1;
    }
    if (!buffer) {
        return 1;
    }
    if (!size) {
        return 1;
    }
    if (!remote) {
        queue = &ctx->collection;
        node = func_00162300(queue);
        if (node && node->size) {
            record = (Record_166A40 *)func_00162610((u8 *)node);
            length = record->length;
            if (length >= size) {
                length = size;
            }
            *outSize = length;
            func_0011D380(buffer, record->data, length);
        done:
            func_001621E8(queue, node);
        }
        return 0;
    } else {
        queue = &remote->second;
        if (remote->state != 12) {
            return 4;
        }
        node = func_00162300(queue);
        while (node) {
            if (node->size) {
                header = (DmePacketHeader *)func_00162610((u8 *)node);
                if (header->flags & 4) {
                    if (header->sequence == remote->detail + 1 || remote->detail == 0) {
                        if (header->flags & 0x20) {
                            *outSize = header->length - 5 < size ? header->length - 5 : size;
                            func_0011D380(buffer, func_00162610((u8 *)node) + 0x11, *outSize);
                        } else {
                            *outSize = header->length < size ? header->length : size;
                            func_0011D380(buffer, func_00162610((u8 *)node) + 0xC, *outSize);
                        }
                        func_001621E8(queue, node);
                        sequence = header->sequence;
                        remote->detail = sequence;
                        if (sequence == -1) {
                            remote->detail = 0;
                        }
                        goto done;
                    }
                } else {
                    if (header->flags & 0x20) {
                        *outSize = header->length - 5 < size ? header->length - 5 : size;
                        func_0011D380(buffer, func_00162610((u8 *)node) + 0x11, *outSize);
                    } else {
                        *outSize = header->length < size ? header->length : size;
                        func_0011D380(buffer, func_00162610((u8 *)node) + 0xC, *outSize);
                    }
                    func_001621E8(queue, node);
                    goto done;
                }
            }
            node = node->next;
        }
        return 0;
    }
}
