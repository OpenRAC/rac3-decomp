#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern DmeRemote *func_001692E0(DmeEndpointState *table, DmePeerInfo *owner, u32 keyA, u32 keyB);
extern s32 func_00169220(DmeEndpointState *ctx, const void *header, u32 first, u32 second, const void *payload, u32 size);
/* --- end of declarations from other files --- */

extern void *func_0011D380(void *, const void *, u32);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);

/* localdecomp:start func_00169220 */
s32 func_00169220(DmeEndpointState *ctx, const void *header, u32 first, u32 second, const void *payload, u32 size) {
    u32 prefix[2];
    u8 *packet;
    u32 length;
    DmeBlock *handle;

    prefix[0] = first;
    prefix[1] = second;
    packet = ctx->buffer;
    __builtin_memcpy(packet, prefix, sizeof(prefix));
    __builtin_memcpy(packet + 8, header, 12);
    length = 20;
    func_0011D380(packet + length, payload, size);
    length += size;
    handle = func_00162338(&ctx->collection);
    if (handle == 0) {
        return 10;
    }
    return func_00161F78(&ctx->collection, handle, packet, length) != 0 ? 10 : 0;
}
/* localdecomp:end func_00169220 */

/* localdecomp:start func_001692E0 */
DmeRemote *func_001692E0(DmeEndpointState *table, DmePeerInfo *owner, u32 keyA, u32 keyB) {
    DmeRemote *candidate = 0;
    DmeRemote *p;
    u32 i;
    u32 type;
    u32 id;
    u32 primary;
    u32 secondary;

    if (!table) {
        return 0;
    }

    p = table->entries;
    for (i = 0; i < table->count; ++i, ++p) {
        type = p->state;
        if (type && keyA == p->destination && keyB == p->channel) {
            id = owner->id;
            primary = p->value;
            if (id == primary) {
                return p;
            }
            secondary = p->alternate;
            if (id == secondary) {
                return p;
            }
            if (type - 8U < 2U && (!id || !primary))
                candidate = p;
            if (type - 11U < 2U && !secondary) {
                p->alternate = id;
                return p;
            }
        }
    }
    return candidate;
}
/* localdecomp:end func_001692E0 */
