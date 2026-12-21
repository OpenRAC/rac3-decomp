#include "common.h"

/* localdecomp:start func_L39_004E5250 */
extern s32 D_L39_0046D350[];

/* ssl_set_time_parser: Install the callback for decoding SSL timestamps. */
void func_L39_004E5250(s32 callback) {
    D_L39_0046D350[0] = callback;
}
/* localdecomp:end func_L39_004E5250 */
