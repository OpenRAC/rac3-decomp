#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00148508(void *, s32, void *, s32, s32);

/* localdecomp:start func_00148D70 */
s32 func_00148D70(void *handle, s32 *value) {
    if (func_00148508(handle, 30, value, 0, 4) < 0) {
        return -542;
    }
    return *value;
}
/* localdecomp:end func_00148D70 */

/* localdecomp:start func_00148DB0 */
s32 func_00148DB0(void *handle, s32 *value) {
    if (func_00148508(handle, 31, value, 0, 4) < 0) {
        return -542;
    }
    return *value;
}
/* localdecomp:end func_00148DB0 */
