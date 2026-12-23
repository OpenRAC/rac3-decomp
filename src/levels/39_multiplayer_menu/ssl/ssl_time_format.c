#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E5260 */
extern s32 ssl_time_format_callback[];

/* ssl_time_format: Encode value in format into out within capacity. Return callback status or
 * zero if unset. */
s32 ssl_time_format(s32 value, s32 format, u8 *out, s32 capacity) {
    if (ssl_time_format_callback[0] != 0) {
        return ((s32 (*)(s32, s32, u8 *, s32))ssl_time_format_callback[0])(value, format, out, capacity);
    }
    return 0;
}
/* localdecomp:end func_L39_004E5260 */

LINKER_REMNANT("asm/levels", func_L39_004E5298);

/* localdecomp:start func_L39_004E52A0 */
/* ssl_set_time_formatter: Install the callback that writes SSL timestamps to a buffer. */
void ssl_set_time_formatter(s32 callback) {
    ssl_time_format_callback[0] = callback;
}
/* localdecomp:end func_L39_004E52A0 */
