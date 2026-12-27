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

extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_001240E0 */
extern s32 _sceSifLoadModuleBuffer(s32, s32, s32, s32 *);
/* Loads and starts the module held in IOP memory at buffer with args_size bytes of arguments,
   discarding the module's start result. Returns the loader's result. */
s32 boot_iop_load_module_buffer_no_result(s32 buffer, s32 args_size, s32 args) {
    s32 module_result[4];
    return _sceSifLoadModuleBuffer(buffer, args_size, args, module_result);
}
/* localdecomp:end func_001240E0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00124100);

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00124130);
