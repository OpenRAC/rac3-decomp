#include "common.h"

/* localdecomp:start func_L04_004700B8 */
extern u32 D_001D545C[];
extern s32 D_L04_002F1D30[];
extern s32 D_L04_001EE9A0[];
/* Searches the current level's slice of a value table for the given value. Returns its index, -1
   if it is not there, or 0 when the level number is 19 or more. */
s32 func_L04_004700B8(s32 value) {
    u32 level;
    s32 i;
    level = D_001D545C[0];
    if (level >= 19) {
        return 0;
    }
    for (i = D_L04_002F1D30[level]; i < D_L04_002F1D30[level + 1]; i++) {
        if (D_L04_001EE9A0[i] == value) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L04_004700B8 */
