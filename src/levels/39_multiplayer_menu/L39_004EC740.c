#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC740 */
/* ssl3_read_retry: Mark ssl as waiting for input. Count nonnegative result bytes toward the
 * handshake and return zero, or propagate a negative read status. */
s32 func_L39_004EC740(s32 *ssl, s32 result) {
    ssl[6] = 3;
    if (result >= 0) {
        ssl[16] += result;
        return 0;
    }
    return result;
}
/* localdecomp:end func_L39_004EC740 */
