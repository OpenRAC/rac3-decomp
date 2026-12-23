#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void exit_program(s32);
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

/* localdecomp:start func_00124ED8 */
extern void load_exec_system_call_syscall(char *p, s32 argc, char *s);
extern void reset_tlb();

/* Loads and runs another program with the given arguments: copies them into kernel memory,
   resets the TLB and makes the load-and-execute system call. */
void load_exec_ps2(char *name, s32 argc, char **argv) {
    char *name_copy;
    name_copy = copy_exec_args_to_kernel(name, argc, argv);
    reset_tlb();
    load_exec_system_call_syscall(name_copy, argc, tlb_syscall3_entry + 4);
}
/* localdecomp:end func_00124ED8 */

/* localdecomp:start func_00124F20 */
extern void reset_tlb(s32);
extern void exit_system_call_syscall(s32);

/* Resets the TLB and exits the program with the given code. */
void exit_program(s32 exit_code) {
    reset_tlb(exit_code);
    exit_system_call_syscall(exit_code);
}
/* localdecomp:end func_00124F20 */
