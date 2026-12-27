#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005B2498 */
extern s32 mp_rand_us(void);

/* Returns a random number below the given modulus (the game's random value modulo it). */
s32 rand_below_mp_us(s32 modulus) {
    return mp_rand_us() % modulus;
}
/* localdecomp:end func_L39_005B2498 */
