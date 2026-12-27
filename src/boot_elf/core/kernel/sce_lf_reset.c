#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_lf_reset.h"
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
extern s32 mem_set(s32, s32, s32);
extern s32 loadfile_bound[];
extern u8 loadfile_server_version[];

/* localdecomp:start func_00123EA0 */
/* Marks the IOP module loader as not bound and clears its stored version, so the next module
   load binds again. Returns 0. */
s32 sce_lf_reset(void) {
    loadfile_bound[0] = -1;
    ((void (*)(void *, s32, s32))mem_set)(loadfile_server_version, 0, 4);
    return 0;
}
/* localdecomp:end func_00123EA0 */
