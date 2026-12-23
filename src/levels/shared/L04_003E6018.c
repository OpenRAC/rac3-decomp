#include "common.h"

/* localdecomp:start func_L04_003E6018 */
extern s32 D_L04_001DF2A0;
/* For request 1, returns a pointer to a data table and stores 28 in count; returns 0 for any
   other request. */
s32 *func_L04_003E6018(s32 a0, s32 request, s32 *count) {
    if (request == 1) {
        *count = 28;
        return &D_L04_001DF2A0;
    }
    return 0;
}
/* localdecomp:end func_L04_003E6018 */
