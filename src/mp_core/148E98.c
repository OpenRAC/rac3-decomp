#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00148AB0(void *, s32 *, void *, s32);
extern s32 func_00148B40(void *, void *, s32, s32, void *, u32);

/* localdecomp:start func_00148E98 */
s32 func_00148E98(void *a0, void *a1, s32 *a2, s32 unused) {
    s32 list[256];
    u32 flags;
    s32 n;
    s32 i;

    n = func_00148AB0(a0, a1, list, 256);
    if (n < 0) {
        return -1;
    }
    if (n == 0) {
        return -2;
    }
    for (i = 0; i < n; i++) {
        if (func_00148B40(a0, a1, list[i], 8, &flags, 4) < 0) {
            return -1;
        }
        if (flags & 2) {
            break;
        }
    }
    if (i == n) {
        return -2;
    }
    *a2 = list[i];
    return 0;
}
/* localdecomp:end func_00148E98 */
