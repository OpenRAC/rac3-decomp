#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003F01B8 */
/* Tints the moby red (color word 0x801010FF). */
void moby_tint_red(struct Moby *moby) {
    moby->glow_color = 0x801010FF;
}
/* localdecomp:end func_L16_003F01B8 */
