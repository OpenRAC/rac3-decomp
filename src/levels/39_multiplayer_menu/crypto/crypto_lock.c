#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004BECC0 */
__asm__(".extern D_L39_00464818, 16");
extern s32 (*crypto_lock_callback[])(void);

/* crypto_lock: Run the installed lock callback and return its result. Return 1 when locking is
 * disabled. */
s32 crypto_lock(void) {
    s32 (*fn)(void) = crypto_lock_callback[0];
    s32 ret;

    do {
        ret = 1;
        if (fn == 0) {
            break;
        }
        ret = fn();
    } while (0);
    return ret;
}
/* localdecomp:end func_L39_004BECC0 */
