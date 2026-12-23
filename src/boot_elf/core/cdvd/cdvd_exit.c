#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cdvd_exit.h"
#include "cpu.h"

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

/* localdecomp:start func_0012AD28 */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern int delete_sema_syscall();
extern int signal_sema_syscall();
extern void sif_remove_cmd_handler(s32);
extern volatile int cd_callback_thread;
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cd_scmd_semaphore;
extern volatile int cd_rcmd_semaphore;
extern volatile int cd_completed_command;

/* Shuts the disc library down: tells the callback thread to stop, deletes the four semaphores
   and removes the SIF command handler 0x80000012. */
void func_0012AD28(void)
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
