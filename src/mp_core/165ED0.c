#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165FE8(DmeEndpointState *, DmeEndpointOptions *);
extern s32 func_00166100(DmeEndpointState *, u32 *, s32 *);
extern s32 func_00165ED0(void *, DmeRemote *, s32, u32 *, u32 *, u32 *);
extern s32 func_00165ED0();
extern s32 func_00165FE8();
extern s32 func_00166100();
/* --- end of declarations from other files --- */

extern DmeRequest *D_001A2A80;
extern s32 D_001A2A84;
extern s32 func_00156200(DmeRequest **, DmeItem *, u32);
extern s32 func_00157298(DmeRequest *, u32);
extern void func_00169D20(DmeRequest *, s32, s32, s32, s32, void *);
extern s32 func_00156EE0(DmeRequest *, u32, u32, void (*)(DmeRequest *, s32, s32, s32, s32, void *), void *);

extern s32 func_00156E70(DmeRequest *, u32 *, u32 *);
extern s32 func_00166198(void *, u32 *, s32 *);

/* localdecomp:start func_00165ED0 */
s32 func_00165ED0(void *context, DmeRemote *info, s32 index, u32 *total, u32 *current, u32 *percent) {
    if (!context) {
        return 2;
    }
    if (!info) {
        return 3;
    }
    if (info->state != 12) {
        return 3;
    }
    if (index == 0) {
        if (total)
            *total = info->first.size;
        if (current)
            *current = info->first.used;
        if (percent) {
            *percent = info->first.used * 100 / info->first.size;
            if (*percent > 100)
                *percent = 100;
        }
        return 0;
    }
    if (index != 1) {
        return 1;
    }
    if (total)
        *total = info->second.size;
    if (current)
        *current = info->second.used;
    if (percent) {
        *percent = info->second.used * 100 / info->second.size;
        if (*percent > 100)
            *percent = 100;
    }
    return 0;
}
/* localdecomp:end func_00165ED0 */

/* localdecomp:start func_00165FE8 */
s32 func_00165FE8(DmeEndpointState *ctx, DmeEndpointOptions *req) {
    s32 shared = 0;

    if (ctx == 0) {
        return 2;
    }
    if (ctx->active != 0) {
        return 15;
    }

    if (ctx->slot.index < 8) {
        ctx->request = D_001A2A80;
        shared = 1;
    }

    if (ctx->request == 0) {
        if (func_00156200(&ctx->request, ctx->handle, ctx->port) != 0) {
            return 15;
        }
        if (func_00157298(ctx->request, ctx->config) != 0) {
            return 15;
        }
    }

    if (shared)
        D_001A2A80 = ctx->request;

    if (!D_001A2A84 || !shared) {
        if (func_00156EE0(ctx->request, req->first, req->second, func_00169D20, ctx) != 0) {
            return 15;
        }
        if (shared)
            D_001A2A84 = 1;
    }

    ctx->active = 1;
    return 0;
}
/* localdecomp:end func_00165FE8 */

/* localdecomp:start func_00166100 */
s32 func_00166100(DmeEndpointState *ctx, u32 *address, s32 *port) {
    if (ctx == 0) {
        return 2;
    }
    if (ctx->request != 0) {
        if (func_00156E70(ctx->request, address, (u32 *)port) == 0) {
            return 0;
        }
        return func_00166198(ctx, address, port);
    }
    return func_00166198(ctx, address, port);
}
/* localdecomp:end func_00166100 */
