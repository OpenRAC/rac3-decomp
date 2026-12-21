#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void * mp_libc_context;

/* localdecomp:start libc_context_slot */
/* libc_context_slot: Return the address of the active runtime pointer. System stubs also use
 * this address as their error slot. */
void * libc_context_slot(void) {
    return mp_libc_context;
}
/* localdecomp:end libc_context_slot */
TEXT_FILL(1);
