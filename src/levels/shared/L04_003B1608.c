#include "common.h"

/* localdecomp:start func_L04_003B1608 */
extern s32 D_L04_001DE418;
extern s32 D_L04_001DE438;
extern s32 D_L04_001DE448;

/* Returns the data table for a query kind (1, 2 or 5) and writes its size to `out_size`; returns
   0 for other kinds. */
s32 func_L04_003B1608(s32 a0, s32 kind, s32 *out_size) {
    switch (kind) {
    case 5:
        *out_size = 0xC;
        return (s32)&D_L04_001DE448;
    case 1:
        *out_size = 0x1C;
        return (s32)&D_L04_001DE418;
    case 2:
        *out_size = 0xC;
        return (s32)&D_L04_001DE438;
    default:
        return 0;
    }
}
/* localdecomp:end func_L04_003B1608 */
