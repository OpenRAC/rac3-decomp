#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start iop_free_wrapper */
extern s32 * iop_free();
/* iop_free_wrapper: Forward to the IOP free routine. Level 39 supplies an address and checks
 * the result even though this matched wrapper declares neither. */
void iop_free_wrapper(void) {
    iop_free();
}
/* localdecomp:end iop_free_wrapper */
