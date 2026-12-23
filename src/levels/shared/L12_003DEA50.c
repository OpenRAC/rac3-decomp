#include "common.h"

/* localdecomp:start func_L12_003DEA50 */
extern char D_L12_001DF220;

/* from rac4-decomp's func_L01_003D78E0 */
void *func_L12_003DEA50(long class_id, long kind, int *count)
{
    if (kind == 0) {
        *count = 4;
        return &D_L12_001DF220;
    }
    return 0;
}
/* localdecomp:end func_L12_003DEA50 */
