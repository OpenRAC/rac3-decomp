#include "common.h"
#include "names/i5bootn.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00800158 */
extern void exit_with_tlb_reset_i5bootn(int);
/*
 * Ends the loader with `code`. Sony 2.9-ee library code (sibling call): _exit() hands its status
 * to `exit_with_tlb_reset_i5bootn`.
 */
void kernel_exit_i5bootn(int code) {
    exit_with_tlb_reset_i5bootn(code);
}
/* localdecomp:end func_00800158 */
