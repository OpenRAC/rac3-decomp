#include "structs/mp_heap.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

#include "assert.h"

extern s32 D_00241604;
extern HeapInfo func_0011E670(void);
extern void *func_0011C7B8(u32);
extern void func_0011C810(void *block);

/* localdecomp:start func_00198608 */
void *func_00198608(s32 size) {
    HeapInfo heap = func_0011E670();

    D_00241604 = heap.allocated + size;
    if (D_00241604 > 0xC4000) {
        ASSERT(0);
    }
    return func_0011C7B8(size);
}
/* localdecomp:end func_00198608 */

/* localdecomp:start func_00198660 */
void func_00198660(void *block) {
    HeapInfo heap;

    func_0011C810(block);
    heap = func_0011E670();
    D_00241604 = heap.allocated;
}
/* localdecomp:end func_00198660 */
