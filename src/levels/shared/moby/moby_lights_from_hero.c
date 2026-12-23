#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0044A7D0 */
extern u8 *hero_moby[];
/* Copies the eight bytes of lighting at +0x38 from the hero's body moby to this moby. */
void moby_lights_from_hero(u8 *moby) {
    *(unsigned long *)(moby + 56) = *(unsigned long *)(hero_moby[0] + 56);
}
/* localdecomp:end func_L01_0044A7D0 */
