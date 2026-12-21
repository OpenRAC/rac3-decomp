#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start cd_shutdown_semaphores */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern int func_00126270();
extern int func_00126280();
extern void sif_remove_handler(s32);
extern volatile int mp_cd_worker_active;
extern volatile int mp_cd_callback_sema;
extern volatile int mp_cd_normal_lock;
extern volatile int mp_cd_special_lock;
extern volatile int mp_cd_ready_lock;
extern volatile int mp_cd_command;

/* cd_shutdown_semaphores: Signal the disc worker to exit, delete the command semaphores and
 * unregister SIF command 0x80000012. */
void cd_shutdown_semaphores(void)
{
    s32 restoreInterrupts;

    if (mp_cd_worker_active != 0) {
        mp_cd_command = -1;
        func_00126280(mp_cd_callback_sema);
    }
    func_00126270(mp_cd_normal_lock);
    func_00126270(mp_cd_special_lock);
    func_00126270(mp_cd_ready_lock);
    func_00126270(mp_cd_callback_sema);
    restoreInterrupts = func_0012CD60();
    sif_remove_handler(0x80000012);
    if (restoreInterrupts) {
        func_0012CDB0();
    }
}
/* localdecomp:end cd_shutdown_semaphores */
