#include "common.h"

/* localdecomp:start func_L39_004BECF0 */
extern s32 func_L39_004BECC0(void);
extern s32 (*D_L39_0046481C)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

/* crypto_add_lock: Add delta to counter under the specified lock or use the atomic callback.
 * Return the new count or -1 on lock failure. */
s32 func_L39_004BECF0(void *counter, s32 delta, s32 lock_type, char *file, s32 line) {
    s32 *value = counter;
    s32 ret;

    if (D_L39_0046481C != 0) {
        ret = D_L39_0046481C(value, delta, lock_type, file, line);
    } else {
        if (((s32 (*)(s32, s32, char *, s32))func_L39_004BECC0)(9, lock_type, file, line) == 0) {
            ret = -1;
        } else {
            ret = *value + delta;
            *value = ret;
            if (((s32 (*)(s32, s32, char *, s32))func_L39_004BECC0)(10, lock_type, file, line) == 0) {
                ret = -1;
            }
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004BECF0 */

LINKER_REMNANT("asm/levels", func_L39_004BEDA8);

/* localdecomp:start func_L39_004BEDB0 */
extern s32 func_00126A28(void);
extern s64 (*D_L39_00464820)(void) __attribute__((section(".data")));

/* crypto_thread_id: Return the callback's thread identifier or the platform default. */
s64 func_L39_004BEDB0(void) {
    s64 ret;

    if (D_L39_00464820 == 0) {
        ret = func_00126A28();
    } else {
        ret = D_L39_00464820();
    }
    return ret;
}
/* localdecomp:end func_L39_004BEDB0 */

/* localdecomp:start func_L39_004BEDE8 */
extern s32 D_L39_00464898 __attribute__((section(".data")));

/* OpenSSL's CRYPTO_mem_ctrl */
/* CRYPTO_mem_ctrl: Apply mode to memory tracking flags and return their previous value. */
s32 func_L39_004BEDE8(s32 mode) {
    s32 ret = D_L39_00464898;

    switch (mode) {
    case 1:
        D_L39_00464898 |= 1;
        break;
    case 0:
        D_L39_00464898 &= ~1;
        break;
    case 3:
        D_L39_00464898 &= ~2;
        break;
    case 2:
        if (D_L39_00464898 & 1) {
            D_L39_00464898 |= 2;
        }
        break;
    case 8:
        ret = D_L39_00464898;
        break;
    default:
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004BEDE8 */
