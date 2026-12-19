#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165E58();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00165E58 */
s32 func_00165E58(void *handle, s32 *info, s32 which, s32 *out)
{
    *out = 0;
    if (handle == 0) {
        return 2;
    }
    if (info == 0) {
        return 3;
    }
    if (info[0] != 12) {
        return 3;
    }
    if (which == 0) {
        *out = info[6];
        return 0;
    }
    if (which == 1) {
        *out = info[12];
        return 0;
    }
    return 1;
}
/* localdecomp:end func_00165E58 */
