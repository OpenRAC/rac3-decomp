#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D0C60 */
__asm__(".extern D_L39_0046A088, 16");
extern unsigned long dnas_random_state[];

/* from rac4-decomp's func_003F6170 */
/* dnas_random_seed: Initialize the random state from the low 32 bits of seed. */
void dnas_random_seed(long seed) {
    dnas_random_state[0] = (unsigned long)(seed << 32) >> 32;
}
/* localdecomp:end func_L39_004D0C60 */
