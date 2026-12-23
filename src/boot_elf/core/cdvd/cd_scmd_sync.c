#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cd_scmd_sync.h"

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
extern void cd_create_semaphores_0012AEA8(void);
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

/* localdecomp:start func_0012B138 */
extern s32 cd_debug_level_0012B138[];
extern u8 cd_scmd_client_0012B138[];
extern char D_00151408_0012B138[];
extern s32 func_00122A10(void *);
extern s32 kernel_delay_thread(s32);
extern void kprintf_0012B1A8(const char *, ...);

/* Waits for or polls the disc S command RPC. With flag 0 it blocks until the call finishes and
   returns 0; otherwise it returns the RPC's busy status. */
s32 cd_scmd_sync(s32 poll) {
    if (poll == 0) {
        if (cd_debug_level_0012B138[0] > 0) {
            kprintf_0012B1A8(D_00151408_0012B138);
        }
        while (func_00122A10(cd_scmd_client_0012B138) != 0) {
            kernel_delay_thread(0xFA0);
        }
        return 0;
    }
    return func_00122A10(cd_scmd_client_0012B138);
}
/* localdecomp:end func_0012B138 */

/* localdecomp:start func_0012B1A8 */
typedef struct {
    u8 pad[0x24];
    s32 serve;
} CdScmdClientView;

extern volatile s32 cd_scmd_semaphore;
extern s32 cd_debug_level;
extern s32 cd_scmd_current_command;
extern s32 cd_scmd_bind_state;
extern CdScmdClientView cd_scmd_client_0012B1A8;
extern char cd_scmd_sema_fail_format[];
extern char cd_scmd_bind_error_message[];
extern void cd_create_semaphores_0012B1A8(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void kprintf_0012B1A8(const char *, ...);
extern s32 cd_scmd_sync(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630_0012B1A8(CdScmdClientView *, u32, s32);

/* Prepares to send a disc S command: takes the S command semaphore, checks that no call is in
   progress and binds the RPC server on first use. Returns 1 with the semaphore held, or 0 if the
   library is busy. */
s32 cd_scmd_precheck(s32 command) {
    s32 delay;

    cd_create_semaphores_0012B1A8();
    if (cd_scmd_semaphore != poll_sema_syscall(cd_scmd_semaphore)) {
        if (cd_debug_level > 0) {
            kprintf_0012B1A8(cd_scmd_sema_fail_format, command, cd_scmd_current_command);
        }
        return 0;
    }
    cd_scmd_current_command = command;
    if (cd_scmd_sync(1) != 0) {
        signal_sema_syscall(cd_scmd_semaphore);
        return 0;
    }
    func_00121FE8(0);
    if (cd_scmd_bind_state >= 0) {
        return 1;
    }
    while (1) {
        if (func_00122630_0012B1A8(&cd_scmd_client_0012B1A8, 0x80000593, 0) < 0) {
            if (cd_debug_level > 0) {
                kprintf_0012B1A8(cd_scmd_bind_error_message);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (cd_scmd_client_0012B1A8.serve != 0) {
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    cd_scmd_bind_state = 0;
    return 1;
}
/* localdecomp:end func_0012B1A8 */
