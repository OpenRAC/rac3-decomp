#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001661F8(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern s32 func_001661F8();
/* --- end of declarations from other files --- */

typedef struct {
    u32 first;
    u32 second;
} EndpointPair;
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);

/* localdecomp:start func_001661F8 */
s32 func_001661F8(DmeEndpointState *ctx, DmeRemote *entry, u32 *outFirst, u32 *outSecond) {
    DmeBlock *node;
    EndpointPair *pair;

    if (!ctx) {
        return 2;
    }

    if (entry) {
        *outFirst = entry->destination;
        *outSecond = entry->channel;
    } else {
        node = func_00162300(&ctx->collection);
        if (!node) {
            return 10;
        }
        pair = (EndpointPair *)func_00162610((u8 *)node);
        *outFirst = pair->first;
        *outSecond = pair->second;
    }
    return 0;
}
/* localdecomp:end func_001661F8 */
