#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L01_003B0F10);

/* localdecomp:start func_L01_003B0F18 */
extern void carrier_joint_glows_draw(void *);
extern void carrier_glows_draw(void *);

extern void carrier_muzzle_glow_draw();
/* Runs `carrier_muzzle_glow_draw` and then `carrier_joint_glows_draw` on the same argument. */
void carrier_glows_draw(void *moby) {
    carrier_muzzle_glow_draw(moby);
    carrier_joint_glows_draw(moby);
}
/* localdecomp:end func_L01_003B0F18 */
