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

/* localdecomp:start func_00124C50 */
extern void get_osd_config_param_syscall(s32 *);
extern void set_osd_config_param_syscall(s32 *);
/* Returns whether the kernel needs patching: writes 1 into bits 13 to 15 of the system
   configuration word, reads it back and restores the original. A true result means the field did
   not keep the value. */
s32 PatchIsNeeded(void) {
    s32 original_config;
    u32 test_config;
    get_osd_config_param_syscall(&original_config);
    test_config = (original_config & 0xFFFF1FFF) | 0x2000;
    set_osd_config_param_syscall(&test_config);
    get_osd_config_param_syscall(&test_config);
    set_osd_config_param_syscall(&original_config);
    return ((test_config >> 13) & 7) == 0;
}
/* localdecomp:end func_00124C50 */
