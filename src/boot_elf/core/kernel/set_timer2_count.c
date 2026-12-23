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
typedef struct { u32 a; u32 v; } AlarmSyscallPatch;
extern void alarm_set_syscall(u32, u32);
extern void alarm_kernel_copy(u32, void *, s32);
extern u32 alarm_get_entry_address(u32);
extern void flush_cache_syscall(s32);
extern AlarmSyscallPatch alarm_syscall_patches[];
extern u8 alarm_kernel_code[];
extern u8 alarm_low_memory_code[];

/* localdecomp:start func_00125100 */
extern void write_timer_register_synced(u32, s32);
/* Writes value to timer 2's count register (0x10001000, addressed as 0xB0001000). */
void set_timer2_count(s32 value) {
    write_timer_register_synced(0xB0001000, value);
}
/* localdecomp:end func_00125100 */

/* localdecomp:start func_00125110 */
extern void write_timer_register_synced(u32, s32);
/* Writes value to timer 2's mode register (0x10001010, addressed as 0xB0001010). */
void set_timer2_mode(s32 value) {
    write_timer_register_synced(0xB0001010, value);
}
/* localdecomp:end func_00125110 */

/* localdecomp:start func_00125120 */
extern void write_timer_register_synced(u32, s32);
/* Writes value to timer 2's compare register (0x10001020, addressed as 0xB0001020). */
void set_timer2_compare(s32 value) {
    write_timer_register_synced(0xB0001020, value);
}
/* localdecomp:end func_00125120 */
