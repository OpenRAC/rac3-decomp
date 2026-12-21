#include "common.h"

/* localdecomp:start func_L39_00518928 */
u32 func_L39_00518A60(s32);

/* byte_swap_u16_wrapper: Calls the 16 bit byte swap (func_L39_00518A60) on the low 16 bits of the argument.
 * Parameter arg0 is the value. */
void func_L39_00518928(s32 arg0) {
    func_L39_00518A60(arg0 & 0xFFFF);
}
/* localdecomp:end func_L39_00518928 */
