#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s16 D_001A30D8_0017E480;
extern s32 func_0014AFD0(s32 *);
extern s32 func_0017DC48(void);

/* localdecomp:start func_0017E2D0 */
s32 func_0017E2D0(void) {
    s32 time = 0;

    func_0014AFD0(&time);
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    return func_0017DC48();
}
/* localdecomp:end func_0017E2D0 */
