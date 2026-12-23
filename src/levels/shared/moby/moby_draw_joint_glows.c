#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003BE3A0 */
extern void moby_joint_sprites_draw(void *);
extern void moby_draw_joint_glows(void *);

extern void moby_joint_glow_draw();
/* Draw callback for a moby: draws the effects attached to its joints, first the camera-dependent
   glow at joint 11, then the three sprites at joint 8. */
void moby_draw_joint_glows(void *moby) {
    moby_joint_glow_draw(moby);
    moby_joint_sprites_draw(moby);
}
/* localdecomp:end func_L01_003BE3A0 */
