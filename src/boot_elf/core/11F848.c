#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011F848 */
extern void func_0011F720(void *, void *);
/* Writes back the data cache for the address range start to end, rounding both down to 64-byte
   lines. */
void func_0011F848(void *start, void *end) {
    func_0011F720((void *)((u32)start & ~0x3F), (void *)((u32)end & ~0x3F));
}
/* localdecomp:end func_0011F848 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011F85C);
