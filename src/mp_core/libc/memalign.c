#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *mp_libc_context[];
extern void heap_lock(void *);
extern void *memalign_r(void *, u32, u32);
extern void heap_unlock(void *);

/* localdecomp:start func_0011C400 */
/* memalign: Allocate size bytes at the requested alignment under the heap lock. Return the
 * aligned pointer or null. */
void *func_0011C400(u32 alignment, u32 size) {
    void *result;

    heap_lock(mp_libc_context[0]);
    result = memalign_r(mp_libc_context[0], alignment, size);
    heap_unlock(mp_libc_context[0]);
    return result;
}
/* localdecomp:end func_0011C400 */
TEXT_FILL(1);
