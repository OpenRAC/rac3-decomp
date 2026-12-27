#include "common.h"
#include "names/boot_elf.h"
#include "structs/kernel_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00124988 */
extern s32 malloc_lock_semaphore[];
extern s32 second_library_lock_semaphore[];
extern u8 D_00150DC0[];
extern u8 D_00150DD0[];
extern s32 create_sema_syscall(void *);
/* Creates two semaphores, each with a count and maximum of 1, and stores their ids in `malloc_lock_semaphore`
   and `second_library_lock_semaphore`. The two parameter blocks sit 0x20 bytes apart in one local. */
void create_system_semaphores(void) {
    SemaParamPair params;
    params.unk_04 = 1;
    params.unk_08 = 1;
    params.unk_14 = D_00150DC0;
    params.unk_24 = 1;
    params.unk_28 = 1;
    params.unk_34 = D_00150DD0;
    malloc_lock_semaphore[0] = create_sema_syscall(&params);
    second_library_lock_semaphore[0] = create_sema_syscall(&params.unk_20);
}
/* localdecomp:end func_00124988 */

LINKER_REMNANT("asm/boot_elf/remnants", func_001249E8);

/* localdecomp:start func_001249F0 */
/* Copies n bytes from src to dst a word at a time and returns 0. It is installed as a system
   call so that it runs in kernel mode. */
s32 kcopy_words(u32 *dst, u32 *src, u32 n) {
    u32 i;

    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}
/* localdecomp:end func_001249F0 */

/* localdecomp:start func_00124A28 */
/* Scans the words from p up to end for val. Returns the address of the first match, or 0 if
   there is none. */
u32 *kFindAddress(u32 *cursor, u32 *end, u32 value) {
    while (*cursor != value && cursor < end) {
        cursor++;
    }
    return cursor < end ? cursor : 0;
}
/* localdecomp:end func_00124A28 */
