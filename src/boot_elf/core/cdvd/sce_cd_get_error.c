#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/sce_cd_get_error.h"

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
extern s32 cd_scmd_receive_buffer_0012B5E8[];
extern char cd_old_disk_ready_message[];
extern char cd_disk_ready_bind_error_message[];
extern char cd_disk_ready_ended_message[];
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

/* localdecomp:start func_0012BC00 */
extern s32 cd_scmd_receive_buffer_0012BC00[];
extern u8 cd_scmd_client_0012BC00[];
extern s32 cd_scmd_semaphore_0012BC00[];

/* Returns the CD/DVD drive's last error code, or -1 if the request could not be sent. */
s32 sce_cd_get_error(void) {
    s32 result;
    s32 *recv_buf;
    s32 error;

    if (cd_scmd_precheck(3) == 0) {
        return -1;
    }
    recv_buf = (s32 *)cd_scmd_receive_buffer_0012BC00;
    result = func_00122810(cd_scmd_client_0012BC00, 4, 0, 0, 0, recv_buf, 4, 0, 0);
    if (result < 0) {
        signal_sema_syscall(cd_scmd_semaphore_0012BC00[0]);
        return -1;
    }
    error = *(s32 *)((u32)recv_buf | 0x20000000);
    signal_sema_syscall(cd_scmd_semaphore_0012BC00[0]);
    return error;
}
/* localdecomp:end func_0012BC00 */

/* localdecomp:start func_0012BC98 */
extern volatile int cd_completed_command;
extern u8 cd_scmd_client[];
extern int cd_scmd_receive_buffer_0012BC98[];
extern int cd_scmd_precheck(int n);

/* Sends the CD/DVD break command, which probably aborts the command in progress. Returns the
   drive's result, or 0 if the request could not be sent. */
int sce_cd_break(void)
{
    int result;

    if (cd_scmd_precheck(0x1E) == 0) {
        return 0;
    }
    cd_completed_command = 8;
    if (func_00122810(cd_scmd_client, 0x16, 0, 0, 0, cd_scmd_receive_buffer_0012BC98, 4, 0, 0) < 0) {
        signal_sema_syscall(cd_scmd_semaphore);
        cd_completed_command = 0;
        return 0;
    }
    cd_completed_command = 0;
    result = *(int *)((u32)cd_scmd_receive_buffer_0012BC98 | 0x20000000);
    signal_sema_syscall(cd_scmd_semaphore);
    return result;
}
/* localdecomp:end func_0012BC98 */

/* localdecomp:start func_0012BD50 */
extern s32 cd_scmd_send_buffer;
extern s32 cd_mmode_command;
extern s32 cd_mmode_send_size;
extern s32 cd_mmode_receive_size;
extern u8 cd_scmd_receive_buffer[];
extern u8 cd_scmd_client[];
extern s32 cd_scmd_semaphore_0012BD50;
extern s32 cd_scmd_precheck(s32);
extern void func_00121F38(void *, s32);
extern s32 func_00122810();
extern s32 signal_sema_syscall(s32);

/* Tells the CD/DVD driver which media type to expect. The command number and transfer sizes come
   from `cd_mmode_command`, `cd_mmode_send_size` and `cd_mmode_receive_size`. Returns the driver's result, or 0 on failure. */
s32 func_0012BD50(s32 media_type)
{
    s32 *send_buf = &cd_scmd_send_buffer;
    s32 result;

    if (cd_scmd_precheck(0x22) == 0) {
        return 0;
    }
    *send_buf = media_type;
    func_00121F38(send_buf, 4);
    if (func_00122810(cd_scmd_client, cd_mmode_command, 0, send_buf, cd_mmode_send_size, cd_scmd_receive_buffer, cd_mmode_receive_size, 0, 0) < 0) {
        signal_sema_syscall(cd_scmd_semaphore_0012BD50);
        return 0;
    }
    result = *(s32 *)((u32)cd_scmd_receive_buffer | 0x20000000);
    signal_sema_syscall(cd_scmd_semaphore_0012BD50);
    return result;
}
/* localdecomp:end func_0012BD50 */
