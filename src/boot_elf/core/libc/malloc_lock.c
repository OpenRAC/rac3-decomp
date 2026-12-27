#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


extern void malloc_lock(void *);
extern void malloc_unlock(void *);


extern void malloc_lock();
extern void malloc_unlock();

/* localdecomp:start func_0011A328 */
extern s32 malloc_lock_owner_thread;
extern s32 malloc_lock_depth;
extern s32 malloc_lock_semaphore;
extern s32 get_thread_id_syscall(void);
extern void wait_sema_syscall(s32);
/* Takes the recursive heap lock: waits on the semaphore unless the current thread already owns
   it, then counts one more level. */
void malloc_lock(void *reent) {
    s32 thread_id = get_thread_id_syscall();
    if (malloc_lock_owner_thread == thread_id) {
        malloc_lock_depth = malloc_lock_depth + 1;
    } else {
        wait_sema_syscall(malloc_lock_semaphore);
        malloc_lock_owner_thread = thread_id;
        malloc_lock_depth = malloc_lock_depth + 1;
    }
}
/* localdecomp:end func_0011A328 */

/* localdecomp:start func_0011A3A8 */
extern void signal_sema_syscall(s32);
/* Releases one level of the recursive heap lock, signaling the semaphore when the last level is
   released. */
void malloc_unlock(void *reent) {
    malloc_lock_depth = malloc_lock_depth - 1;
    if (malloc_lock_depth == 0) {
        malloc_lock_owner_thread = -1;
        signal_sema_syscall(malloc_lock_semaphore);
    }
}
/* localdecomp:end func_0011A3A8 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0011A3F4);
