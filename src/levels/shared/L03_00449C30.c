#include "common.h"

/* localdecomp:start func_L03_00449C30 */
extern s32 D_L01_0021F6C0[];
extern s32 func_L03_00449C80(void *a0, s32 a1);
/* Calls func_L03_00449C80 with entry a1 of the table D_L01_0021F6C0; returns 0 for -1 or an
   empty entry. */
s32 func_L03_00449C30(void *a0, s32 index) {
    s32 entry;
    if (index == -1) return 0;
    entry = D_L01_0021F6C0[index];
    if (entry == 0) return 0;
    return func_L03_00449C80(a0, entry);
}
/* localdecomp:end func_L03_00449C30 */
