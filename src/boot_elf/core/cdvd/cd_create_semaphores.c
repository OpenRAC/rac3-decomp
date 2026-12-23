#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cd_create_semaphores.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 sce_cd_sync_s(s32);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 cd_user_callback;
extern void *cd_callback_gp;
extern volatile int cd_callback_thread;
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cdvd_busy;
extern volatile int cd_completed_command;
extern volatile int cd_callback_command;
extern int cd_user_callback;
extern void interrupt_signal_sema_syscall(s32);

/* localdecomp:start func_0012AC40 */
#include "structs/kernel_semaphore_params.h"
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cd_scmd_semaphore;
extern volatile int cd_rcmd_semaphore;
extern volatile int cdvd_busy;
extern char cd_ncmd_semaphore_name[];
extern char cd_scmd_semaphore_name[];
extern char cd_rcmd_semaphore_name[];
extern char cd_callback_semaphore_name[];
extern int create_sema_syscall();

/* Creates the four disc library semaphores unless the first three already exist, and clears the
   busy flag. The one in `cdvd_callback_semaphore`, which signals the callback thread, starts at 0. */
void cd_create_semaphores(void)
{
    KernelSemaphoreParams params;

    if (cd_ncmd_semaphore != -1 && cd_scmd_semaphore != -1 && cd_rcmd_semaphore != -1) {
        return;
    }
    params.init_count = 1;
    params.max_count = 1;
    params.option = (u32)cd_ncmd_semaphore_name;
    cd_ncmd_semaphore = create_sema_syscall(&params);
    params.option = (u32)cd_scmd_semaphore_name;
    cd_scmd_semaphore = create_sema_syscall(&params);
    params.option = (u32)cd_rcmd_semaphore_name;
    cd_rcmd_semaphore = create_sema_syscall(&params);
    params.option = (u32)cd_callback_semaphore_name;
    params.init_count = 0;
    cdvd_callback_semaphore = create_sema_syscall(&params);
    cdvd_busy = 0;
}
/* localdecomp:end func_0012AC40 */
