#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_fs_reset.h"
#include "structs/kernel_request.h"
#include "structs/kernel_thread_params.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/kernel_thread_status.h"
#include "structs/globals_system.h"
#include "structs/kernel_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);
extern u8 fs_server_version[];

/* localdecomp:start func_001233F8 */
extern s32 mem_set(s32, s32, s32);
extern s32 fs_initialized[];
/* Marks the file system as not bound and clears the stored file server version, so the next file
   call initializes again. Returns 0. */
s32 sce_fs_reset(void) {
    fs_initialized[0] = 0;
    ((void (*)(void *, s32, s32))mem_set)(fs_server_version, 0, 4);
    return 0;
}
/* localdecomp:end func_001233F8 */
