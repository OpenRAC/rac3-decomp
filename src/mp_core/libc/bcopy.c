#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00118FD0 */
extern s32 func_0011D430();
/* bcopy: Pass destination before source to the overlapping copy helper. Forward its result.
 * This signature omits the length passed by other callers of the helper. */
s32 func_00118FD0(s32 source, s32 destination) {
    return func_0011D430(destination, source);
}
/* localdecomp:end func_00118FD0 */

extern void *mp_libc_context[];
extern void heap_lock(void *);
extern void *calloc_r(void *, u32, u32);
extern void heap_unlock(void *);

/* localdecomp:start func_00118FF0 */
/* bsearch: Search count sorted elements of size bytes at base. Return the element comparing
 * equal to key or null if absent. The comparator takes the key first. */
void *func_00118FF0(const void *key, const void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *)) {
    u32 low = 0;
    u32 mid;
    void *element;
    s32 result;

    if (count == 0 || size == 0) {
        return 0;
    }

    while (low < count) {
        mid = (low + count) >> 1;
        element = (u8 *)base + mid * size;
        result = compare(key, element);
        if (result < 0)
            count = mid;
        else if (result > 0)
            low = mid + 1;
        else
            return element;
    }
    return 0;
}
/* localdecomp:end func_00118FF0 */
TEXT_FILL(1);

/* localdecomp:start func_001190C0 */
/* calloc: Allocate count zeroed elements of size bytes under the heap lock. Return their
 * address or null on failure. */
void *func_001190C0(u32 count, u32 size) {
    void *result;

    heap_lock(mp_libc_context[0]);
    result = calloc_r(mp_libc_context[0], count, size);
    heap_unlock(mp_libc_context[0]);
    return result;
}
/* localdecomp:end func_001190C0 */
TEXT_FILL(1);
