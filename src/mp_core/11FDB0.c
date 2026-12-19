#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011FDB0 */
typedef struct {
    u8 pad0[0x1D4];
    u32 *freelist;
} R_11B0F8;
extern void *func_0011CAB0();

s32 func_0011FDB0(R_11B0F8 *r)
{
    s32 i;
    u32 *p;

    if (r->freelist == 0) {
        r->freelist = func_0011CAB0(r, 0x80);
        if (r->freelist == 0) {
            return -1;
        }
        p = r->freelist + 31;
        for (i = 31; i >= 0; i--) {
            *p-- = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_0011FDB0 */

/* localdecomp:start func_0011FE20 */
typedef void (*SigFn_11B168)(s32);
typedef struct {
    s32 err;
    u8 pad4[0x1D0];
    SigFn_11B168 *sig_func;
} Reent_11B168;
extern s32 func_0011FDB0();
extern s32 func_0011FF88(void *);
extern s32 func_0011FF28(s32 *, s32, s32);
s32 func_0011FE20(void *p, s32 sig) {
    Reent_11B168 *reent = p;
    SigFn_11B168 func;
    if (sig < 0 || sig >= 32) {
        reent->err = 22;
        return -1;
    }
    if (reent->sig_func == 0) {
        if (func_0011FDB0((R_11B0F8 *)reent)) {
            return -1;
        }
    }
    func = reent->sig_func[sig];
    if (func == (SigFn_11B168)0) {
        return func_0011FF28((s32 *)reent, func_0011FF88(reent), sig);
    } else if (func == (SigFn_11B168)1) {
        return 0;
    } else if (func == (SigFn_11B168)-1) {
        reent->err = 22;
        return 1;
    } else {
        reent->sig_func[sig] = (SigFn_11B168)0;
        func(sig);
        return 0;
    }
}
/* localdecomp:end func_0011FE20 */
