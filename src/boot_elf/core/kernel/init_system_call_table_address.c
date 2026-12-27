#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00124A80 */
extern u32 syscall_table_search_patches[4];
extern u32 syscall_table_address;
extern void syscall_table_set_syscall(u32, u32);
extern u32 find_address_syscall(u32, u32, void *);
extern u32 *kFindAddress(void);
extern s32 kcopy_words(void);

/* Finds the address of the kernel's system call table and stores it in `syscall_table_address`. It registers
   two helpers as system calls, searches kernel memory for each handler address, and advances
   whichever hit is lower until both imply the same table start. */
void InitSystemCallTableAddress(void) {
    u32 find_hit;
    u32 copy_hit;
    u32 table_from_find;
    u32 table_from_copy;

    syscall_table_set_syscall(syscall_table_search_patches[0], syscall_table_search_patches[1]);
    syscall_table_set_syscall(syscall_table_search_patches[2], syscall_table_search_patches[3]);
    find_hit = find_address_syscall(0x80000000, 0x80080000, kFindAddress);
    copy_hit = find_address_syscall(0x80000000, 0x80080000, kcopy_words);
    table_from_find = find_hit - 0x20C;
    table_from_copy = copy_hit - 0x168;
    while (table_from_find != table_from_copy) {
        if (table_from_find < table_from_copy) {
            find_hit = find_address_syscall(find_hit + 4, 0x80080000, kFindAddress);
            table_from_find = find_hit - 0x20C;
        } else {
            copy_hit = find_address_syscall(copy_hit + 4, 0x80080000, kcopy_words);
            table_from_copy = copy_hit - 0x168;
        }
    }
    syscall_table_address = table_from_find;
}
/* localdecomp:end func_00124A80 */
