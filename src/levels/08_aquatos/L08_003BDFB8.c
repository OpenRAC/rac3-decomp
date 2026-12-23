#include "common.h"

/* declared by functions of L08_003BD8A0.c, which this file was cut from */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L01_00452460(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(u8 *);
extern s32 D_L08_001D66B0;

/* localdecomp:start func_L08_003BDFB8 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L01_00452460(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(u8 *);
extern void func_L08_003BDE60(void *, f32, f32);
extern s32 D_L08_001D66B0;

/* Once the moby is hit, breaks it into debris and particles, plays its sound, spawns a class
   0x1E90 moby in its place and removes it. */
void func_L08_003BDFB8(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L01_00451FE0(moby, 1, &D_L08_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L08_003BDE60(moby, 0.7f, -2.3f);
        func_003A52A0(0, 0, moby);
        func_L01_00452460(moby, 0x1E90, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L08_003BDFB8 */
