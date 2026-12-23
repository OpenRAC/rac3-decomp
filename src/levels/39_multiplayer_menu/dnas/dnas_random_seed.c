#include "common.h"

/* localdecomp:start func_L39_004D0C60 */
__asm__(".extern D_L39_0046A088, 16");
extern unsigned long D_L39_0046A088[];

/* from rac4-decomp's func_003F6170 */
/* dnas_random_seed: Initialize the random state from the low 32 bits of seed. */
void func_L39_004D0C60(long seed) {
    D_L39_0046A088[0] = (unsigned long)(seed << 32) >> 32;
}
/* localdecomp:end func_L39_004D0C60 */
