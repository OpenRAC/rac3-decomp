#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D380(void *, const void *, u32);
extern void func_0015C688(u32 *, u32);

/* localdecomp:start func_0015B9A0 */
void func_0015B9A0(void *dst, const void *src, u32 value) {
    u32 temp[32];

    func_0011D380(temp, src, sizeof(temp));
    func_0015C688(temp, value);
    func_0011D380(dst, temp, sizeof(temp));
}
/* localdecomp:end func_0015B9A0 */
