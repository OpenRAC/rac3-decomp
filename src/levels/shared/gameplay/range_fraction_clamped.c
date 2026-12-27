#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034DA70 */
/* m2c3 */
f32 range_fraction_clamped(s32 arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 fparg;

    fparg = fparg0;
    if (fparg2 < fparg) {
        fparg = fparg2;
    } else if (fparg < fparg1) {
        fparg = fparg1;
    }
    if (arg0 == 0) {
        fparg = (fparg2 + fparg1) - fparg;
    }
    return (fparg - fparg1) / (fparg2 - fparg1);
}
/* localdecomp:end func_L30_0034DA70 */
