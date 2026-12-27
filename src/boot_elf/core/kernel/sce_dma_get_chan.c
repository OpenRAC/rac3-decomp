#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_dma_get_chan.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);

/* localdecomp:start func_0012D650 */
extern s32 dma_channel_registers[];
/* Returns the register base of DMA channel i, or 0 if i is not below 10. */
s32 sce_dma_get_chan(u32 channel) {
    if (channel >= 10) {
        return 0;
    }
    return dma_channel_registers[channel];
}
/* localdecomp:end func_0012D650 */
