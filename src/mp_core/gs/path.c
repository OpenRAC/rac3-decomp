#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001330F8 */
/* graphics_noop: Empty entry before graphics path reset. It takes no arguments and has no
 * side effects. */
void func_001330F8(void) {
}
/* localdecomp:end func_001330F8 */

/* sce_gs_reset_path: Reset the graphics transfer path. */
ASM_FUNC("asm/mp_core/handwritten", func_00133100);

/* localdecomp:start sce_gs_sync_path */
/* sce_gs_sync_path: Wait for VIF1, GIF, VU1 and their DMA channels to become idle and return
 * zero. This implementation ignores mode and timeout. */
s32 sce_gs_sync_path(s32 unusedMode, s32 unusedTimeout) {
    s32 busyMask;
    do {
        u32 vuStatus;
        /* Collect the busy bits again on every pass. The loop exits only on a completely idle
         * pass. */
        busyMask = 0;
        if (*(volatile u32 *)0x10009000 & 0x100) {
            busyMask = 1;
        }
        if (*(volatile u32 *)0x1000A000 & 0x100) {
            busyMask |= 2;
        }
        if (*(volatile u32 *)0x10003C00 & 3) {
            busyMask |= 4;
        }
        __asm__ __volatile__(".set push\n\t.set noreorder\n\tcfc2.ni %0, $vi29\n\t.set pop" : "=r"(vuStatus));
        if (vuStatus & 0x100) {
            busyMask |= 8;
        }
        if (*(volatile u32 *)0x10003020 & 0xC00) {
            busyMask |= 0x10;
        }
    } while (busyMask != 0);
    return 0;
}
/* localdecomp:end sce_gs_sync_path */
