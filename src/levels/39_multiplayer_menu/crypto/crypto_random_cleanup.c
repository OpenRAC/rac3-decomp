#include "common.h"

/* localdecomp:start func_L39_004E5008 */
extern void func_L39_004BEF28(void *);

typedef struct CryptoRandomCleanupView_004E5008 {
    s32 generate;
    s32 mix;
    void (*control)(void *, s32, void *);
    s32 state;
    s32 flags;
} CryptoRandomCleanupView_004E5008;

/* crypto_random_cleanup: Send cleanup command 2 to generator and free an owned wrapper. */
void func_L39_004E5008(CryptoRandomCleanupView_004E5008 *generator) {
    if (generator == 0) {
        return;
    }
    if (generator->control != 0) {
        generator->control(generator, 2, generator);
    }
    if (generator->flags & 1) {
        func_L39_004BEF28(generator);
    }
}
/* localdecomp:end func_L39_004E5008 */
