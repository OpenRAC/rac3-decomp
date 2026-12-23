#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_003F01B8 */
/* Tints the moby red (color word 0x801010FF). */
void moby_tint_red(u8 *moby) {
    *(u32 *)(moby + 120) = 0x801010FF;
}
/* localdecomp:end func_L16_003F01B8 */
