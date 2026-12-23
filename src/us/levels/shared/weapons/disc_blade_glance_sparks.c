/* NTSC-U counterpart of func_L01_00371CA8 (src/levels/shared/L01_0036B670.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_00370CD8 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00370CD8;
extern u8 D_L01_001D66B0[8];
void func_L01_00370CD8(u8 *self, vu0_v4 *source)
{
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0037E208(s32, s32);
    extern void func_L01_0046CF70(void *, void *, s32, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_L01_004708F8(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
    extern u8 *func_L01_00467DA8(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern void func_L01_0046D570(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    vu0_v4 velocity, toward;
    s32 i, j;

    if (*(s32 *)(*(u8 **)(self + 0x68) + 0x2D4) < 2) {
        vec_sub_ba(&velocity, &D_L01_001E2A40_00370CD8, source);
        func_00388830(&velocity, &velocity, func_0037E250(0.1f, 0.2f));
        for (i = 0; i < 15; i++) {
            velocity.x += func_0037E250(-0.05f, 0.05f);
            velocity.y += func_0037E250(-0.05f, 0.05f);
            velocity.z += func_0037E250(-0.05f, 0.05f);
            func_L01_0046CF70(self + 0x10, &velocity, (func_0037E208(25, 40)), 0.00405555591f);
        }
    } else {
        u32 color0, color1, color2, tint;
        f32 f, zero, g;
        color0 = 0x80804020;
        tint = 0xFF0000;
        color1 = 0xBF804020;
        color2 = 0xBF604020;
        if (*(s32 *)(*(u8 **)(self + 0x68) + 0x2D4) >= 4) {
            color0 = 0x80204080;
            tint = 0xFF;
            color1 = 0xBF2040FF;
            color2 = 0xBF2040FF;
        }
        for (j = 0; j < 10; j++) {
            func_0037E2F0(&velocity, 0.0833333358f, 0.166666672f);
            func_L01_004708F8(self + 0x10, &velocity, (func_0037E208(15, 25)), color0, tint, 0, 0, 0.1f, 0.25f, 0.9f, 0.5f);
        }
        vec_sub_ba(&toward, &D_L01_001E2A40_00370CD8, self + 0x10);
        func_00388830(&toward, &toward, 0.4f);
        f = 0.1f;
        zero = 0.0f;
        vec_add_ba(&velocity, self + 0x10, &toward);
        g = 0.7f;
        func_L01_00467DA8(&velocity, 14, 3.5f, f, color1, 2, 1, D_L01_001D66B0, zero, 1);
        func_L01_00467DA8(&velocity, 14, 2.5f, f, color2, 2, -1, D_L01_001D66B0, zero, 1);
        func_L01_00467DA8(&velocity, 14, 1.75f, f, 0xC0FFFFFF, 2, 1, D_L01_001D66B0, zero, 1);
        func_L01_00467DA8(&velocity, 14, 1.25f, f, 0xB0FFFFFF, 2, -1, D_L01_001D66B0, zero, 1);
        func_L01_0046D570(&velocity, 20, 0.9f, g, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
        func_L01_0046D570(&velocity, 20, 1.7f, g, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
        func_L01_0046D570(&velocity, 20, 2.0f, 1.5f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L01_00370CD8 */
