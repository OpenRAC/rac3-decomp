#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 fstat_r(s32 *, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start fstat_r */
extern s32 console_stat();
extern s32 mp_system_errno[];
/* fstat_r: Request status for descriptor. Return the system result and copy any error into
 * errorSlot on failure. */
s32 fstat_r(s32 *errorSlot, s32 descriptor, void *status) {
    s32 result;
    mp_system_errno[0] = 0;
    result = console_stat(descriptor, status);
    if (result == -1 && mp_system_errno[0] != 0) {
        *errorSlot = mp_system_errno[0];
    }
    return result;
}
/* localdecomp:end fstat_r */
TEXT_FILL(1);
