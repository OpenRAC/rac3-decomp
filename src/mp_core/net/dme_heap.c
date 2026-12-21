#include "structs/mp_heap.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#include "assert.h"

extern s32 mp_dme_allocated;
extern HeapInfo func_0011E670(void);
extern void *func_0011C7B8(u32);
extern void func_0011C810(void *block);

/* localdecomp:start mp_dme_alloc */
/* mp_dme_alloc: Account for size against the 0xC4000-byte heap budget, asserting on excess.
 * Return the heap allocator's result. */
void *mp_dme_alloc(s32 size) {
    HeapInfo heap = func_0011E670();

    mp_dme_allocated = heap.allocated + size;
    if (mp_dme_allocated > 0xC4000) {
        ASSERT(0);
    }
    return func_0011C7B8(size);
}
/* localdecomp:end mp_dme_alloc */

/* localdecomp:start mp_dme_free */
/* mp_dme_free: Free block and refresh the tracked allocation total from the heap. */
void mp_dme_free(void *block) {
    HeapInfo heap;

    func_0011C810(block);
    heap = func_0011E670();
    mp_dme_allocated = heap.allocated;
}
/* localdecomp:end mp_dme_free */
