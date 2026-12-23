#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/sce_cd_disk_ready.h"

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

/* localdecomp:start func_0012B5E8 */
/* libcdvd: mode command over the CD RPC (sema, bind loop, uncached reply); 2.9-ee-991111 */
typedef struct { u8 pad[0x24]; s32 x24; } CdDiskReadyClient;

extern s32 cd_scmd_sync(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern void kprintf_0012B5E8();
extern void func_00121F38();
extern s32 func_00122810();
extern s32 DIntr(void);
extern void EIntr_0012B5E8(void);
extern void cd_create_semaphores_0012B5E8(void);
extern s32 poll_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 cd_debug_level;
extern volatile s32 cd_scmd_semaphore;
extern s32 cd_old_disk_ready_used;
extern s32 cd_disk_ready_bind_state;
extern CdDiskReadyClient cd_disk_ready_client;
extern s32 cd_disk_ready_mode;
extern s32 cd_scmd_receive_buffer[];
extern char cd_old_disk_ready_message[];
extern char cd_disk_ready_bind_error_message[];
extern char cd_disk_ready_ended_message[];

/* Asks the CD/DVD drive whether it is ready, over remote procedure call 0x8000059A, binding it
   on first use. Returns the drive's answer; if a command is already in flight it returns 6, or
   -1 when mode is 8. */
s32 sce_cd_disk_ready(s32 mode) {
    s32 had_interrupts;
    s32 result;

    if (cd_debug_level > 0) {
        kprintf_0012B5E8(cd_old_disk_ready_message);
    }
    had_interrupts = DIntr();
    cd_old_disk_ready_used = 1;
    if (had_interrupts) {
        EIntr_0012B5E8();
    }
    cd_create_semaphores_0012B5E8();
    if (cd_scmd_semaphore != poll_sema_syscall(cd_scmd_semaphore)) {
        return 6;
    }
    if (cd_scmd_sync(1) != 0) {
        signal_sema_syscall(cd_scmd_semaphore);
        return mode != 8 ? 6 : -1;
    }
    func_00121FE8(0);
    if (cd_disk_ready_bind_state < 0) {
        while (1) {
            s32 spin;
            if (func_00122630(&cd_disk_ready_client, 0x8000059A, 0) < 0) {
                if (cd_debug_level > 0) {
                    kprintf_0012B5E8(cd_disk_ready_bind_error_message);
                }
                spin = 0x100000;
                while (--spin != -1) {
                }
            } else if (cd_disk_ready_client.x24 != 0) {
                cd_disk_ready_bind_state = 0;
                break;
            } else {
                spin = 0x100000;
                while (--spin != -1) {
                }
            }
        }
    }
    cd_disk_ready_mode = mode;
    func_00121F38(&cd_disk_ready_mode, 4);
    if (func_00122810(&cd_disk_ready_client, 0, 0, &cd_disk_ready_mode, 4, cd_scmd_receive_buffer, 4, 0, 0) < 0) {
        signal_sema_syscall(cd_scmd_semaphore);
        return mode != 8 ? 6 : -1;
    }
    if (cd_debug_level > 0) {
        kprintf_0012B5E8(cd_disk_ready_ended_message);
    }
    result = *(s32 *)((u32)cd_scmd_receive_buffer | 0x20000000);
    signal_sema_syscall(cd_scmd_semaphore);
    return result;
}
/* localdecomp:end func_0012B5E8 */

/* localdecomp:start func_0012B800 */
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x40 - 0x28];
} SifRpcClient;
extern int cd_debug_level;
extern volatile int cd_rcmd_semaphore;
extern int cd_old_disk_ready_used;
extern int cd_disk_ready_bind_state;
extern char cd_disk_ready_bind_error_message[];
extern char cd_disk_ready_ended_message[];
extern char cd_new_disk_ready_message[];
extern SifRpcClient cd_disk_ready_client_0012B800;
extern int cd_disk_ready_mode;
extern int cd_disk_ready_reply[];
extern int kprintf();
extern int signal_sema_syscall();
extern int poll_sema_syscall();
extern int func_00121FE8_0012B800();
extern void func_00121F38();
extern int cd_create_semaphores();
extern int sce_cd_disk_ready();
extern int DIntr();
extern int EIntr_0012B800();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122810();

/* Asks the CD/DVD drive whether it is ready, over remote procedure call 0x8000059C. If that
   server still has not bound after repeated tries, it falls back to `sce_cd_disk_ready`. Returns the
   drive's answer, or 6 on failure (-1 when mode is 8). */
int cd_disk_ready_with_fallback(int mode)
{
    int bind_tries;
    int spin;
    int result;
    int next_tries;

    if (cd_debug_level > 0) {
        kprintf(cd_new_disk_ready_message);
    }
    cd_create_semaphores();
    if (cd_rcmd_semaphore != poll_sema_syscall(cd_rcmd_semaphore)) {
        return mode != 8 ? 6 : -1;
    }
    func_00121FE8_0012B800(0);
    bind_tries = 0;
    if (cd_disk_ready_bind_state < 0) {
        for (;;) {
    bind:
        if (func_00122630(&cd_disk_ready_client_0012B800, 0x8000059C, 0) < 0) {
            if (cd_debug_level > 0) {
                kprintf(cd_disk_ready_bind_error_message);
            }
            spin = 0x100000;
            while (spin--) {
            }
            goto bind;
        }
        if (cd_disk_ready_client_0012B800.serve != 0) {
            cd_disk_ready_bind_state = 0;
            break;
        }
        if (bind_tries > 16) {
            signal_sema_syscall(cd_rcmd_semaphore);
            return sce_cd_disk_ready(mode);
        }
        next_tries = bind_tries + 1;
        spin = 0x100000;
        while (spin--) {
        }
        bind_tries = next_tries;
        }
    }
    result = DIntr();
    cd_old_disk_ready_used = 0;
    if (result) {
        EIntr_0012B800();
    }
    cd_disk_ready_mode = mode;
    func_00121F38(&cd_disk_ready_mode, 4);
    if (func_00122810(&cd_disk_ready_client_0012B800, 0, 0, &cd_disk_ready_mode, 4, cd_disk_ready_reply, 4, 0, 0) < 0) {
        signal_sema_syscall(cd_rcmd_semaphore);
        return mode != 8 ? 6 : -1;
    }
    if (cd_debug_level > 0) {
        kprintf(cd_disk_ready_ended_message);
    }
    result = *(int *)((u32)cd_disk_ready_reply | 0x20000000);
    signal_sema_syscall(cd_rcmd_semaphore);
    return result;
}
/* localdecomp:end func_0012B800 */
