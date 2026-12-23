#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/sce_cd_sync_s.h"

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
extern s32 cd_init_in_progress[];
extern s32 cd_poweroff_handler_installed[];
extern void cd_poweroff_handler(void);
extern void sif_add_cmd_handler();
extern s32 DIntr(void);
extern s32 EIntr(void);
typedef struct { u8 pad[0x24]; s32 x24; } CdNcmdClient;
extern void cd_create_semaphores(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void kprintf_0012AEA8();
extern s32 sce_cd_sync_s(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern volatile s32 cd_ncmd_semaphore;
extern s32 cd_debug_level;
extern s32 cd_ncmd_current_command;
extern s32 cd_ncmd_bind_state;
extern CdNcmdClient cd_ncmd_client;
extern char cd_ncmd_sema_fail_format[];
extern char cd_ncmd_bind_error_message[];
extern u8 cd_ncmd_reply[];

/* localdecomp:start func_0012B098 */
extern u8 cd_ncmd_wait_message[];
extern s32 func_00122A10(void *);
extern s32 kernel_delay_thread(s32);
/* Waits for or polls the current disc command. With mode 0 it blocks until the command and its
   RPC have finished and returns 0; otherwise it returns 1 if still busy and 0 if not. */
s32 sce_cd_sync_s(s32 poll) {
    if (poll == 0) {
        if (cd_debug_level > 0) {
            kprintf(cd_ncmd_wait_message);
        }
        while (cdvd_busy != 0 || func_00122A10(&cd_ncmd_client) != 0) {
            kernel_delay_thread(0xFA0);
        }
        return 0;
    }
    if (cdvd_busy != 0 || func_00122A10(&cd_ncmd_client) != 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0012B098 */
