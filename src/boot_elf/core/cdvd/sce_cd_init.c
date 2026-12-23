#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/sce_cd_init.h"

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
extern s32 cd_init_in_progress_0012AE20[];
extern s32 cd_poweroff_handler_installed_0012AE20[];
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
extern s32 cd_debug_level_0012B138[];
extern u8 cd_scmd_client_0012B138[];
extern char D_00151408_0012B138[];
extern s32 func_00122A10(void *);
extern s32 kernel_delay_thread(s32);
extern void kprintf_0012B1A8(const char *, ...);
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

/* localdecomp:start func_0012B300 */
/* libcdvd: init RPC bind, then the init call (mode 5 = exit); 2.9-ee-991111 */
typedef struct {
    u8 pad[0x24];
    s32 serve;
} CdInitClientView;

extern s32 cd_init_in_progress;
extern s32 cd_read_flags;
extern s32 cd_initialized;
extern s32 cd_poweroff_handler_installed;
extern s32 D_0013F94C;
extern s32 cd_disk_ready_bind_state;
extern s32 cd_init_bind_state;
extern s32 cd_init_call_count;
extern CdInitClientView cd_init_client;
extern s32 cd_init_send_buffer;
extern s32 cd_scmd_receive_buffer[];
extern char cd_init_bind_error_format[];
extern char cd_exit_message[];
extern void func_00121F38(void *, s32);
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void func_0012AD28(void);
extern void cd_create_semaphores(void);
extern s32 cd_install_poweroff_handler(void);

/* Initializes the disc library, or shuts it down when mode is 5: binds the init server, sends
   mode and, except on shutdown, creates the semaphores and installs the poweroff handler.
   Returns 1 on success, 2 if a version word in the reply is below 0x200, and 0 if it cannot be
   done. */
s32 func_0012B300(s32 mode) {
    s32 result;
    s32 init_result;
    s32 delay;
    s32 status;
    s32 version1;
    s32 version2;
    s32 *reply;

    if (cd_scmd_sync(1) != 0) {
        return 0;
    }
    func_00121FE8(0);
    /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
    *(volatile s32 *)&cd_init_in_progress = 1;
    D_0013F94C = -1;
    cd_ncmd_bind_state = -1;
    cd_scmd_bind_state = -1;
    cd_disk_ready_bind_state = -1;
    cd_init_bind_state = -1;
    cd_poweroff_handler_installed = -1;
    /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
    *(volatile s32 *)&cd_read_flags = 0;
    cd_init_call_count++;
    while (1) {
        result = func_00122630(&cd_init_client, 0x80000592, 0);
        if (result < 0) {
            if (cd_debug_level > 0) {
                kprintf_0012B1A8(cd_init_bind_error_format, result, cd_init_call_count);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (cd_init_client.serve != 0) {
            cd_init_bind_state = 0;
            cd_init_send_buffer = mode;
            func_00121F38(&cd_init_send_buffer, 4);
            reply = cd_scmd_receive_buffer;
            if (func_00122810(&cd_init_client, 0, 0, &cd_init_send_buffer, 4, reply, 0x10, 0, 0) < 0) {
                /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
                *(volatile s32 *)&cd_init_in_progress = 0;
                return 0;
            }
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    version1 = *(s32 *)((u32)&reply[1] | 0x20000000);
    version2 = *(s32 *)((u32)&reply[2] | 0x20000000);
    status = *(s32 *)((u32)&reply[3] | 0x20000000);
    init_result = 1;
    if (status != 0xFF) {
        if (status == 0xFE) {
            cd_debug_level = 1;
        } else if (version1 / 256 < 2 || version2 / 256 < 2) {
            init_result = 2;
        }
    }
    /* FAKEMATCH: volatile access orders this store for sched1 (all four `cd_init_in_progress`/938 stores needed) */
    *(volatile s32 *)&cd_init_in_progress = 0;
    switch (mode) {
    case 5:
        if (cd_debug_level > 0) {
            kprintf_0012B1A8(cd_exit_message);
        }
        func_0012AD28();
        cd_ncmd_semaphore = -1;
        cd_scmd_semaphore = -1;
        cdvd_callback_semaphore = -1;
        cd_initialized = 0;
        break;
    case 0:
    case 1:
    default:
        cd_create_semaphores();
        cd_install_poweroff_handler();
        cd_initialized = 1;
        break;
    }
    return init_result;
}
/* localdecomp:end func_0012B300 */
