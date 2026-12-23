#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_00354030 */
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern s32 func_L01_004AAC98(s32, s32, u8 *, s32);
/* Blows the moby up: an explosion at its position, its pieces thrown with 0.7 times the velocity
   at pvar +0x1D0, and a sound of class 0x165C. */
void func_L14_00354030(u8 *moby) {
    vu0_v4 velocity;
    u8 *vars = *(u8 **)(moby + 0x68);
    func_L01_003303B8(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f,
                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_0038CE20(&velocity, vars + 0x1D0, 0.7f);
    func_L01_00452310(moby, 0x3FF, &velocity, 1, 0x28, 0.8f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    func_L01_004AAC98(4, 0, moby, 0x165C);
}
/* localdecomp:end func_L14_00354030 */
