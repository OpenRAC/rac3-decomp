#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194AF8 */
extern s32 D_00240B8C;
extern s32 func_001941C0(s32, s32, void *, s32, long);
extern s32 func_001390E0(void);
s32 func_00194AF8(void) {
    if (D_00240B8C == 0) {
        return func_001390E0();
    }
    func_001941C0(0x37, 0, 0, 0, 0);
    return 1;
}
/* localdecomp:end func_00194AF8 */
