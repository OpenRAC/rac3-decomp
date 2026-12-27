#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124ED0 */
/* Resets the TLB mapping. */
void reset_tlb() {
    InitTLB();
}
/* localdecomp:end func_00124ED0 */
