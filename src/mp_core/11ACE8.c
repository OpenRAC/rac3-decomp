#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011ACE8(void *);
/* --- end of declarations from other files --- */

extern void func_0011ACC0(void *);
extern void func_0011AAF0(StdioFile *, s32, s32, void *);

/* localdecomp:start func_0011ACE8 */
void func_0011ACE8(void *ptr) {
    StdioState *state = ptr;

    state->cleanup = func_0011ACC0;
    state->initialized = 1;
    func_0011AAF0(&state->files[0], 4, 0, state);
    func_0011AAF0(&state->files[1], 9, 1, state);
    func_0011AAF0(&state->files[2], 10, 2, state);
    state->glue.next = 0;
    state->glue.entries = &state->files[0];
    state->glue.capacity = 3;
}
/* localdecomp:end func_0011ACE8 */
TEXT_FILL(1);
