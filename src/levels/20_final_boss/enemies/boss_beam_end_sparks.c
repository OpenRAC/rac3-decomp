#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L20_003E5058 */
#include "vu0.h"
extern void func_L01_00443B88(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Throws two sparkles from the far end of a boss beam (its start at pvars +0x10 plus its
   direction at length +0x30), each with a small random velocity and size. */
void func_L20_003E5058(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    vu0_v4 velocity;
    vu0_v4 end_pos;
    f32 size;
    s32 i;

    for (i = 0; i < 2; i++) {
        func_L01_00443B88(&velocity, 0.120000005f, 0.20000002f);
        size = func_003824E0(1.0f, 2.0f);
        func_0038CF68(&end_pos, pvars, *(f32 *)(pvars + 0x30));
        vec_add_ba(&end_pos, pvars + 0x10, &end_pos);
        func_L01_0046B458(&end_pos, 8, size, size, 0x7F070760, 0, func_00382498(-3, 3), &velocity, 0.0f, 0);
    }
}
/* localdecomp:end func_L20_003E5058 */
