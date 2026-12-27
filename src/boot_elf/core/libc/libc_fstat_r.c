#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/libc_fstat_r.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


/* localdecomp:start func_00118E18 */
extern s32 libc_glue_fstat();
extern s32 libc_errno[];
/* Gets the status of file descriptor fd into st. If the call fails and sets an error number,
   copies it into reent. */
s32 libc_fstat_r(s32 *reent, s32 fd, void *st) {
    s32 result;
    libc_errno[0] = 0;
    result = libc_glue_fstat(fd, st);
    if (result == -1 && libc_errno[0] != 0) {
        *reent = libc_errno[0];
    }
    return result;
}
/* localdecomp:end func_00118E18 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00118E74);
