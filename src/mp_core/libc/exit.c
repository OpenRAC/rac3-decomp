#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011A6F0 */
extern void mp_exit(s32);
extern void *mp_libc_context[];
typedef struct ExitBlock_116FD0 {
    struct ExitBlock_116FD0 *next;
    s32 count;
    void (*handlers[32])(void);
} ExitBlock_116FD0;

typedef struct ExitContext_118670 {
    u8 pad0[0x3C];
    void (*cleanup)(struct ExitContext_118670 *);
    u8 pad40[0x148 - 0x40];
    ExitBlock_116FD0 *exitList;
} ExitContext_118670;

/* exit */
/* exit: Run exit handlers in reverse registration order, clean up the streams and terminate
 * with status. Does not return. */
void func_0011A6F0(s32 status)
{
    ExitBlock_116FD0 *block;
    s32 index;

    for (block = ((ExitContext_118670 *)mp_libc_context[0])->exitList; block; block = block->next)
        for (index = block->count; --index >= 0;)
            (*block->handlers[index])();
    if (((ExitContext_118670 *)mp_libc_context[0])->cleanup)
        (*((ExitContext_118670 *)mp_libc_context[0])->cleanup)((ExitContext_118670 *)mp_libc_context[0]);
    mp_exit(status);
}
/* localdecomp:end func_0011A6F0 */
TEXT_FILL(1);
