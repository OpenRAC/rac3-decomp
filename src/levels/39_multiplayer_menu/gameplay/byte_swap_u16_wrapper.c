#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00518928 */
u32 byte_swap_u16(s32);

/* byte_swap_u16_wrapper: Calls the 16 bit byte swap (`byte_swap_u16`) on the low 16 bits of the argument.
 * Parameter arg0 is the value. */
void byte_swap_u16_wrapper(s32 arg0) {
    byte_swap_u16(arg0 & 0xFFFF);
}
/* localdecomp:end func_L39_00518928 */
