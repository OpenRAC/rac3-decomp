#include "common.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_003A0710 */
extern s32 D_L01_001DE278;
extern s32 D_L01_001DE298;
extern s32 D_L01_001DE2A8;

/* Returns the data block for a query id (5, 1 or 2) and stores its size in bytes in out_size;
   returns 0 for any other id. a0 is unused. */
s32 *func_L01_003A0710(s32 a0, s32 query, s32 *out_size) {
    switch (query) {
    case 5:
        *out_size = 0xC;
        return &D_L01_001DE2A8;
    case 1:
        *out_size = 0x1C;
        return &D_L01_001DE278;
    case 2:
        *out_size = 0xC;
        return &D_L01_001DE298;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_003A0710 */
