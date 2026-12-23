#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E5008 */
extern void CRYPTO_free(void *);

typedef struct CryptoRandomGenerator {
    s32 generate;
    s32 mix;
    void (*control)(void *, s32, void *);
    s32 state;
    s32 flags;
} CryptoRandomGenerator;

/* crypto_random_cleanup: Send cleanup command 2 to generator and free an owned wrapper. */
void crypto_random_cleanup(CryptoRandomGenerator *generator) {
    if (generator == 0) {
        return;
    }
    if (generator->control != 0) {
        generator->control(generator, 2, generator);
    }
    if (generator->flags & 1) {
        CRYPTO_free(generator);
    }
}
/* localdecomp:end func_L39_004E5008 */
