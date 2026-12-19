#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern void func_0011D5F8(void *);
extern void *func_00119128(void *, u32, u32);
extern void func_0011D678(void *);

/* localdecomp:start func_00118FF0 */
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
void *func_001190C0(u32 count, u32 size) {
    void *result;

    func_0011D5F8(D_0019D880[0]);
    result = func_00119128(D_0019D880[0], count, size);
    func_0011D678(D_0019D880[0]);
    return result;
}
/* localdecomp:end func_001190C0 */
TEXT_FILL(1);
