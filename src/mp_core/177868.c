#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern PeerRoom *func_00177868(PeerState *ctx);
/* --- end of declarations from other files --- */

extern void *func_00177330(s32 *, s32);
extern s32 func_0017A9E8(u32 *);

/* localdecomp:start func_00177868 */
PeerRoom *func_00177868(PeerState *ctx) {
    PeerRoom *result = 0;

    if (ctx->current > 0) {
        result = func_00177330((s32 *)ctx, ctx->current);
        if (result && !ctx->active) {
            if (func_0017A9E8((u32 *)result))
                result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_00177868 */
