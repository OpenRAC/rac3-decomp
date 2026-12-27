#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0044A7D0 */
extern u8 *hero_moby[];
/* Copies the eight bytes of lighting from the hero's body moby to this moby. */
void moby_lights_from_hero(struct Moby *moby) {
    moby->light = ((struct Moby *)hero_moby[0])->light;
}
/* localdecomp:end func_L01_0044A7D0 */
