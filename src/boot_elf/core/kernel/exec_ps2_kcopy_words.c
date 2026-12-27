#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124C08 */
/* Copies n bytes from src to dst a word at a time, ignoring any remainder below 4 bytes. Returns
   0. */
s32 exec_ps2_kcopy_words(s32 *dst, s32 *src, u32 n) {
    u32 i = 0;
    n >>= 2;
    if (n != 0) {
        do {
            s32 word = src[0];
            i++;
            src++;
            dst[0] = word;
            dst++;
        } while (i < n);
    }
    return 0;
}
/* localdecomp:end func_00124C08 */
