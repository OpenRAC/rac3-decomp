#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287FA0 */
extern int D_001A43E8[];
extern int D_002403F8_00287FA0;
extern int D_002403FC;
extern int D_002403F8_00287FA0;

void func_00287FA0(void)
{
    if (D_001A43E8[0] != 2) {
        D_002403F8_00287FA0 = 4;
        return;
    }
    if (D_002403FC & 0x806)
        D_002403F8_00287FA0 = 12;
}
/* localdecomp:end func_00287FA0 */
