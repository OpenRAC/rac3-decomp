#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00194518(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194518 */
extern s32 *D_00240BA0[2];
extern s32 D_00240BC0;
extern s32 func_00193590(void);
s32 func_00194518(void) {
    s32 *p = D_00240BA0[D_00240BC0];
    *p = *p + 1;
    return func_00193590();
}
/* localdecomp:end func_00194518 */
