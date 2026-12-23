#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/cd_install_poweroff_handler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00122810();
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

/* localdecomp:start func_0012AE20 */
extern s32 cd_init_in_progress[];
extern s32 cd_poweroff_handler_installed[];
extern void cd_poweroff_handler(void);
extern void sif_add_cmd_handler();
extern s32 DIntr(void);
extern s32 EIntr(void);

/* Installs the handler for SIF command 0x80000012 with interrupts disabled, flagging the
   installation while it runs. Returns 1. */
s32 cd_install_poweroff_handler(void) {
    s32 interrupts_were_enabled;
    cd_init_in_progress[0] = 1;
    interrupts_were_enabled = DIntr();
    sif_add_cmd_handler(0x80000012, cd_poweroff_handler, 0);
    if (interrupts_were_enabled != 0) {
        EIntr();
    }
    cd_init_in_progress[0] = 0;
    cd_poweroff_handler_installed[0] = 1;
    return 1;
}
/* localdecomp:end func_0012AE20 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012AE98);

LINKER_REMNANT("asm/boot_elf/remnants", func_0012AEA0);

/* localdecomp:start func_0012AEA8 */
/* libcdvd: init-style RPC bind under the sema (`cd_ncmd_semaphore`); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 serve; } CdNcmdClient;

extern void cd_create_semaphores(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern void kprintf();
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

/* Prepares to send a disc N command: takes the N command semaphore, checks that no command is in
   progress and binds the RPC server on first use. Returns 1 with the semaphore held, or 0 if the
   library is busy. */
s32 cd_ncmd_precheck(s32 command) {
    cd_create_semaphores();
    if (cd_ncmd_semaphore != poll_sema_syscall(cd_ncmd_semaphore)) {
        if (cd_debug_level > 0) {
            kprintf(cd_ncmd_sema_fail_format, command, cd_ncmd_current_command);
        }
        return 0;
    }
    cd_ncmd_current_command = command;
    if (sce_cd_sync_s(1) != 0) {
        signal_sema_syscall(cd_ncmd_semaphore);
        return 0;
    }
    func_00121FE8(0);
    if (cd_ncmd_bind_state < 0) {
        while (1) {
            s32 delay;
            if (func_00122630(&cd_ncmd_client, 0x80000595, 0) < 0) {
                if (cd_debug_level > 0) {
                    kprintf(cd_ncmd_bind_error_message);
                }
                delay = 0x100000;
                while (--delay != -1) {
                }
            } else if (cd_ncmd_client.serve != 0) {
                cd_ncmd_bind_state = 0;
                break;
            } else {
                delay = 0x100000;
                while (--delay != -1) {
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end func_0012AEA8 */

/* localdecomp:start func_0012B000 */
extern u8 cd_ncmd_reply[];
/* Asks the disc N command server (function 0xE) for its status and returns the reply word,
   probably the drive's ready state. Returns 0 if the command cannot be sent. */
s32 cd_ncmd_disk_ready(void) {
    s32 result;
    s32 reply;

    if (cd_ncmd_precheck(2) == 0) {
        return 0;
    }
    result = func_00122810(&cd_ncmd_client, 0xE, 0, 0, 0, cd_ncmd_reply, 4, 0, 0);
    if (result < 0) {
        signal_sema_syscall(*(s32 *)&cd_ncmd_semaphore);
        return 0;
    }
    reply = *(s32 *)((u32)cd_ncmd_reply | 0x20000000);
    signal_sema_syscall(*(s32 *)&cd_ncmd_semaphore);
    return reply;
}
/* localdecomp:end func_0012B000 */
