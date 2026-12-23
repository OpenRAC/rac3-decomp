#include "common.h"

/* localdecomp:start func_L20_004022A0 */
extern s32 func_L01_00447490(s32, s32, s32);
extern void func_L20_004015B0(f32, f32, f32, s32, s32, s32, s32, u32);

/* If the moby has been hit, breaks it with func_L20_004015B0 using a second set of piece mask,
   offsets and color. */
void func_L20_004022A0(s32 moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L20_004015B0(2.5f, -5.6f, 1.0f, moby, 31, 0, 7903, 0xC0508080);
    }
}
/* localdecomp:end func_L20_004022A0 */
