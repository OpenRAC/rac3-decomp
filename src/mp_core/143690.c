#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_00143690();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00143690 */
extern s32 func_00147778();
typedef struct { u32 x0; u32 x4; u32 x8; } S_136010;
extern char D_001B6948[];
/* from rac4-decomp's func_00142550 */
u32 func_00143690(s32 arg0, S_136010 *arg1, s32 arg2, u32 arg3) {
    s32 temp_v0;
    u32 temp_a0;
    temp_v0 = ((u32) ((arg1->x8 + arg3) - 1) / arg3) * arg3;
    temp_a0 = temp_v0 + arg2;
    if ((u32) (arg1->x0 + arg1->x4) < temp_a0) {
        func_00147778(arg0, D_001B6948);
        return 0;
    }
    arg1->x8 = temp_a0;
    return temp_v0;
}
/* localdecomp:end func_00143690 */
