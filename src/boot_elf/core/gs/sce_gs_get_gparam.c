#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/gs/sce_gs_get_gparam.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
GsGParam *sce_gs_get_gparam_0012BEE8(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);

/* localdecomp:start func_0012C078 */
extern u8 gs_gparam[];

/* Returns the address of the stored graphics settings (interlace, output mode, field/frame mode,
   GS revision and VSync callback). */
void *sce_gs_get_gparam(void) {
    return gs_gparam;
}
/* localdecomp:end func_0012C078 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012C084);
