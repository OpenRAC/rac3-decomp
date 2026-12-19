#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00152768(void);

/* localdecomp:start func_00165910 */
/* Waits until func_00152768 returns non-zero, and returns that value. */
s32 func_00165910(void) {
    s32 value;

    while (!(value = func_00152768())) {
    }
    return value;
}
/* localdecomp:end func_00165910 */
