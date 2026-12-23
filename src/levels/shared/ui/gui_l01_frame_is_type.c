#include "common.h"

/* localdecomp:start func_L01_0051E0D0 */
extern s32 D_L01_001DC180_0051E0D0;

extern s32 func_003EDBA8(s32, s32);
/* Type test of the class with type id D_L01_001DC180: returns 1 for its own id, else asks the
   base element class (func_003EDBA8). */
s32 func_L01_0051E0D0(s32 element, s32 type_id) {
    if (type_id != D_L01_001DC180_0051E0D0) return func_003EDBA8(element, type_id);
    return 1;
}
/* localdecomp:end func_L01_0051E0D0 */

/* localdecomp:start func_L01_0051E100 */
extern s32 D_L01_001DC180_0051E100;
/* Returns the type id D_L01_001DC180. */
s32 func_L01_0051E100(void) {
    return D_L01_001DC180_0051E100;
}
/* localdecomp:end func_L01_0051E100 */
