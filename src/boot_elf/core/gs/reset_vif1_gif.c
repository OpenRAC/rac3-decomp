#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_0012A950);

/* localdecomp:start func_0012A9F0 */
/* Busy-waits until the graphics paths are idle: the VIF1 and GIF DMA channels, VIF1, VU1 and the
   GIF. Returns 0. */
s32 WaitGsPathsIdle(void) {
    s32 busy;
    do {
        u32 vpu_status;
        busy = 0;
        if (*(volatile u32 *)0x10009000 & 0x100) {
            busy = 1;
        }
        if (*(volatile u32 *)0x1000A000 & 0x100) {
            busy |= 2;
        }
        if (*(volatile u32 *)0x10003C00 & 3) {
            busy |= 4;
        }
        __asm__ __volatile__(".set push\n\t.set noreorder\n\tcfc2.ni %0, $vi29\n\t.set pop" : "=r"(vpu_status));
        if (vpu_status & 0x100) {
            busy |= 8;
        }
        if (*(volatile u32 *)0x10003020 & 0xC00) {
            busy |= 0x10;
        }
    } while (busy != 0);
    return 0;
}
/* localdecomp:end func_0012A9F0 */
