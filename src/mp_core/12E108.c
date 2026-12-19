#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012E108 */
int func_0012CD60(void);
int func_0012CDB0(void);
extern s32 func_0012E010_0012E108();

s32 func_0012E108(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 di;
    s32 r;

    di = func_0012CD60();
    r = func_0012E010_0012E108(a0, a1, a2, a3);
    if (di) {
        func_0012CDB0();
    }
    return r;
}
/* localdecomp:end func_0012E108 */
