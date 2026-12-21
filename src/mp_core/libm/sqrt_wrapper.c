#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sqrt_wrapper */
extern s32 func_00134598(void);
/* sqrt_wrapper: Forward to the square root routine. Level 39 supplies a double and uses a
 * double result despite the unused pointer and integer return declared here. */
s32 sqrt_wrapper(void *unused)
{
    return func_00134598();
}
/* localdecomp:end sqrt_wrapper */
TEXT_FILL(1);
