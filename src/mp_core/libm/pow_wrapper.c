#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start pow_wrapper */
extern s32 func_00133648(void);
/* pow_wrapper: Forward to the power routine. Level 39 passes two doubles and uses the double
 * result. This matched signature exposes only an unused pointer and an integer return. */
s32 pow_wrapper(void *unused)
{
    return func_00133648();
}
/* localdecomp:end pow_wrapper */
TEXT_FILL(1);
