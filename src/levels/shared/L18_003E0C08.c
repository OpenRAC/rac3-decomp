#include "common.h"

/* localdecomp:start func_L18_003E0C08 */
extern s32 D_L18_001DF230;
/* When the second argument is 1, writes 28 through the third argument and returns the table at
   D_L18_001DF230; otherwise returns 0. The first argument is not used. */
s32 *func_L18_003E0C08(s32 a0, s32 query, s32 *value_out) {
    if (query == 1) {
        *value_out = 28;
        return &D_L18_001DF230;
    }
    return 0;
}
/* localdecomp:end func_L18_003E0C08 */
