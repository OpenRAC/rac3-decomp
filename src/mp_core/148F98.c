#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00148E98(void *, void *, s32 *, s32);
extern s32 func_00148E80(void *, s32 *, s32 *, s32);
extern s32 func_00148F78(void *, void *, s32, void *);
extern s32 func_00148E80(void *, s32 *, s32 *, s32);
extern s32 func_00148F78(void *, void *, s32, void *);

/* localdecomp:start func_00148F98 */
s32 func_00148F98(void *port, void *slot, s32 *value, s32 mode, void *arg) {
    s32 result;

    result = func_00148E98(port, slot, value, mode);
    if (result < 0) {
        result = func_00148E80(port, slot, value, mode);
        if (result < 0) {
            return result;
        }
    }
    result = func_00148F78(port, slot, *value, arg);
    if (result < 0) {
        return result;
    }
    return 0;
}
/* localdecomp:end func_00148F98 */

/* localdecomp:start func_00149030 */
s32 func_00149030(void *a0, void *a1, s32 *a2, s32 a3, void *a4) {
    s32 ret;

    ret = func_00148E80(a0, a1, a2, a3);
    if (ret < 0) {
        return ret;
    }
    ret = func_00148F78(a0, a1, *a2, a4);
    if (ret < 0) {
        return ret;
    }
    return 0;
}
/* localdecomp:end func_00149030 */
