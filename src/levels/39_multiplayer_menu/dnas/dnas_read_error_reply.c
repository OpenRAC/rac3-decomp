#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D9610 */
s32 dnas_decode_error(s32, s32);

/* dnas_read_error_reply: Translate the single response code in data into error. Return the
 * consumed length or a negative status. */
s32 dnas_read_error_reply(s32 data, s32 length, s32 error) {
    s32 ret = dnas_decode_error(data, error);
    s32 n = ret;

    if (ret < 0) {
        return ret;
    }
    ret = length;
    ret ^= n;
    ret = ret ? -0x6A : n;
    return ret;
}
/* localdecomp:end func_L39_004D9610 */
