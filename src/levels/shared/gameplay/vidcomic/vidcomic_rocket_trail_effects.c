#include "common.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L35_003A53C0 */
extern void vidcomic_rocket_fire_trail(s32);
extern void vidcomic_rocket_sparks(s32);
extern void vidcomic_rocket_glow(s32);
/* Calls `vidcomic_rocket_fire_trail`, `vidcomic_rocket_sparks` and `vidcomic_rocket_glow` on the same moby. */
void vidcomic_rocket_trail_effects(s32 moby) {
    vidcomic_rocket_fire_trail(moby);
    vidcomic_rocket_sparks(moby);
    vidcomic_rocket_glow(moby);
}
/* localdecomp:end func_L35_003A53C0 */
