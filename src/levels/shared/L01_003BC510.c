#include "common.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_003BC510 */
extern s32 D_L01_001DE970;
/* Class interface data lookup: for kind 3 returns D_L01_001DE970 and writes its size, 8, to the
   third argument; any other kind returns 0 and writes nothing. */
s32 *func_L01_003BC510(s32 class_id, s32 kind, s32 *size_out) {
    if (kind == 3) {
        *size_out = 8;
        return &D_L01_001DE970;
    }
    return 0;
}
/* localdecomp:end func_L01_003BC510 */
