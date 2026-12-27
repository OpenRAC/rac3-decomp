#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/fs_init_semaphores.h"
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

/* localdecomp:start func_00122A68 */
extern s32 fs_iob_sema[];
extern s32 D_0013DC94_00122A68[];
extern char D_00150A50_00122A68[];
extern char D_00150A60_00122A68[];

/* Creates the two file I/O locks, semaphores with one token each, the first time it is called. */
void fs_init_semaphores(void) {
    FsLockSemaParams sema_params;
    if (fs_iob_sema[0] == -1) {
        sema_params.unk_08 = 1;
        sema_params.unk_14 = (s32)D_00150A50_00122A68;
        sema_params.unk_04 = 1;
        fs_iob_sema[0] = create_sema_syscall(&sema_params);
        sema_params.unk_14 = (s32)D_00150A60_00122A68;
        D_0013DC94_00122A68[0] = create_sema_syscall(&sema_params);
    }
}
/* localdecomp:end func_00122A68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00122AD8);
