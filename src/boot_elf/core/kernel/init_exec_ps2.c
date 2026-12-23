#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void InitExecPS2(void);
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; void *f34; } SemaParamPair;
extern s32 malloc_lock_semaphore[];
extern s32 second_library_lock_semaphore[];
extern u8 D_00150DC0[];
extern u8 D_00150DD0[];
extern s32 create_sema_syscall(void *);
extern u32 syscall_table_search_patches[4];
extern u32 syscall_table_address;
extern void syscall_table_set_syscall(u32, u32);
extern u32 find_address_syscall(u32, u32, void *);
extern void kFindAddress(void);
extern void kcopy_words(void);
extern void get_osd_config_param_syscall(s32 *);
extern void set_osd_config_param_syscall(s32 *);

/* localdecomp:start func_00124CB8 */
typedef struct { u32 number; u32 handler; } P_124CB8;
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
