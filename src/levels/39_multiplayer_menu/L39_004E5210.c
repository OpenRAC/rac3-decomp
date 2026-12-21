#include "common.h"

/* localdecomp:start func_L39_004E5210 */
extern s32 D_L39_0046D350[];

/* ssl_time_parse: Decode length bytes of data in format into out with the registered callback.
 * Return its status or zero if unset. */
s32 func_L39_004E5210(s32 *data, s32 length, s32 format, s32 out) {
    if (D_L39_0046D350[0] != 0) {
        return ((s32 (*)(s32 *, s32, s32, s32))D_L39_0046D350[0])(data, length, format, out);
    }
    return 0;
}
/* localdecomp:end func_L39_004E5210 */

LINKER_REMNANT("asm/levels", func_L39_004E5248);
