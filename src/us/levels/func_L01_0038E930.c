/* NTSC-U counterpart of func_L01_0038FCB8 (src/levels/shared/L01_0038EB80.c). */
#include "common.h"
#include "vu0.h"


/* localdecomp:start func_L01_0038E930 */
extern u8 *D_L01_00221118[];
void func_L01_0038E930(u8 *obj) {
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void func_L01_004C41E8(void *, void *);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_00463938(void *, void *, u32, f32, f32);
    vu0_v4 position, velocity, offset, normal;
    s32 i, j, k;
    u8 *particle;
    for (i = 0; i < 1; i++) {
        func_0037E2F0(&velocity, 0.035f, 0.05f);
        func_003886E8(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        particle = func_L01_0046DCB8(&position, &velocity, (func_0037E208(10, 30)), 0x5A182,
                     func_0037E208(-1, -3), 0x20, 0, 0, 94500.0f, 199500.0f, 0.00666666683f);
        if (particle) {
            particle[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00221118[0x5C / 4];
        }
    }
    for (j = 0; j < 1; j++) {
        func_0037E2F0(&velocity, 0.01f, 0.04f);
        func_003886E8(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        particle = func_L01_0046DCB8(&position, &velocity, (func_0037E208(10, 30)), 0x5A182,
                     func_0037E208(-1, -3), 0x20, 0, 0, 73500.0f, 52500.0f, 0.00666666683f);
        if (particle) {
            particle[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00221118[0x1A4 / 4];
        }
    }
    for (k = 0; k < 1; k++) {
        func_0037E2F0(&velocity, 0.01f, 0.03f);
        func_003886E8(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        particle = func_L01_0046DCB8(&position, &velocity, (func_0037E208(10, 30)), 0x5A182,
                     func_0037E208(-1, -3), 0x20, 0, 0, 73500.0f, 31500.001953125f, 0.00666666683f);
        if (particle) {
            particle[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00221118[0x88 / 4];
        }
    }
    if (func_0037E1D8(3) == 0) {
        func_0037E2F0(&velocity, 0.01f, 0.03f);
        func_003886E8(&offset.x, &velocity.x, 20.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        func_L01_004C41E8(obj + 0x10, &normal);
        func_00388830(&normal, &normal, -func_0037E250(0.01f, 0.05f));
        func_L01_00463938(&position, &normal, 0x4005A182, -1.0f, -0.00277777785f);
    }
}
/* localdecomp:end func_L01_0038E930 */
