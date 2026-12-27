#include "common.h"
#include "names/levels/level_18.h"

/* localdecomp:start func_L18_003E8408 */
extern s32 D_L18_001DF420;
/* Returns D_L18_001DF420 and writes 28 to *a2 when a1 is 1, otherwise returns 0; probably a moby
   class's lookup of a table by kind. */
s32 *aridia_class_data_get_kind1(s32 a0, s32 kind, s32 *size) {
    if (kind == 1) {
        *size = 28;
        return &D_L18_001DF420;
    }
    return 0;
}
/* localdecomp:end func_L18_003E8408 */
