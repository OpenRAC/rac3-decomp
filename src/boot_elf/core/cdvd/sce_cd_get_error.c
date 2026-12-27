#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/cdvd/sce_cd_get_error.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern volatile int cd_completed_command;
extern volatile int cd_scmd_semaphore;
extern s32 signal_sema_syscall(s32);
extern volatile s32 cd_scmd_semaphore;
extern void cache_write_back();
extern s32 sif_call_rpc();
extern int signal_sema_syscall();

/* localdecomp:start func_0012BC00 */
extern s32 cd_scmd_receive_buffer_0012BC00[];
extern u8 cd_scmd_client_0012BC00[];
extern s32 cd_scmd_semaphore_0012BC00[];

/* Returns the CD/DVD drive's last error code, or -1 if the request could not be sent. */
s32 sce_cd_get_error(void) {
    s32 result;
    struct CdScmdReceiveBuffer *recv_buf;
    s32 error;

    if (cd_scmd_precheck(3) == 0) {
        return -1;
    }
    recv_buf = (struct CdScmdReceiveBuffer *)cd_scmd_receive_buffer_0012BC00;
    result = sif_call_rpc(cd_scmd_client_0012BC00, 4, 0, 0, 0, recv_buf, 4, 0, 0);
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
    if (sif_call_rpc(cd_scmd_client, 0x16, 0, 0, 0, cd_scmd_receive_buffer_0012BC98, 4, 0, 0) < 0) {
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
extern s32 cd_scmd_semaphore_0012BD50;
extern s32 cd_scmd_precheck(s32);
extern void cache_write_back(void *, s32);

/* Tells the CD/DVD driver which media type to expect. The command number and transfer sizes come
   from `cd_mmode_command`, `cd_mmode_send_size` and `cd_mmode_receive_size`. Returns the driver's result, or 0 on failure. */
s32 sce_cd_mmode(s32 media_type)
{
    struct CdScmdSendBuffer *send_buf = &cd_scmd_send_buffer;
    s32 result;

    if (cd_scmd_precheck(0x22) == 0) {
        return 0;
    }
    send_buf->send = media_type;
    cache_write_back(send_buf, 4);
    if (sif_call_rpc(cd_scmd_client, cd_mmode_command, 0, send_buf, cd_mmode_send_size, cd_scmd_receive_buffer, cd_mmode_receive_size, 0, 0) < 0) {
        signal_sema_syscall(cd_scmd_semaphore_0012BD50);
        return 0;
    }
    result = *(s32 *)((u32)cd_scmd_receive_buffer | 0x20000000);
    signal_sema_syscall(cd_scmd_semaphore_0012BD50);
    return result;
}
/* localdecomp:end func_0012BD50 */
