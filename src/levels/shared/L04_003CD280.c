#include "common.h"

/* localdecomp:start func_L04_003CD280 */
extern s32 D_L04_001DE9F8;
extern s32 D_L04_001DEA08;

/* Returns the data table for query kind 0 or 1 and writes its size to `out_size`; returns 0 for
   other kinds. */
void *func_L04_003CD280(s32 arg0, s32 kind, s32 *out_size) {
    switch (kind) {                                 /* irregular */
    case 0:
        *out_size = 0xC;
        return &D_L04_001DE9F8;
    case 1:
        *out_size = 0x1C;
        return &D_L04_001DEA08;
    default:
        return 0;
    }
}
/* localdecomp:end func_L04_003CD280 */
