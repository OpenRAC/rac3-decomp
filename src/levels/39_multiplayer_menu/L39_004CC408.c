#include "common.h"

/* localdecomp:start func_L39_004CC408 */
s32 func_L39_004EEFF0(s32, s32);
/* sk_pop: Remove and return the last item of stack or null if empty. */
s32 func_L39_004CC408(s32 *stack) {
    s32 count;

    if ((stack == 0) || (count = *stack, (count <= 0))) {
        return 0;
    }
    return func_L39_004EEFF0((s32) stack, count - 1);
}
/* localdecomp:end func_L39_004CC408 */
