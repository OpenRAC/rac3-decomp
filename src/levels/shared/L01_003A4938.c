#include "common.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_003A4938 */
extern s32 D_L01_001DE2C0;
extern s32 D_L01_001DE2E0;
/* Returns the data block for a query id (5 or 1) and stores its size in bytes in out_size;
   returns 0 for any other id. a0 is unused. */
s32 *func_L01_003A4938(s32 a0, s32 query, s32 *out_size) {
    switch (query) {
    case 5:
        *out_size = 12;
        return &D_L01_001DE2E0;
    case 1:
        *out_size = 28;
        return &D_L01_001DE2C0;
    }
    return 0;
}
/* localdecomp:end func_L01_003A4938 */
