#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011A6F0 */
extern void mp_exit(s32);
extern void *mp_libc_context[];
typedef struct AtexitBlock {
    struct AtexitBlock *next;
    s32 count;
    void (*handlers[32])(void);
} AtexitBlock;

typedef struct AtexitContext {
    u8 pad0[0x3C];
    void (*cleanup)(struct AtexitContext *);
    u8 pad40[0x148 - 0x40];
    AtexitBlock *exitList;
} AtexitContext;

/* exit */
/* exit: Run exit handlers in reverse registration order, clean up the streams and terminate
 * with status. Does not return. */
void func_0011A6F0(s32 status)
{
    AtexitBlock *block;
    s32 index;

    for (block = ((AtexitContext *)mp_libc_context[0])->exitList; block; block = block->next)
        for (index = block->count; --index >= 0;)
            (*block->handlers[index])();
    if (((AtexitContext *)mp_libc_context[0])->cleanup)
        (*((AtexitContext *)mp_libc_context[0])->cleanup)((AtexitContext *)mp_libc_context[0]);
    mp_exit(status);
}
/* localdecomp:end func_0011A6F0 */
TEXT_FILL(1);
