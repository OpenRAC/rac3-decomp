#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cdvd_exit.h"
#include "cpu.h"
#include "structs/kernel_semaphore_params.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern volatile int cd_callback_thread;
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cd_completed_command;
extern volatile int cd_scmd_semaphore;
extern volatile int cd_rcmd_semaphore;

/* localdecomp:start func_0012AD28 */
extern int delete_sema_syscall();
extern int signal_sema_syscall();
extern void sif_remove_cmd_handler(s32);

/* Shuts the disc library down: tells the callback thread to stop, deletes the four semaphores
   and removes the SIF command handler 0x80000012. */
void cdvd_exit(void)
{
    s32 interrupts_were_enabled;

    if (cd_callback_thread != 0) {
        cd_completed_command = -1;
        signal_sema_syscall(cdvd_callback_semaphore);
    }
    delete_sema_syscall(cd_ncmd_semaphore);
    delete_sema_syscall(cd_scmd_semaphore);
    delete_sema_syscall(cd_rcmd_semaphore);
    delete_sema_syscall(cdvd_callback_semaphore);
    interrupts_were_enabled = DIntr();
    sif_remove_cmd_handler(0x80000012);
    if (interrupts_were_enabled) {
        EIntr();
    }
}
/* localdecomp:end func_0012AD28 */

/* localdecomp:start func_0012ADC8 */
extern void (*cd_poweroff_callback)(s32);
extern void *cd_poweroff_callback_gp;
extern s32 cd_poweroff_callback_arg;
extern s32 cd_init_in_progress;

/* SIF command handler that calls the function in `cd_poweroff_callback` with `cd_poweroff_callback_arg`, under its saved $gp.
   Does nothing if there is no function or `cd_init_in_progress` is set. */
void cd_poweroff_handler(void) {
    void (*handler)(s32) = cd_poweroff_callback;

    if (handler != 0 && cd_init_in_progress == 0) {
        void *saved_gp = CpuLoadGp(&cd_poweroff_callback_gp);
        handler(cd_poweroff_callback_arg);
        CpuSetGp(saved_gp);
    }
}
/* localdecomp:end func_0012ADC8 */
