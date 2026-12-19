#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00148508(void *, s32, void *, s32, s32);

/* localdecomp:start func_00148A68 */
s32 func_00148A68(void *handle, s32 *args, s32 first, s32 second) {
    args[0] = first;
    args[1] = second;
    if (func_00148508(handle, 15, args, 8, 4) < 0) {
        return -542;
    }
    return args[0];
}
/* localdecomp:end func_00148A68 */
