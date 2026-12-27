#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/mc_command_done.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern void interrupt_signal_sema_syscall(s32);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
extern int mc_completion_semaphore;

/* localdecomp:start func_0012DC88 */
extern s32 mc_completion_semaphore;
/* Completion callback for memory card requests: signals the semaphore that `mc_sync` polls
   or waits on. */
void mc_command_done(void) {
    interrupt_signal_sema_syscall(mc_completion_semaphore);
}
/* localdecomp:end func_0012DC88 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012DC98);
