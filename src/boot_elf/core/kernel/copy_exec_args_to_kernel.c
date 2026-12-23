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

/* localdecomp:start func_00124DB8 */
extern char *tlb_syscall3_entry;
extern int exec_args_copy_patch[];
extern void exec_args_set_syscall(int a, int b);
extern void *exec_args_kernel_copy(void *dst, void *src, int n);
extern int libc_strlen();

/* Copies the program name and up to 15 arguments into the kernel argument area at `tlb_syscall3_entry`: a
   table of string pointers, then the strings from offset 0x40. Returns the copy of name. */
char *copy_exec_args_to_kernel(char *name, int argc, char **argv)
{
    char *pointer_slot;
    char *string_cursor;
    char *name_copy;
    int length;
    int i;

    pointer_slot = tlb_syscall3_entry;
    string_cursor = pointer_slot + 0x40;
    name_copy = string_cursor;
    exec_args_set_syscall(exec_args_copy_patch[0], exec_args_copy_patch[1]);
    if (argc >= 16) {
        argc = 15;
    }
    exec_args_kernel_copy(pointer_slot, &string_cursor, 4);
    pointer_slot += 4;
    length = libc_strlen(name) + 1;
    exec_args_kernel_copy(string_cursor, name, length);
    string_cursor += length;
    for (i = 0; i < argc; i++) {
        exec_args_kernel_copy(pointer_slot, &string_cursor, 4);
        pointer_slot += 4;
        length = libc_strlen(argv[i]) + 1;
        exec_args_kernel_copy(string_cursor, argv[i], length);
        string_cursor += length;
    }
    return name_copy;
}
/* localdecomp:end func_00124DB8 */
