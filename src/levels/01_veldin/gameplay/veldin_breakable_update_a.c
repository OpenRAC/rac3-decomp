#include "common.h"

/* localdecomp:start func_L01_003B1DC0 */
typedef struct { u8 p0[0x34]; u16 h34; } S_1DC0_O;
extern u8 D_L01_001D66B0;
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
/* Breakable object: once it takes a hit it plays its sound, throws debris, drops bolts and
   removes itself. */
void func_L01_003B1DC0(S_1DC0_O *moby) {
    moby->h34 |= 0x800;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, &D_L01_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_003B1DC0 */

/* localdecomp:start func_L01_003B1E88 */
/* Breakable object: once it takes a hit it plays its sound, throws debris, drops bolts and
   removes itself. Identical to func_L01_003B1DC0. */
void func_L01_003B1E88(S_1DC0_O *moby) {
    moby->h34 |= 0x800;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, &D_L01_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_003B1E88 */
