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

ASM_FUNC("asm/boot_elf/handwritten", func_00124468);

ASM_FUNC("asm/boot_elf/handwritten", func_00124478);
