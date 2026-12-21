#include "common.h"

/* localdecomp:start func_L39_004E5260 */
extern s32 D_L39_0046D354[];

/* ssl_time_format: Encode value in format into out within capacity. Return callback status or
 * zero if unset. */
s32 func_L39_004E5260(s32 value, s32 format, u8 *out, s32 capacity) {
    if (D_L39_0046D354[0] != 0) {
        return ((s32 (*)(s32, s32, u8 *, s32))D_L39_0046D354[0])(value, format, out, capacity);
    }
    return 0;
}
/* localdecomp:end func_L39_004E5260 */

LINKER_REMNANT("asm/levels", func_L39_004E5298);

/* localdecomp:start func_L39_004E52A0 */
/* ssl_set_time_formatter: Install the callback that writes SSL timestamps to a buffer. */
void func_L39_004E52A0(s32 callback) {
    D_L39_0046D354[0] = callback;
}
/* localdecomp:end func_L39_004E52A0 */
