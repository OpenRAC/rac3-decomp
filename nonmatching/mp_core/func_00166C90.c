/* Near miss of func_00166C90 (src/mp_core/166A40.c, whose other function func_00166A40 is
   still assembly). Committed flags of 166A40.c (-O2 -G8 -fopt-stack -mno-check-zero-division):
   52 diff (tools/check.py --target mp_core). Both functions of the file are ee-gcc 2.96 code
   (daddu moves, beql, no $gp, $ra saved last): with @ee296 @newas -O2 -G0 on the line this
   C gives 14 diff. The flags line was not changed, as the function does not match either way.
   What differs (@ee296): max and remote are in $s1/$s2 where retail has $s2/$s1, and the
   `move $a0, $s3` (out) is scheduled after the sltu in the shared copy block, where retail
   sets $a0 in each path and shares the tail from the sltu. Each path with its own copy code
   gives 44 (cross-jumping keeps the other copy); `*outLength = length` inside the call 14; a
   ternary 22. The file needs structs/mp_dme_item.h for this C. */
#include "structs/mp_dme_item.h"

typedef struct {
    u8 pad00[0xA];
    u16 length;
    u8 pad0C[8];
} DmeLongHeader;

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);
extern void *func_0011D380(void *, const void *, u32);

s32 func_00166C90(DmeEndpointState *ctx, DmeRemote *remote, u8 *out, u32 max, u32 *outLength)
{
    DmeBlock *block;
    DmePacketHeader *header;
    u8 *packet;
    u8 *data;
    u32 length;

    *outLength = 0;
    if (ctx == 0) {
        return 1;
    }
    if (out == 0) {
        return 1;
    }
    if (max == 0) {
        return 1;
    }
    if (remote == 0) {
        block = func_00162300(&ctx->collection);
        if (block == 0 || block->size == 0) {
            return 0;
        }
        packet = func_00162610((u8 *)block);
        data = packet + sizeof(DmeLongHeader);
        length = ((DmeLongHeader *)packet)->length;
        goto copy;
    } else {
        if (remote->state != 0xC) {
            return 4;
        }
        for (block = func_00162300(&remote->second); block != 0; block = block->next) {
            if (block->size == 0) {
                continue;
            }
            header = (DmePacketHeader *)func_00162610((u8 *)block);
            if (!(header->flags & 4) || header->sequence == remote->detail + 1 || remote->detail == 0) {
                data = (u8 *)(header + 1);
                length = header->length;
            copy:
                if (length >= max) {
                    length = max;
                }
                *outLength = length;
                func_0011D380(out, data, length);
                return 0;
            }
        }
        return 0;
    }
}
