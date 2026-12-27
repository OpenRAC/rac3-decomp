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

ASM_FUNC("asm/boot_elf/handwritten", func_00124550);

/* localdecomp:start func_00124560 */
extern s32 get_memory_size_syscall(void);
extern void init_tlb_32mb(void);
extern void init_tlb_syscall(void);
/* Sets up the TLB: uses the game's own 32 MB mapping when the machine reports 32 MB of memory,
   and the kernel's routine otherwise. */
void InitTLB(void) {
    if (get_memory_size_syscall() == 0x2000000) {
        init_tlb_32mb();
    } else {
        init_tlb_syscall();
    }
}
/* localdecomp:end func_00124560 */
