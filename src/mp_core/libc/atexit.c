#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00118ED0 */
typedef struct ExitBlock_116FD0 {
    struct ExitBlock_116FD0 *next;
    s32 count;
    void (*handlers[32])(void);
} ExitBlock_116FD0;
typedef struct {
    u8 pad148[0x148];
    ExitBlock_116FD0 *exitList;
    ExitBlock_116FD0 firstBlock;
} ExitContext_116FD0;
extern void *mp_libc_context[];
extern void *func_0011C7B8(u32);
/* atexit: Register handler for normal exit. Return zero or -1 if a new block cannot be
 * allocated. */
s32 func_00118ED0(void (*handler)(void)) {
    ExitBlock_116FD0 *block;
    if ((block = ((ExitContext_116FD0 *)mp_libc_context[0])->exitList) == 0) {
        ((ExitContext_116FD0 *)mp_libc_context[0])->exitList = block = &((ExitContext_116FD0 *)mp_libc_context[0])->firstBlock;
    }
    /* Use the embedded block first. Prepend another 32 slots when it fills. */
    if (block->count >= 0x20) {
        if ((block = (ExitBlock_116FD0 *)func_0011C7B8(0x88)) == 0) {
            return -1;
        }
        block->count = 0;
        block->next = ((ExitContext_116FD0 *)mp_libc_context[0])->exitList;
        ((ExitContext_116FD0 *)mp_libc_context[0])->exitList = block;
    }
    block->handlers[block->count++] = handler;
    return 0;
}
/* localdecomp:end func_00118ED0 */

extern f64 func_00121E88(const char *, char **);

/* localdecomp:start func_00118F70 */
/* atof: Return the double parsed from text by strtod, discarding the end pointer. */
f64 func_00118F70(const char *text) {
    return func_00121E88(text, 0);
}
/* localdecomp:end func_00118F70 */

/* localdecomp:start func_00118F88 */
extern long func_001221D0(s32, s32, s32);
/* atoi: Parse text in base ten and return the result of strtol as an int. */
s32 func_00118F88(s32 text) {
    return func_001221D0(text, 0, 10);
}
/* localdecomp:end func_00118F88 */

extern long func_001221D0(s32, s32, s32);

/* localdecomp:start func_00118FB0 */
/* atol: Return the signed long parsed from decimal text, ignoring any trailing characters. */
long func_00118FB0(s32 text) {
    return func_001221D0(text, 0, 10);
}
/* localdecomp:end func_00118FB0 */
TEXT_FILL(1);
