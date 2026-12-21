#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start fmod_wrapper */
extern s32 func_00133228(void);
/* fmod_wrapper: Forward to the double remainder routine and return its result. The matched
 * declaration leaves the pointer unused and omits the floating operands. */
s32 fmod_wrapper(void *unused)
{
    return func_00133228();
}
/* localdecomp:end fmod_wrapper */
TEXT_FILL(1);
