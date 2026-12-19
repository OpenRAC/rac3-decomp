/* PAL mp_core near miss for src/mp_core/19B608.c, flags `-O2 -G8 -fopt-stack -mno-check-zero-division`
 * (the file's). 8 differing words (tools/check.py): $s0 and $s1 swapped (retail keeps
 * `ready` in $s0 and the constant 1 in $s1). Tried: the store order, a chained store,
 * u32 *ready, a `one` local, a result variable, the nested form of func_0019B9D0 (8 to
 * 24 words). An older draft reported a match by assigning an uninitialized value. */
#include "common.h"

extern s32 D_002416B8;
extern s32 D_002416BC;
extern s32 func_0018F530(s32 handle);

s32 func_0019B928(s32 *ready) {
    *ready = 0;
    if (D_002416B8 == -1) {
        return 1;
    }
    if (D_002416BC == 1) {
        return 0;
    }
    if (func_0018F530(D_002416B8) == 0) {
        D_002416BC = *ready = 1;
        return 0;
    }
    return 1;
}
