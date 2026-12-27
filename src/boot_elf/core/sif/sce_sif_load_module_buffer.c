#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_sif_load_module_buffer.h"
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
extern s32 sif_call_rpc();
extern u8 loadfile_rpc_client[];

/* localdecomp:start func_00123ED8 */


extern struct LoadfileBuffer loadfile_buffer;
extern s32 lf_bind();
extern s32 module_loader_version_mismatch();
extern void mem_copy(void *, void *, s32);

/* Asks the IOP module loader to load and start the module held in IOP memory at buffer, passing
   up to 0xFC bytes of argument data. Stores the module's start result in *module_result and
   returns the loader's result, or 0xFFFF0000 if it cannot bind, 0xFFFEFFFC on a version
   mismatch, or 0xFFFEFFFF if the call fails. */
s32 _sceSifLoadModuleBuffer(s32 buffer, s32 args_size, s32 args, s32 *module_result)
{
    if (lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (module_loader_version_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    loadfile_buffer.unk_00 = buffer;
    if (args != 0) {
        if (args_size > 0xFC) {
            *(ModuleArgsBlock *)loadfile_buffer.args = *(ModuleArgsBlock *)args;
            loadfile_buffer.args_size = 0xFC;
        } else {
            mem_copy(loadfile_buffer.args, (void *)args, args_size);
            loadfile_buffer.args_size = args_size;
        }
    } else {
        loadfile_buffer.args_size = 0;
    }
    if (sif_call_rpc(loadfile_rpc_client, 6, 0, &loadfile_buffer, 0x200, &loadfile_buffer, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 result = loadfile_buffer.unk_00;
        *module_result = loadfile_buffer.args_size;
        return result;
    }
}
/* localdecomp:end func_00123ED8 */
