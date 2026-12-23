#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cd_ncmd_callback.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012AA78 */
extern s32 sce_cd_sync_s(s32);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 cd_user_callback;
extern void *cd_callback_gp;

/* Sets the disc command completion callback, saving the caller's $gp with it, and returns the
   previous one. Returns 0 and changes nothing while a command is in progress. */
s32 cd_set_command_callback(s32 callback) {
    s32 previous;
    s32 interrupts_were_enabled;

    if (sce_cd_sync_s(1) != 0) {
        return 0;
    }
    interrupts_were_enabled = DIntr();
    previous = cd_user_callback;
    cd_user_callback = callback;
    *(void * volatile *)&cd_callback_gp = CpuGp();
    if (interrupts_were_enabled != 0) {
        EIntr();
    }
    return previous;
}
/* localdecomp:end func_0012AA78 */

/* localdecomp:start func_0012AAE0 */
extern volatile int cd_callback_thread;
extern volatile int cdvd_callback_semaphore;
extern volatile int cd_ncmd_semaphore;
extern volatile int cdvd_busy;
extern volatile int cd_completed_command;
extern volatile int cd_callback_command;
extern int cd_user_callback;
extern void interrupt_signal_sema_syscall(s32);

/* Completion handler for a disc command: records the command number from the reply, releases the
   command semaphore and, if a callback thread and callback exist, wakes the thread. Otherwise
   clears the busy flag. Command 11 only clears the state. */
void cd_ncmd_callback(s32 *reply) {
    u64 callback_thread;

    cd_completed_command = reply[0];
    cd_callback_command = cd_completed_command;
    if (cd_completed_command == 11) {
        cd_completed_command = 0;
        cdvd_busy = 0;
        return;
    }
    interrupt_signal_sema_syscall(cd_ncmd_semaphore);
    callback_thread = cd_callback_thread;
    if (callback_thread != 0 && cd_user_callback != 0) {
        interrupt_signal_sema_syscall(cdvd_callback_semaphore);
    } else {
        cdvd_busy = 0;
    }
    cd_completed_command = 0;
}
/* localdecomp:end func_0012AAE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012AB80);
