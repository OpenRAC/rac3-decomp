#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_002999C0 */
struct S { char pad[0x164]; int a; int b; };
extern struct S D_001A43E0;
void func_002999C0(void)
{
    if (D_001A43E0.a < 0) {
        D_001A43E0.b = 0;
        D_001A43E0.a = 0x20;
    }
}
/* localdecomp:end func_002999C0 */
