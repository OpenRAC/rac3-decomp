#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001A183C;
extern s32 D_001A1840;
extern s32 func_0013B838(s32 mode, s32 *cmd, s32 *result);
extern s32 func_00126270(s32);

/* localdecomp:start func_0013B188 */
s32 func_0013B188(void) {
    if (D_001A183C >= 0) {
        func_0013B838(0, 0, 0);
        func_00126270(D_001A183C);
        D_001A183C = -1;
        func_00126270(D_001A1840);
    }
    return 1;
}
/* localdecomp:end func_0013B188 */
