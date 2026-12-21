#include "common.h"

/* localdecomp:start func_L39_004E4F90 */
typedef struct CryptoRandomMixView_004E4F90 {
    s32 generate;
    s32 (*mix)(struct CryptoRandomMixView_004E4F90 *);
} CryptoRandomMixView_004E4F90;

/* crypto_random_mix: Call the generator's input mixing method. Return its result or -1 if
 * unavailable. */
s32 func_L39_004E4F90(CryptoRandomMixView_004E4F90 *generator) {
    if (generator == 0 || generator->mix == 0) {
        return -1;
    }
    return generator->mix(generator);
}
/* localdecomp:end func_L39_004E4F90 */

/* localdecomp:start func_L39_004E4FC8 */
typedef struct CryptoRandomBytesView_004E4FC8 {
    s32 (*generate)(struct CryptoRandomBytesView_004E4FC8 *, u8 *, s32);
} CryptoRandomBytesView_004E4FC8;

/* crypto_random_bytes: Ask generator for num bytes in buf. Return the method result or -1 if
 * unavailable. */
s32 func_L39_004E4FC8(CryptoRandomBytesView_004E4FC8 *generator, u8 *buf, s32 num) {
    if (generator == 0 || generator->generate == 0) {
        return -1;
    }
    return generator->generate(generator, buf, num);
}
/* localdecomp:end func_L39_004E4FC8 */

LINKER_REMNANT("asm/levels", func_L39_004E5000);
