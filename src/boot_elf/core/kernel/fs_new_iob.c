#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/fs_new_iob.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void signal_sema_syscall(s32);
/* --- end of declarations from other files --- */

extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00122AE0 */
extern s32 fs_iob_sema;
extern s32 wait_sema_syscall(s32);
extern struct FsFileTable fs_file_table[32];
/* Takes the file table lock, claims the first unused entry of the 32 and returns it, or 0 if all
   are in use. */
void *fs_new_iob(void) {
    struct FsFileTable *iob;
    fs_init_semaphores();
    wait_sema_syscall(fs_iob_sema);
    for (iob = fs_file_table; iob < &fs_file_table[32]; iob++) {
        if (iob->flags == 0) {
            iob->flags = 0x10000000;
            signal_sema_syscall(fs_iob_sema);
            return iob;
        }
    }
    signal_sema_syscall(fs_iob_sema);
    return 0;
}
/* localdecomp:end func_00122AE0 */
