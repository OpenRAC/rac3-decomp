#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00127A48 */
extern int D_0019DD04;
extern char D_001C3700[];
extern s32 func_001274A0();

void func_00127A48(int c)
{
    int i;

    if (D_0019DD04 >= 0x7E) {
        D_0019DD04 = 0;
        D_001C3700[0x7F] = 0;
        func_001274A0(D_001C3700);
    }
    i = D_0019DD04;
    if (c == '\n') {
        D_0019DD04 = 0;
        D_001C3700[i] = c;
        D_001C3700[i + 1] = 0;
        func_001274A0(D_001C3700);
        return;
    }
    D_0019DD04 = i + 1;
    D_001C3700[i] = c;
}
/* localdecomp:end func_00127A48 */
