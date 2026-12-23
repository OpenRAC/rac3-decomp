#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004CC408 */
s32 sk_delete(s32, s32);
/* sk_pop: Remove and return the last item of stack or null if empty. */
s32 sk_pop(s32 *stack) {
    s32 count;

    if ((stack == 0) || (count = *stack, (count <= 0))) {
        return 0;
    }
    return sk_delete((s32) stack, count - 1);
}
/* localdecomp:end func_L39_004CC408 */
