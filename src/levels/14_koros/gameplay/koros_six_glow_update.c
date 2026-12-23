#include "common.h"

/* localdecomp:start func_L14_0034DD98 */
extern s32 D_L14_001DD3E0;
extern s32 D_L14_001DD3F8;
extern s32 D_L14_001DD410;
extern s32 D_L14_001DD3D8;
extern s32 D_L14_001DD3DC;
extern u8 D_L14_002B4A40[];
extern void func_L14_003AD768(void *);
/* Glow object update: on the first frame fills its pvars with the tables of points, sizes and
   colors for 6 glows, then runs the shared glow sprite update. */
void func_L14_0034DD98(u8 *moby) {
    s32 *vars = *(s32 **)(moby + 0x68);
    s32 near_color, far_color;
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        near_color = D_L14_001DD3D8;
        far_color = D_L14_001DD3DC;
        vars[5] = (s32)&D_L14_001DD3E0;
        vars[4] = (s32)&D_L14_001DD3F8;
        vars[3] = 6;
        vars[1] = (s32)D_L14_002B4A40;
        vars[7] = far_color;
        vars[2] = (s32)&D_L14_001DD410;
        vars[6] = near_color;
        vars[0] = 0;
        vars[8] = near_color;
    }
    func_L14_003AD768(moby);
}
/* localdecomp:end func_L14_0034DD98 */
