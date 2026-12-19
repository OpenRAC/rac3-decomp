#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013B900 */
extern void func_00126290(s32);
extern s32 *D_001CB0A8;
extern s32 *D_001CB0AC;
extern s32 *D_001CB0B0;
extern s32 D_001A1840;
void func_0013B900(u32 a) {
    s32 *q = (s32 *)(a | 0x20000000);
    if (D_001CB0A8) *D_001CB0A8 = q[0];
    if (D_001CB0AC) *D_001CB0AC = q[1];
    if (D_001CB0B0) *D_001CB0B0 = q[0x24];
    func_00126290(D_001A1840);
}
/* localdecomp:end func_0013B900 */
