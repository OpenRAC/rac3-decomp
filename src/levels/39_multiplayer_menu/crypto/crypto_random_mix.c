#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E4F90 */
typedef struct CryptoRandomMixMethod {
    s32 generate;
    s32 (*mix)(struct CryptoRandomMixMethod *);
} CryptoRandomMixMethod;

/* crypto_random_mix: Call the generator's input mixing method. Return its result or -1 if
 * unavailable. */
s32 crypto_random_mix(CryptoRandomMixMethod *generator) {
    if (generator == 0 || generator->mix == 0) {
        return -1;
    }
    return generator->mix(generator);
}
/* localdecomp:end func_L39_004E4F90 */

/* localdecomp:start func_L39_004E4FC8 */
typedef struct CryptoRandomBytesMethod {
    s32 (*generate)(struct CryptoRandomBytesMethod *, u8 *, s32);
} CryptoRandomBytesMethod;

/* crypto_random_bytes: Ask generator for num bytes in buf. Return the method result or -1 if
 * unavailable. */
s32 crypto_random_bytes(CryptoRandomBytesMethod *generator, u8 *buf, s32 num) {
    if (generator == 0 || generator->generate == 0) {
        return -1;
    }
    return generator->generate(generator, buf, num);
}
/* localdecomp:end func_L39_004E4FC8 */

LINKER_REMNANT("asm/levels", func_L39_004E5000);
