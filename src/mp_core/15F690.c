#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015F690(u32 *, const u32 *);
/* --- end of declarations from other files --- */

extern void *func_0011D380(void *, const void *, u32);
extern void func_0015C448(u32 *, const u32 *);

/* localdecomp:start func_0015F690 */
void func_0015F690(u32 *dst, const u32 *src) {
    u32 left[32];
    u32 right[32];

    /* PAL copies back only the low 16 words of the 32-word sum. */
    func_0011D380(left, dst, 64);
    func_0011D380(right, src, 64);
    func_0015C448(left, right);
    func_0011D380(dst, left, 64);
}
/* localdecomp:end func_0015F690 */
