#include "common.h"

/* localdecomp:start func_L01_003BE3A0 */
extern void func_L01_003BE4B0(void *);
extern void func_L01_003BE3A0(void *);

extern void func_L01_003BE3D0();
/* Draw callback for a moby: draws the effects attached to its joints, first the camera-dependent
   glow at joint 11, then the three sprites at joint 8. */
void func_L01_003BE3A0(void *moby) {
    func_L01_003BE3D0(moby);
    func_L01_003BE4B0(moby);
}
/* localdecomp:end func_L01_003BE3A0 */
