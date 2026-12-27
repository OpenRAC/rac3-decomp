#include "common.h"
#include "structs/moby.h"
#include "vu0.h"



/* localdecomp:start func_L01_003CFAE8 */
extern s32 D_L01_001DF328[2];

/* For kind 0, writes 4 to *count and returns the table at D_L01_001DF328; returns 0 for any
   other kind. The first argument is unused. */
s32 *func_L01_003CFAE8(s32 unused, s32 kind, s32 *count) {
    if (kind == 0) {
        *count = 4;
        return D_L01_001DF328;
    }
    return 0;
}
/* localdecomp:end func_L01_003CFAE8 */
