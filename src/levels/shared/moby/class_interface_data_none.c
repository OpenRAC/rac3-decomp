#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0041B2C0 */
/* Class interface lookup for a class with no data: sets both outputs to 0 and returns 0. The
   moby is not used. */
s32 class_interface_data_none(s32 moby, s32 *out_first, s32 *out_second) {
    *out_second = 0;
    *out_first = 0;
    return 0;
}
/* localdecomp:end func_L40_0041B2C0 */
