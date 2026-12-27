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

extern void flush_cache_syscall(s32);
extern s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 sif_rpc_get_fpacket(SifRpcData *p);
s32 sif_rpc_get_fpacket_by_index(SifRpcClientTableView *p, s32 i);
s32 isceSifSendCmd(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 sif_rpc_get_fpacket(SifRpcData *);

/* localdecomp:start func_00124488 */

extern struct TlbSyscallTable tlb_syscall_table[8];
extern s32 tlb_syscall3_entry;
extern u8 tlb_kernel_code[];
extern s32 kernel_get_syscall_entry(s32);
extern void kernel_set_syscall(s32, s32);
extern void tlb_copy_support(u32, void *, s32);

/* Installs the TLB system calls: registers a copy call, copies 0x330 bytes of code to 0x80075000
   in kernel memory, flushes the caches, registers the handlers listed in `tlb_syscall_table` and keeps
   the entry address of system call 3 in `tlb_syscall3_entry`. */
void InitTLBFunctions(void) {
    u32 i;

    kernel_set_syscall(tlb_syscall_table[0].number, tlb_syscall_table[0].handler);
    tlb_copy_support(0x80075000, tlb_kernel_code, 0x330);
    flush_cache_syscall(0);
    flush_cache_syscall(2);
    kernel_set_syscall(tlb_syscall_table[1].number, tlb_syscall_table[1].handler);
    kernel_set_syscall(tlb_syscall_table[2].number, tlb_syscall_table[2].handler);
    for (i = 3; i < 8; i++) {
        kernel_set_syscall(tlb_syscall_table[i].number, kernel_get_syscall_entry(tlb_syscall_table[i].number));
    }
    tlb_syscall3_entry = kernel_get_syscall_entry(3);
}
/* localdecomp:end func_00124488 */
