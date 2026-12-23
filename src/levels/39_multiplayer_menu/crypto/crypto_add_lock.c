#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004BECF0 */
extern s32 crypto_lock(void);
extern s32 (*crypto_add_lock_callback)(s32 *, s32, s32, char *, s32) __attribute__((section(".data")));

/* crypto_add_lock: Add delta to counter under the specified lock or use the atomic callback.
 * Return the new count or -1 on lock failure. */
s32 crypto_add_lock(void *counter, s32 delta, s32 lock_type, char *file, s32 line) {
    s32 *value = counter;
    s32 ret;

    if (crypto_add_lock_callback != 0) {
        ret = crypto_add_lock_callback(value, delta, lock_type, file, line);
    } else {
        if (((s32 (*)(s32, s32, char *, s32))crypto_lock)(9, lock_type, file, line) == 0) {
            ret = -1;
        } else {
            ret = *value + delta;
            *value = ret;
            if (((s32 (*)(s32, s32, char *, s32))crypto_lock)(10, lock_type, file, line) == 0) {
                ret = -1;
            }
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004BECF0 */

LINKER_REMNANT("asm/levels", func_L39_004BEDA8);

/* localdecomp:start func_L39_004BEDB0 */
extern s32 console_process_id(void);
extern s64 (*crypto_thread_id_callback)(void) __attribute__((section(".data")));

/* crypto_thread_id: Return the callback's thread identifier or the platform default. */
s64 crypto_thread_id(void) {
    s64 ret;

    if (crypto_thread_id_callback == 0) {
        ret = console_process_id();
    } else {
        ret = crypto_thread_id_callback();
    }
    return ret;
}
/* localdecomp:end func_L39_004BEDB0 */

/* localdecomp:start func_L39_004BEDE8 */
extern s32 crypto_mem_flags __attribute__((section(".data")));

/* OpenSSL's CRYPTO_mem_ctrl */
/* CRYPTO_mem_ctrl: Apply mode to memory tracking flags and return their previous value. */
s32 CRYPTO_mem_ctrl(s32 mode) {
    s32 ret = crypto_mem_flags;

    switch (mode) {
    case 1:
        crypto_mem_flags |= 1;
        break;
    case 0:
        crypto_mem_flags &= ~1;
        break;
    case 3:
        crypto_mem_flags &= ~2;
        break;
    case 2:
        if (crypto_mem_flags & 1) {
            crypto_mem_flags |= 2;
        }
        break;
    case 8:
        ret = crypto_mem_flags;
        break;
    default:
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004BEDE8 */
