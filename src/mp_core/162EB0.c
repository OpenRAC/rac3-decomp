#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00162EB0();
extern s32 func_00162F70();
extern s32 func_00162FD0();
extern s32 func_00163050();
/* --- end of declarations from other files --- */

extern s32 func_001661F8(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern s32 func_00166198(void *, u32 *, s32 *);
extern s32 func_00166100(DmeEndpointState *, u32 *, s32 *);
extern s32 func_00165ED0(void *, DmeRemote *, s32, u32 *, u32 *, u32 *);

/* localdecomp:start func_00162EB0 */
s32 func_00162EB0(DmeService *svc, u32 index, s32 which, u32 *outFirst, u32 *outSecond)
{
    if (svc == 0) {
        return 2;
    }
    if (index >= svc->count) {
        return 8;
    }
    if (which == 0) {
        if (svc->entries[index].first != 0) {
            if (func_001661F8(svc->context, svc->entries[index].first, outFirst, outSecond) != 0) {
                return 7;
            }
        } else {
            *outFirst = svc->entries[index].valueA;
            *outSecond = svc->entries[index].valueB;
        }
    } else if (which == 1) {
        if (svc->entries[index].second != 0) {
            if (func_001661F8(svc->context, svc->entries[index].second, outFirst, outSecond) != 0) {
                return 7;
            }
        } else {
            *outFirst = svc->entries[index].valueA;
            *outSecond = svc->entries[index].valueB;
        }
    } else {
        return 2;
    }
    return 0;
}
/* localdecomp:end func_00162EB0 */
/* localdecomp:start func_00162F70 */
s32 func_00162F70(DmeService *svc, s32 which, u32 *address, s32 *port)
{
    if (svc == 0) {
        return 2;
    }
    if (which == 0) {
        if (func_00166198(svc->context, address, port) != 0) {
            return 7;
        }
    } else if (which == 1) {
        if (func_00166100(svc->context, address, port) != 0) {
            return 7;
        }
    } else {
        return 2;
    }
    return 0;
}
/* localdecomp:end func_00162F70 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00162FD0);
/* localdecomp:start func_00163050 */
s32 func_00163050(DmeService *ctx, u32 *y0Out, u32 *y1Out, u32 *rate0, u32 *rate1)
{
    u32 x = 0;
    u32 y = 0;
    u32 extra = 0;
    u32 x0 = 0;
    u32 y0 = 0;
    u32 x1 = 0;
    u32 y1 = 0;
    u32 i;
    DmePeerRef *ref;

    if (!ctx) {
        return 2;
    }
    if (!y0Out) {
        return 2;
    }
    if (!y1Out) {
        return 2;
    }
    if (!rate0) {
        return 2;
    }
    if (!rate1) {
        return 2;
    }

    *y1Out = 0;
    *y0Out = 0;
    *rate1 = 0;
    *rate0 = 0;

    ref = ctx->entries;
    for (i = 0; i < ctx->count; i++, ref++) {
        if (ref->first != 0) {
            if (func_00165ED0(ctx->context, ref->first, 0, &x, &y, &extra) != 0) {
                return 0;
            }
            x0 += x;
            y0 += y;
            if (func_00165ED0(ctx->context, ref->first, 1, &x, &y, &extra) != 0) {
                return 0;
            }
            x1 += x;
            x1 += y;
        }
        if (ref->second != 0) {
            if (func_00165ED0(ctx->context, ref->second, 0, &x, &y, &extra) != 0) {
                return 0;
            }
            x0 += x;
            y0 += y;
            if (func_00165ED0(ctx->context, ref->second, 1, &x, &y, &extra) != 0) {
                return 0;
            }
            x1 += x;
            x1 += y;
        }
    }

    *y0Out = y0;
    *y1Out = y1;
    if (x0 != 0) {
        *rate0 = y0 / x0 * 100;
    } else {
        *rate0 = 0;
    }
    if (x1 != 0) {
        *rate1 = y1 / x1 * 100;
    } else {
        *rate1 = 0;
    }
    return 0;
}
/* localdecomp:end func_00163050 */
