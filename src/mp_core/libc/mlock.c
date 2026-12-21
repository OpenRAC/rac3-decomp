#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void heap_lock(void *);
extern void heap_unlock(void *);
extern void heap_lock();
extern void heap_unlock();
/* --- end of declarations from other files --- */

/* localdecomp:start heap_lock */
extern s32 mp_heap_owner;
extern s32 mp_heap_lock_depth;
extern s32 mp_heap_semaphore;
extern s32 func_00126150(void);
extern void func_001262A0(s32);
/* heap_lock: Take the heap semaphore unless this thread already owns it. Count every nested
 * acquisition. The lock is shared across contexts. */
void heap_lock(void *unusedContext) {
    s32 thread = func_00126150();
    if (mp_heap_owner == thread) {
        mp_heap_lock_depth = mp_heap_lock_depth + 1;
    } else {
        func_001262A0(mp_heap_semaphore);
        mp_heap_owner = thread;
        mp_heap_lock_depth = mp_heap_lock_depth + 1;
    }
}
/* localdecomp:end heap_lock */

/* localdecomp:start heap_unlock */
extern s32 mp_heap_owner;
extern s32 mp_heap_lock_depth;
extern s32 mp_heap_semaphore;
extern void func_00126280(s32);
/* heap_unlock: Drop one level of the shared heap lock. Wake a waiter only on the outermost
 * release. */
void heap_unlock(void *unusedContext) {
    mp_heap_lock_depth = mp_heap_lock_depth - 1;
    if (mp_heap_lock_depth == 0) {
        mp_heap_owner = -1;
        func_00126280(mp_heap_semaphore);
    }
}
/* localdecomp:end heap_unlock */
TEXT_FILL(1);
