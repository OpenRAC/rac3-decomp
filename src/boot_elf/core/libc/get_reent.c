#include "common.h"
#include "names/boot_elf.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];


/* localdecomp:start func_00118660 */
/*
 * Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an unsized array
 * (never small data) and read at offset 0.
 */


/*
 * Returns the C library's state (`struct _reent`). Returns the global pointer stored at
 * `libc_impure_ptr`.
 */
void *get_reent(void) {
    return libc_impure_ptr[0];
}
/* localdecomp:end func_00118660 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011866C);
