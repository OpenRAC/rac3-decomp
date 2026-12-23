#include "common.h"

/* localdecomp:start func_L22_003EA600 */
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L20_004015B0(u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Breaks the moby (probably a breakable prop) once a hit of any kind is pending on it. */
void func_L22_003EA600(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0)) {
        func_L20_004015B0(moby, 0x1F, 0, 0x1EDB, 0xC050C020, 0.0f, -0.8f, 0.5f);
    }
}
/* localdecomp:end func_L22_003EA600 */
