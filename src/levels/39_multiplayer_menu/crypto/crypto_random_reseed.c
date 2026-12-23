#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E5058 */
typedef struct CryptoRandomControlMethod {
    char _p0[8];
    s32 (*control)(struct CryptoRandomControlMethod *, s32, s32 *);
} CryptoRandomControlMethod;

/* crypto_random_reseed: Pass mode by address to generator command 0x10. Return the control
 * result or zero if unavailable. */
s32 crypto_random_reseed(CryptoRandomControlMethod *generator, s32 mode) {
    if (generator == 0 || generator->control == 0) {
        return 0;
    }
    return generator->control(generator, 0x10, &mode);
}
/* localdecomp:end func_L39_004E5058 */
