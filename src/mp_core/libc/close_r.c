#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start close_r */
extern s32 mp_system_errno;
/* close_r: Close descriptor and return the system result. On failure copy a nonzero system
 * error into the caller's error slot. */
s32 close_r(s32 *errorSlot, s32 descriptor) {
    extern s32 console_close_stub(s32);
    s32 result;
    mp_system_errno = 0;
    result = console_close_stub(descriptor);
    if (result == -1 && mp_system_errno != 0) {
        *errorSlot = mp_system_errno;
    }
    return result;
}
/* localdecomp:end close_r */
