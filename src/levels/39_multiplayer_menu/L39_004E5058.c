#include "common.h"

/* localdecomp:start func_L39_004E5058 */
typedef struct CryptoRandomReseedView_004E5058 {
    char _p0[8];
    s32 (*control)(struct CryptoRandomReseedView_004E5058 *, s32, s32 *);
} CryptoRandomReseedView_004E5058;

/* crypto_random_reseed: Pass mode by address to generator command 0x10. Return the control
 * result or zero if unavailable. */
s32 func_L39_004E5058(CryptoRandomReseedView_004E5058 *generator, s32 mode) {
    if (generator == 0 || generator->control == 0) {
        return 0;
    }
    return generator->control(generator, 0x10, &mode);
}
/* localdecomp:end func_L39_004E5058 */
