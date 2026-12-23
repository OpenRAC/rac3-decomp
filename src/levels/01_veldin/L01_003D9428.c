#include "common.h"

/* localdecomp:start func_L01_003D9428 */
extern u8 D_L01_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_004AABF0(s32, s32, void *);
extern void func_L01_00451FE0(f32, f32, f32, f32, f32, f32, f32, f32, void *, s32, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void *func_L01_00452460(void *, s32, s32);
extern void func_00439300(void *);

/* Update of a breakable moby: once it has a pending hit, plays its class sound 0, throws its
   debris pieces, spawns a moby of class 0x1E80 at its place, drops bolts and calls func_00439300
   on it (probably removing it). */
void func_L01_003D9428(u8 *moby) {
    u8 *spawned;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_004AABF0(0, 0, moby);
        func_L01_00451FE0(2.0f, 3.0f, 2.0f, 4.0f, -1.0f, -1.0f, 1.0f, 1.0f, moby, 0x7F, D_L01_001D66B0, 255, 180, 0, 0, 35, 0, 3);
        spawned = func_L01_00452460(moby, 0x1E80, 0);
        if (spawned != 0) *(s32 *)(spawned + 0x98) = *(s32 *)(*(u8 **)(spawned + 0x24) + 0x10);
        func_L01_00451E78(moby, 1, 0.0f);
        func_00439300(moby);
    }
}
/* localdecomp:end func_L01_003D9428 */
