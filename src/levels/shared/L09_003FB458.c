#include "common.h"

/* localdecomp:start func_L09_003FB458 */
extern u8 D_L09_001D66B0[];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of a breakable object: on any hit it plays its sound, throws debris pieces, drops bolts
   and removes itself. */
void func_L09_003FB458(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 31, D_L09_001D66B0, 255, 180, 0, 0, 35, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L09_003FB458 */
