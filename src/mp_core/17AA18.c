#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017AA18(PeerRoom *);
/* --- end of declarations from other files --- */

extern s32 func_00177CA0(const u32 *, u32 *);
extern u32 func_00175F58(const u32 *);
extern s32 func_0017BAC8(void *);
extern s32 func_0017BAD0(void *);
extern s32 func_0017B778(void *);

/* localdecomp:start func_0017AA18 */
void func_0017AA18(PeerRoom *ctx) {
    u32 mask = 0xFFFF;
    s32 i;
    void *status;
    s32 current;

    func_00177CA0((u32 *)ctx->transport, &mask);
    for (i = 0; i < ctx->count; ++i) {
        if (ctx->entries[i].flags == 2)
            break;
    }
    if (i >= ctx->count) {
        ctx->active = 0;
        return;
    }
    status = (void *)func_00175F58((u32 *)ctx->transport);
    current = func_0017BAC8(status);
    if (func_0017BAD0(status) >= current &&
        func_0017B778(&ctx->chain) > (s32)((u32)current + 1U)) {
        ctx->active = 0;
        return;
    }
    ctx->active = 1;
}
/* localdecomp:end func_0017AA18 */
