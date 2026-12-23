#include "common.h"

/* localdecomp:start func_L39_004E51C0 */
extern s32 D_L39_0046D34C[];

/* ssl_time_cmp: Compare left and right using the time callback, forwarding both extra arguments.
 * Return its ordering or zero if unset. */
s32 func_L39_004E51C0(s32 left, s32 right, s32 extra1, s32 extra2) {
    if (D_L39_0046D34C[0] != 0) {
        return ((s32 (*)(s32, s32, s32, s32))D_L39_0046D34C[0])(left, right, extra1, extra2);
    }
    return 0;
}
/* localdecomp:end func_L39_004E51C0 */

LINKER_REMNANT("asm/levels", func_L39_004E51F8);
