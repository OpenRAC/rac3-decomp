#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern int create_sema_syscall();
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00123080 */
extern s32 fs_call_sema[];
extern u8 fs_call_sema_name[];
extern s32 create_sema_syscall(void *);
/* Creates the file I/O semaphore (initial and maximum count 1) on first use and stores its id in
   `fs_call_sema`; does nothing once the id is no longer -1. */
void fs_call_sema_init(void) {
    FsCallSemaParams sema_param;
    if (fs_call_sema[0] == -1) {
        sema_param.unk_08 = 1;
        sema_param.unk_04 = 1;
        sema_param.unk_14 = fs_call_sema_name;
        fs_call_sema[0] = create_sema_syscall(&sema_param);
    }
}
/* localdecomp:end func_00123080 */
