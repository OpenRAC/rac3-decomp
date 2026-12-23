#include "common.h"
#include "names/levels/level_02.h"
#include "names/variants/levels/02_florana/gameplay/florana_thrower_projectile_trail_clear.h"

/* localdecomp:start func_L02_003519F0 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 zero_vector[2];

/* Empties the 30-entry trail history that the thrown projectile keeps in its owner's pvars:
   resets the head, count and timer and zeroes the positions at the old head and in slot 0. */
void florana_thrower_projectile_trail_clear(u8 *projectile) {
    u8 *owner_pvars = *(u8 **)(*(u8 **)(projectile + 0xB8) + 0x68);
    u128_t *zero;
    s32 i;
    zero = (u128_t *)zero_vector;
    for (i = 0x1D; i >= 0; i--) {
        *(u128_t *)(owner_pvars + 0x310 + *(s32 *)(owner_pvars + 0x914) * 16) = *zero;
        *(s32 *)(owner_pvars + 0x914) = 0;
        *(s32 *)(owner_pvars + 0x918) = 0;
        *(s32 *)(owner_pvars + 0x910) = 0;
    }
}
/* localdecomp:end func_L02_003519F0 */
