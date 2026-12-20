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
/* localdecomp:start func_00162FD0 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 9 diffs: retail returns 2 for svc == 0 through an inline `jr $ra` and 0 with
 * `move $v0, $zero`, where this C keeps result = 2 in $t1 (early returns, a pinned result and the
 * permuter's forms give 9-29). Retail's instructions, with symbol names. */
#if 0 /* C version (9 diffs) */
s32 func_00162FD0(DmeService *svc, u32 *out)
{
    u32 i;
    s32 type;
    s32 result = 2;

    if (out != 0) {
        *out = -2;
        if (svc == 0) {
            return 2;
        }
        result = 0;
        for (i = 0; i < svc->count; i++) {
            type = svc->entries[i].type;
            if (type == 4 || type == 7) {
                *out = i;
                break;
            }
        }
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00162FD0\n"
    ".ent func_00162FD0\n"
    "func_00162FD0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	daddu $7, $4, $0\n"
    "	beqz $5, .L00163044\n"
    "	addiu $2, $0, 0x2\n"
    "	addiu $2, $0, -0x2\n"
    "	bnez $7, .L00162FF0\n"
    "	sw $2, 0x0($5)\n"
    "	jr $31\n"
    "	addiu $2, $0, 0x2\n"
    ".L00162FF0:\n"
    "	daddu $6, $0, $0\n"
    "	lw $8, 0x188($7)\n"
    ".L00162FF8:\n"
    "	sltu $2, $6, $8\n"
    "	beqz $2, .L00163044\n"
    "	daddu $2, $0, $0\n"
    "	sll $2, $6, 1\n"
    "	lw $3, 0x184($7)\n"
    "	addu $2, $2, $6\n"
    "	addiu $4, $0, 0x4\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $6\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $3\n"
    "	lw $3, 0x0($2)\n"
    "	beql $3, $4, .L00163040\n"
    "	sw $6, 0x0($5)\n"
    "	addiu $2, $0, 0x7\n"
    "	.word 0x5462FFF0\n" /* bnel $3, $2, .L00162FF8 -- raw so ee-as can't pad the short loop */
    "	addiu $6, $6, 0x1\n"
    "	sw $6, 0x0($5)\n"
    ".L00163040:\n"
    "	daddu $2, $0, $0\n"
    ".L00163044:\n"
    "	jr $31\n"
    "	nop\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00162FD0\n"
);
#endif
/* localdecomp:end func_00162FD0 */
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
