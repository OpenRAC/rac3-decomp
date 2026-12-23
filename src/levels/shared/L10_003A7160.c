#include "common.h"

/* localdecomp:start func_L10_003A7160 */
extern void func_L01_004450F0(u8 *, s32, s32);

/* Sets the moby to the state it is already in (sub-state 1), so that the state's entry code runs
   again. Does nothing for a null pointer. */
void func_L10_003A7160(u8 *obj) {
    if (obj != 0) {
        func_L01_004450F0(obj, obj[32], 1);
    }
}
/* localdecomp:end func_L10_003A7160 */
