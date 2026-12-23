#include "common.h"

/* declared by functions of L34_003515A0.c, which this file was cut from */
extern f32 func_0038DBA0(f32, f32);
extern s32 func_00382498(s32, s32);
typedef struct {
    u8 pad0[0x10];
    u8 *f10;
    u8 pad14[0x16C - 0x14];
    u8 *f16C;
} T_00352090;
extern T_00352090 D_L34_0021F218;
extern s32 func_00382468(s32);

/* localdecomp:start func_L34_00352430 */
#include "vu0.h"
extern void func_L34_00352090(u8 *, void *);
extern s32 func_L01_00446780(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern u8 *func_L01_00464EC8(void *, void *, s32, f32);
extern f32 D_L34_001DD788;
__asm__(".extern D_L34_001DD788, 4");
extern f32 D_L34_001DD750;
__asm__(".extern D_L34_001DD750, 4");
extern f32 D_L34_001DD754;
__asm__(".extern D_L34_001DD754, 4");

/* Runs the flame jet for a frame: with the moby drawn, damages along five points up or down from
   it; with a positive strength also emits its flame particles. */
void func_L34_00352430(u8 *moby, f32 strength, f32 reach) {
    u8 *pvars;
    u8 *particle;
    s32 i;
    f32 direction, big, spread;
    f32 nozzle_pos[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 axis_velocity[4] __attribute__((aligned(16)));

    pvars = *(u8 **)(moby + 0x68);
    direction = -1.0f;
    if (1.5707964f < func_0038DBA0(*(f32 *)(moby + 0xF4), 0.0f)) {
        direction = 1.0f;
    }
    if (moby[0x31] != 0) {
        for (i = 0; i < 5; i++) {
            *(vu0_q *)nozzle_pos = *(vu0_q *)(moby + 0x10);
            nozzle_pos[2] += (((f32)i * 1.5f) * reach + 0.7f) * direction;
            func_L01_00446780(moby, nozzle_pos, 0x30001, 0, 1, 0, (f32)i * 0.13f + 0.2f, 20.0f, 1.0f);
        }
    }
    if (!(0.0f < strength)) {
        return;
    }
    qzero(nozzle_pos);
    vec_add_ba(nozzle_pos, nozzle_pos, moby + 0x10);
    nozzle_pos[0] = nozzle_pos[0] - direction * 0.2f;
    func_L34_00352090(moby, nozzle_pos);
    *(f32 *)(pvars + 0x24) += D_L34_001DD788;
    while (1.0f <= *(f32 *)(pvars + 0x24)) {
        big = strength * 17.0f;
        spread = (((D_L34_001DD750 - D_L34_001DD754) * (big / 17.0f) + D_L34_001DD754) * 0.020000001f) * strength;
        *(f32 *)(pvars + 0x24) -= 1.0f;
        *(vu0_q *)axis_velocity = 0;
        axis_velocity[2] = big * 0.020000001f * direction;
        func_L01_00443B88(velocity, 0.0f, spread);
        vec_add_ab(velocity, velocity, axis_velocity);
        particle = func_L01_00464EC8(nozzle_pos, velocity, func_00382498(0, 1) & 0xFF, big);
        if (particle != 0) {
            if (func_00382468(3) == 0) {
                particle[2] = D_L34_0021F218.f16C[4];
                particle[3] = (func_00382468(2) != 0) ? 0x44 : 0x48;
            }
        }
    }
}
/* localdecomp:end func_L34_00352430 */
