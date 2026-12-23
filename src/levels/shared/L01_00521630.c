#include "common.h"

/* localdecomp:start func_L01_00521630 */
extern s32 D_L01_001DC240_00521630;

extern s32 func_003EDBA8(s32, s32);
/* Type test of the class with type id D_L01_001DC240: returns 1 for its own id, else asks the
   base element class (func_003EDBA8). */
s32 func_L01_00521630(s32 element, s32 type_id) {
    if (type_id != D_L01_001DC240_00521630) return func_003EDBA8(element, type_id);
    return 1;
}
/* localdecomp:end func_L01_00521630 */

/* localdecomp:start func_L01_00521660 */
extern s32 D_L01_001DC240;
/* Returns the type id D_L01_001DC240. */
s32 func_L01_00521660(void) {
    return D_L01_001DC240;
}
/* localdecomp:end func_L01_00521660 */
