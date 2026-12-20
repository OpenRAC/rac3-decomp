#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00190EC0(void);
/* --- end of declarations from other files --- */

extern s32 D_001EB760[];
extern s32 func_00126290(s32);

/* localdecomp:start func_00190EC0 */
void func_00190EC0(void) {
    if (!D_001EB760[14]) {
        func_00126290(D_001EB760[10]);
    }
}
/* localdecomp:end func_00190EC0 */
