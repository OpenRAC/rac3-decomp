#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 getpid_r(void *);
extern s32 kill_r(s32 *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start kill_r */
extern s32 console_signal(s32, s32);
extern s32 mp_system_errno[];
/* kill_r: Send signalNumber to process. Return the system result and update errorSlot if
 * delivery failed with an error. */
s32 kill_r(s32 *errorSlot, s32 process, s32 signalNumber) {
    s32 result;
    mp_system_errno[0] = 0;
    result = console_signal(process, signalNumber);
    if (result == -1 && mp_system_errno[0] != 0) {
        *errorSlot = mp_system_errno[0];
    }
    return result;
}
/* localdecomp:end kill_r */

/* localdecomp:start getpid_r */
extern s32 console_process_id(void);
/* getpid_r: Return the system process identifier for default signal delivery. The context is
 * unused. */
s32 getpid_r(void *unusedContext)
{
    return console_process_id();
}
/* localdecomp:end getpid_r */
TEXT_FILL(1);
