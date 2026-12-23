#include "common.h"

/* localdecomp:start func_L04_00313D88 */
extern s32 D_L04_001DC558;
extern s32 D_L04_001DC578;

/* Returns one of two tables by kind (1 or 6) and writes its length or size to size_out; returns
   0 for other kinds. */
void *func_L04_00313D88(s32 arg0, s32 kind, s32 *size_out) {
    switch (kind) {                                 /* irregular */
    case 1:
        *size_out = 0x1C;
        return &D_L04_001DC558;
    case 6:
        *size_out = 4;
        return &D_L04_001DC578;
    default:
        return 0;
    }
}
/* localdecomp:end func_L04_00313D88 */
