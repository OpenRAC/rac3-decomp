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
extern void kFindAddress(void);
extern void kcopy_words(void);
extern void get_osd_config_param_syscall(s32 *);
extern void set_osd_config_param_syscall(s32 *);

ASM_FUNC("asm/boot_elf/handwritten", func_00124DA8);
