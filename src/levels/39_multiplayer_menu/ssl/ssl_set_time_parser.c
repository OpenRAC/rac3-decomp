#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E5250 */
extern s32 ssl_time_parse_callback[];

/* ssl_set_time_parser: Install the callback for decoding SSL timestamps. */
void ssl_set_time_parser(s32 callback) {
    ssl_time_parse_callback[0] = callback;
}
/* localdecomp:end func_L39_004E5250 */
