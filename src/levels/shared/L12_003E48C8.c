#include "common.h"

/* localdecomp:start func_L12_003E48C8 */
extern char D_L12_001DF290;

/* from rac4-decomp's func_L01_003D78E0 */
void *func_L12_003E48C8(s32 class_id, s32 kind, s32 *count)
{
    if (kind == 0) {
        *count = 4;
        return &D_L12_001DF290;
    }
    return 0;
}
/* localdecomp:end func_L12_003E48C8 */
