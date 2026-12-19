#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D090 */
extern void func_00126310(s32 *);
extern void func_00126300(s32 *);
s32 func_0012D090(void) {
    s32 a;
    u32 b;
    func_00126310(&a);
    b = (a & 0xFFFF1FFF) | 0x2000;
    func_00126300(&b);
    func_00126310(&b);
    func_00126300(&a);
    return ((b >> 13) & 7) == 0;
}
/* localdecomp:end func_0012D090 */
