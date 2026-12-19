#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001A2AA0;
extern s32 func_00151E40(s32, u8 *);

/* localdecomp:start func_001658B8 */
s32 func_001658B8(void) {
    if (D_001A2AA0 == 0) {
        if (func_00151E40(-1, 0) == 0) {
            D_001A2AA0 = 1;
        } else {
            D_001A2AA0 = 2;
        }
    }
    return D_001A2AA0;
}
/* localdecomp:end func_001658B8 */
