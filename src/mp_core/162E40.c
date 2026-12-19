#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00162E40();
/* --- end of declarations from other files --- */

typedef struct {
    u32 field00;
    s32 primary;
    s32 secondary;
    u8 pad0C[0x28];
} Entry;
typedef struct {
    u8 pad00[0x184];
    Entry *entries;
    u32 count;
} Context;

/* localdecomp:start func_00162E40 */
s32 func_00162E40(Context *ctx, u32 index, s32 *out) {
    *out = -1;
    if (ctx == 0) {
        return 2;
    }
    if (index >= ctx->count) {
        return 8;
    }

    if (ctx->entries[index].primary != 0) {
        *out = 0;
    } else if (ctx->entries[index].secondary != 0) {
        *out = 1;
    }
    return 0;
}
/* localdecomp:end func_00162E40 */
