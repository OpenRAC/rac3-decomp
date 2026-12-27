#include "common.h"
#include "names/boot_elf.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern s32 libc_fprintf(void *, char *, ...);


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


/* localdecomp:start func_00118950 */
extern s32 libc_vfiprintf();
/* Writes formatted text to stream fp and returns the result of the formatting routine. */
s32 libc_fprintf(void *fp, char *fmt, ...) {
    return libc_vfiprintf(fp, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
}
/* localdecomp:end func_00118950 */

LINKER_REMNANT("asm/boot_elf/remnants", func_001189A4);

LINKER_REMNANT("asm/boot_elf/remnants", func_001189A8);
