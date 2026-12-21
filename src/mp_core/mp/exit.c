#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_exit(s32) __attribute__((noreturn));
extern void mp_exit(s32);
/* --- end of declarations from other files --- */

extern void runtime_exit(s32);

/* localdecomp:start mp_exit */
/* mp_exit: Forward status to the program termination routine. This entry does not return. */
void mp_exit(s32 status) {
    runtime_exit(status);
}
/* localdecomp:end mp_exit */
