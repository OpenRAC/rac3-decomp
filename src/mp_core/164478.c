#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00164478(DmeService *ctx, DmeRemote *peer, s32 arg);
/* --- end of declarations from other files --- */

extern s32 func_001661F8(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern s32 func_001646B0(DmeService *, DmeRemote *);
extern void func_00166490(DmeEndpointState *, DmeRemote *);
extern void func_00165400(DmeService *, DmeRemote *, s32);

/* localdecomp:start func_00164478 */
void func_00164478(DmeService *ctx, DmeRemote *peer, s32 arg) {
    u32 valueA;
    u32 valueB;
    s32 index;

    if (func_001661F8(ctx->context, peer, &valueA, &valueB) == 0) {
        index = func_001646B0(ctx, peer);
        if (index == -2) {
            func_00166490(ctx->context, peer);
        } else if (peer == ctx->entries[index].first) {
            ctx->entries[index].valueA = valueA;
            ctx->entries[index].valueB = valueB;
            if (ctx->entries[index].second == 0) {
                func_00165400(ctx, peer, arg);
            } else {
                func_00166490(ctx->context, peer);
                ctx->entries[index].first = 0;
            }
        } else if (peer == ctx->entries[index].second) {
            ctx->entries[index].valueA = valueA;
            ctx->entries[index].valueB = valueB;
            if (ctx->entries[index].first == 0) {
                func_00165400(ctx, peer, arg);
            } else {
                func_00166490(ctx->context, peer);
                ctx->entries[index].second = 0;
            }
        }
    }
}
/* localdecomp:end func_00164478 */
