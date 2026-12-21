#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sbrk_r */
extern s32 mp_system_errno;
/* sbrk_r: Move the program break by increment bytes. Return the previous break or -1 and copy
 * any system error into errorSlot. */
s32 sbrk_r(s32 *errorSlot, s32 increment) {
    extern s32 func_00126958(s32);
    s32 previousBreak;
    mp_system_errno = 0;
    previousBreak = func_00126958(increment);
    if (previousBreak == -1 && mp_system_errno != 0) {
        *errorSlot = mp_system_errno;
    }
    return previousBreak;
}
/* localdecomp:end sbrk_r */
