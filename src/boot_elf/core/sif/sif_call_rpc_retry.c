#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sif_call_rpc_retry.h"
#include "structs/boot_elf_records.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00122B68 */
extern s32 kernel_delay_thread(s32);

/* Makes an RPC call, retrying after a failure with a pause that doubles up to a limit, for at
   most 101 attempts. With noretry set it tries once. Returns 1 if the call still failed, else 0. */
s32 sif_call_rpc_retry(void *client, s32 fno, s32 mode, struct CdScmdSendBuffer *send, s32 send_size, void *recv, s32 recv_size,
                  void *end_func, void *end_param, s32 noretry) {
    s32 attempts;
    s32 delay;
    s32 failed;

    delay = 1;
    attempts = 0;
    do {
        failed = sif_call_rpc(client, fno, mode, send, send_size, recv, recv_size, end_func, end_param) < 0;
        if (!failed) {
            break;
        }
        if (noretry) {
            break;
        }
        kernel_delay_thread(delay * 1000);
        if (delay < 0x7F) {
            delay *= 2;
        }
        attempts++;
    } while (attempts < 0x65);
    return failed;
}
/* localdecomp:end func_00122B68 */

/* localdecomp:start func_00122C58 */
/*
 * `fs_get_iob` (boot_elf, 0x6C bytes). The permuter showed that an s32 callee (result discarded)
 * gives retail's $v1.
 */
extern void fs_init_semaphores(void);
extern s32 wait_sema_syscall(s32);
extern s32 signal_sema_syscall(s32);
extern s32 fs_iob_sema;
extern u8 fs_file_table[];

/*
 * Returns the entry of an open file, or 0 if `fd` is not valid. MATCH with @ee29 -O2 -G0
 * (2.9-ee-991111, libkernl). The per-function alias `wait_sema_syscall` keeps the file's
 * void declaration for the other blocks.
 */
u8 *fs_get_iob(s32 fd) {
    u8 *iob;
    fs_init_semaphores();
    wait_sema_syscall(fs_iob_sema);
    if ((u32)fd >= 0x20) {
        signal_sema_syscall(fs_iob_sema);
        return 0;
    }
    iob = fs_file_table + (fd << 4);
    signal_sema_syscall(fs_iob_sema);
    return iob;
}
/* localdecomp:end func_00122C58 */
