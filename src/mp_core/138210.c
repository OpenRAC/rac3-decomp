#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00138210 */
extern void (*D_001CADC8)(s32);
extern void *D_001CADCC;
extern s32 D_001CADD0;
extern s32 D_0019FC24;

void func_00138210(void) {
    void (*fn)(s32) = D_001CADC8;

    if (fn != 0 && D_0019FC24 == 0) {
        void *old = CpuLoadGp(&D_001CADCC);
        fn(D_001CADD0);
        CpuSetGp(old);
    }
}
/* localdecomp:end func_00138210 */
