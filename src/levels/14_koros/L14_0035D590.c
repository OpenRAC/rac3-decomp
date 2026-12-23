#include "common.h"

/* localdecomp:start func_L14_0035D590 */
extern u8 D_L14_001D66B0;
extern s32 D_L14_001D67B8;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_L01_00459C50(s32);
extern void func_003C2880(void *);
/* Update of a breakable object: once hit it throws its debris, plays its class sound, counts
   towards skill point 0x11 (100 destroyed), drops bolts and removes itself. */
void func_L14_0035D590(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L01_00451FE0(moby, 0x7FFF, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003A52A0(0, 0, moby);
        D_L14_001D67B8 = D_L14_001D67B8 + 1;
        if (D_L14_001D67B8 >= 100) {
            func_L01_00459C50(0x11);
        }
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L14_0035D590 */
