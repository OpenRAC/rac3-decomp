#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/lf_version_mismatch.h"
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

/* localdecomp:start func_00123368 */
extern u8 fs_server_version[];
extern u8 iop_library_version[];
extern s32 iop_library_version_alt[];
extern s32 mem_compare();
/* Compares the file server's 4-byte version with the two expected versions (`iop_library_version` and
   `iop_library_version_alt`). Returns 1 only if all three differ from one another, otherwise 0. */
s32 lf_version_mismatch(void) {
    u8 *expected_version = iop_library_version;
    u8 *server_version = fs_server_version;
    s32 mismatch = 0;
    if (mem_compare(server_version, expected_version, 4) != 0) {
        if (mem_compare(server_version, iop_library_version_alt[0], 4) != 0) {
            mismatch = mem_compare(expected_version, iop_library_version_alt[0], 4) != 0;
        }
    }
    return mismatch;
}
/* localdecomp:end func_00123368 */
