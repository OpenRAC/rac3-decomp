#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void InitExecPS2(void);
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124CB8 */
typedef struct {
    /* 0x00 */ u32 number;
    /* 0x04 */ u32 handler;
} P_124CB8;
extern P_124CB8 exec_ps2_syscall_patches[3];
extern u8 exec_ps2_kernel_code[];
extern void exec_ps2_set_syscall(u32, u32);
extern void exec_ps2_kernel_copy(u32, void *, s32);
extern u32 exec_ps2_get_entry_address(u32);
extern void flush_cache_syscall(s32);
/* On kernels that need it, installs the patched system calls: copies 0x7A8 bytes of code to
   0x80074000, flushes the caches and registers the handlers listed in `exec_ps2_syscall_patches`. */
void InitExecPS2(void) {
    u32 i;
    P_124CB8 *entry;
    if (PatchIsNeeded() == 0) {
        return;
    }
    exec_ps2_set_syscall(exec_ps2_syscall_patches[0].number, exec_ps2_syscall_patches[0].handler);
    exec_ps2_kernel_copy(0x80074000, exec_ps2_kernel_code, 0x7A8);
    flush_cache_syscall(0);
    flush_cache_syscall(2);
    exec_ps2_set_syscall(exec_ps2_syscall_patches[1].number, exec_ps2_syscall_patches[1].handler);
    for (i = 2, entry = &exec_ps2_syscall_patches[2]; i < 3; i++, entry++) {
        exec_ps2_set_syscall(entry->number, exec_ps2_get_entry_address(entry->number));
    }
}
/* localdecomp:end func_00124CB8 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00124D64);

ASM_FUNC("asm/boot_elf/handwritten", func_00124D68);
