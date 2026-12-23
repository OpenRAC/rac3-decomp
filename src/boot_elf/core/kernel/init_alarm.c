#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
extern u32 *kFindAddress(void);
extern s32 kcopy_words(void);
extern void get_osd_config_param_syscall(s32 *);
extern void set_osd_config_param_syscall(s32 *);
extern char *tlb_syscall3_entry;
extern int exec_args_copy_patch[];
extern void exec_args_set_syscall(int a, int b);
extern void *exec_args_kernel_copy(void *dst, void *src, int n);
extern int libc_strlen();
extern void load_exec_system_call_syscall(char *p, s32 argc, char *s);
extern void reset_tlb();
extern void reset_tlb(s32);
extern void exit_system_call_syscall(s32);

/* localdecomp:start func_00124FB8 */
/* libkernl: patch IOP memory from the address/value table when the IOP is not yet up; 2.9-ee-991111 */
typedef struct { u32 number; u32 handler; } AlarmSyscallPatch;

extern void alarm_set_syscall(u32, u32);
extern void alarm_kernel_copy(u32, void *, s32);
extern u32 alarm_get_entry_address(u32);
extern void flush_cache_syscall(s32);
extern AlarmSyscallPatch alarm_syscall_patches[];
extern u8 alarm_kernel_code[];
extern u8 alarm_low_memory_code[];

/* Installs the alarm system calls: copies their code into kernel memory and registers the
   handlers listed in `alarm_syscall_patches`. Does nothing if bit 8 of timer 3's mode register is already
   set. */
void InitAlarm(void) {
    u32 i;

    if (*(volatile u32 *)0x10001810 & 0x100) {
        return;
    }
    alarm_set_syscall(alarm_syscall_patches[0].number, alarm_syscall_patches[0].handler);
    alarm_kernel_copy(0x80076000, alarm_kernel_code, 0x740);
    alarm_kernel_copy(0x82000, alarm_low_memory_code, 0x28);
    flush_cache_syscall(0);
    flush_cache_syscall(2);
    alarm_set_syscall(alarm_syscall_patches[1].number, alarm_syscall_patches[1].handler);
    for (i = 2; i < 8; i++) {
        alarm_set_syscall(alarm_syscall_patches[i].number, alarm_get_entry_address(alarm_syscall_patches[i].number));
    }
}
/* localdecomp:end func_00124FB8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012508C);

ASM_FUNC("asm/boot_elf/handwritten", func_00125090);
