#include "common.h"

/* localdecomp:start func_L01_003BE098 */
extern s32 D_L01_001DEA30;
/* Class interface data lookup: for kind 1 returns D_L01_001DEA30 and writes its size, 28, to the
   third argument; any other kind returns 0 and writes nothing. */
s32 *func_L01_003BE098(s32 class_id, s32 kind, s32 *size_out) {
    if (kind == 1) {
        *size_out = 28;
        return &D_L01_001DEA30;
    }
    return 0;
}
/* localdecomp:end func_L01_003BE098 */
