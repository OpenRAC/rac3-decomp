#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013AAF0 */
u32 func_0013AAF0(u32 a) {
    if ((a >> 28) == 7) {
        a &= 0x0FFFFFFF;
        a |= 0x80000000;
    }
    return a;
}
/* localdecomp:end func_0013AAF0 */

/* localdecomp:start func_0013AB18 */
void func_0013AB18(void *dst, s32 n)
{
    char *p = dst;

    while (--n != -1) {
        *p++ = 0;
    }
}
/* localdecomp:end func_0013AB18 */
