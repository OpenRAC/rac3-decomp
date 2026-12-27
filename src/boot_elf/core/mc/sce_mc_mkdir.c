#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mc/sce_mc_mkdir.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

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
extern s32 mc_pending_command[];

/* localdecomp:start func_0012DDC8 */
extern s32 mc_open();
/* Starts creating a directory on a memory card: an open request (`mc_open`) with flag 0x40,
   recorded as command 0xB. Returns 0 if the request was sent, otherwise the error from the open
   call. */
s32 sce_mc_mkdir(s32 port, s32 slot, s32 name) {
    s32 status = mc_open(port, slot, name, 0x40);
    if (status == 0) {
        mc_pending_command[0] = 0xB;
    }
    return status;
}
/* localdecomp:end func_0012DDC8 */
