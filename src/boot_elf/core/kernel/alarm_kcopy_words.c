#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124F70 */
/* Copies n bytes from s to d a word at a time and returns 0. */
long alarm_kcopy_words(u32 *dst, u32 *src, u32 n) {
    s32 i;
    n = n >> 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}
/* localdecomp:end func_00124F70 */
