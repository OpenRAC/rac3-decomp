#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011E6B0(void *, const char *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011E6B0 */
extern s32 D_0023FFD0[];
s32 func_0011E6B0(void *ptr, const char *path, s32 flags, s32 mode) {
    extern s32 func_00126920(const char *, s32, s32);
    s32 r;
    D_0023FFD0[0] = 0;
    r = func_00126920(path, flags, mode);
    if (r == -1 && D_0023FFD0[0] != 0) {
        *(s32 *)ptr = D_0023FFD0[0];
    }
    return r;
}
/* localdecomp:end func_0011E6B0 */
