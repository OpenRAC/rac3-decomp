#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124D78 */
/* Copies n bytes from src to dst one byte at a time and returns 0. */
s32 exit_kCopy(u8 *dst, u8 *src, u32 n) {
    u32 i = 0;
    u32 more;
    if (n != 0) {
        do {
            u8 byte_value = *src;
            i++;
            src++;
            more = i < n;
            *dst = byte_value;
            dst++;
        } while (more);
    }
    return 0;
}
/* localdecomp:end func_00124D78 */
