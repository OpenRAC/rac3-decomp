#include "common.h"

/* localdecomp:start func_L14_00363510 */
extern s32 D_L14_001DDA08;
extern s32 D_L14_001DDA10;
extern s32 D_L14_001DD9F0;
extern s32 D_L14_001DDA18;
extern s32 D_L14_001DDA00;
extern s32 D_L14_001DDA04;
extern void func_L14_003AD768(void *);
/* Update of a glow emitter: on the first frame fills its pvars with one emitter's point, size
   and color tables, then runs the shared update. */
void func_L14_00363510(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 x, y;
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        x = D_L14_001DDA00;
        y = D_L14_001DDA04;
        pvars[5] = (s32)&D_L14_001DDA08;
        pvars[4] = (s32)&D_L14_001DDA10;
        pvars[3] = 1;
        pvars[1] = (s32)&D_L14_001DD9F0;
        pvars[7] = y;
        pvars[2] = (s32)&D_L14_001DDA18;
        pvars[6] = x;
        pvars[0] = 0;
        pvars[8] = x;
    }
    func_L14_003AD768(moby);
}
/* localdecomp:end func_L14_00363510 */
