#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011FEF8(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start signal_init_table */
typedef struct {
    u8 pad0[0x1D4];
    u32 *handlerTable;
} SignalStorage_11B0F8;
extern void *malloc_r();

/* signal_init_table: Allocate 32 signal handler slots in context on first use. Zero means
 * default handling. Return zero or -1 if allocation fails. */
s32 signal_init_table(SignalStorage_11B0F8 *context)
{
    s32 index;
    u32 *slot;

    if (context->handlerTable == 0) {
        context->handlerTable = malloc_r(context, 0x80);
        if (context->handlerTable == 0) {
            return -1;
        }
        slot = context->handlerTable + 31;
        for (index = 31; index >= 0; index--) {
            *slot-- = 0;
        }
    }
    return 0;
}
/* localdecomp:end signal_init_table */

/* localdecomp:start raise_r */
typedef void (*SigFn_11B168)(s32);
typedef struct {
    s32 error;
    u8 pad4[0x1D0];
    SigFn_11B168 *handlers;
} SignalContext_11B168;
extern s32 signal_init_table();
extern s32 getpid_r(void *);
extern s32 kill_r(s32 *, s32, s32);
/* raise_r: Deliver signalNumber in state. Return zero when handled or ignored, the system
 * result for default handling, -1 on setup failure or invalid number, and one for the error
 * sentinel. */
s32 raise_r(void *state, s32 signalNumber) {
    SignalContext_11B168 *context = state;
    SigFn_11B168 handler;
    if (signalNumber < 0 || signalNumber >= 32) {
        context->error = 22;
        return -1;
    }
    if (context->handlers == 0) {
        if (signal_init_table((SignalStorage_11B0F8 *)context)) {
            return -1;
        }
    }
    handler = context->handlers[signalNumber];
    if (handler == (SigFn_11B168)0) {
        return kill_r((s32 *)context, getpid_r(context), signalNumber);
    } else if (handler == (SigFn_11B168)1) {
        return 0;
    } else if (handler == (SigFn_11B168)-1) {
        context->error = 22;
        return 1;
    } else {
        /* Reset the slot before calling the one shot handler. */
        context->handlers[signalNumber] = (SigFn_11B168)0;
        handler(signalNumber);
        return 0;
    }
}
/* localdecomp:end raise_r */

/* localdecomp:start func_0011FEF8 */
extern void *mp_libc_context[];
extern s32 raise_r(void *, s32);
/* raise: Raise signalNumber in the active context. This entry discards the delivery result. */
void func_0011FEF8(s32 signalNumber) {
    raise_r(mp_libc_context[0], signalNumber);
}
/* localdecomp:end func_0011FEF8 */

LINKER_REMNANT("asm/mp_core/remnants", func_0011FF18);
