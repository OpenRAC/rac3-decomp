#include "common.h"

/* localdecomp:start func_L39_00545498 */
#include "vu0.h"

extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0044EBA0(void *, void *, void *, f32, f32, f32);
extern void func_L18_004614F8(void *, void *, void *, f32, f32, f32);

/* Makes a vehicle hover: bobs it on a sine wave and adds a slight wobble to its angles. */
void func_L39_00545498(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 bob;

    *(f32 *)(pvars + 0x358) = func_0038DAB8(*(f32 *)(pvars + 0x358), 0.024434611f);
    bob = func_0038D0B0(*(f32 *)(pvars + 0x358)) * 0.02f;
    *(f32 *)(pvars + 0x35C) = bob;
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        vu0_v4 old;
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x368) + bob;
        old = *(vu0_v4 *)(moby + 0xF0);
        func_L01_0044EBA0(moby, pvars + 0x360, pvars + 0x364, 0.02617994f, 0.009773845f, 0.04468043f);
        if (*(s32 *)(*(u8 **)(pvars + 0x384) + 0x2D8) != 0) {
            *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), old.x);
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), old.y);
        }
    } else {
        vu0_v4 tmp;
        vu0_q qa, qb;
        func_0038CE20(&tmp, pvars + 0x3C0, bob);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(pvars + 0x420)));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(tmp));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(qa));
        func_L18_004614F8(moby, pvars + 0x360, pvars + 0x364, 0.02617994f, 0.009773845f, 0.04468043f);
    }
}
/* localdecomp:end func_L39_00545498 */

/* localdecomp:start func_L39_005455C8 */
#include "vu0.h"

extern f32 D_L39_0024AECC;
__asm__(".extern D_L39_0024AECC, 4");
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L39_00537998(void *, void *, void *, void *, s32, u32);
extern s32 func_L39_0066E010(void *, s32, void *, s32, void *);

/* Drops a bomb from a vehicle's gunner seat onto a target, alternating between points 13 and 14
   and choosing the horizontal speed so that it lands there under gravity. A local shot
   (shooter_id -1) also sends the network event and starts the cooldown. */
void func_L39_005455C8(u8 *moby, u8 *target, u32 shooter_id) {
    u8 *pvars;
    u8 *bomb;
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 f;
    f32 fall_time;
    f32 speed;
    f32 *dp;

    pvars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(*(u8 **)(pvars + 0x384) + 0x2DC) != 0) {
        func_003C2F58(moby, pvars[0x381] + 0xD, muzzle);
        f = muzzle[2] - ((f32 *)target)[2];
        vec_sub_ba(velocity, target, muzzle);
        velocity[2] = 0.0f;
        fall_time = sqrt_asm((f + f) / D_L39_0024AECC);
        f = func_0038CEA8(velocity);
        speed = f / fall_time;
        if (0.0f < f) {
            speed = speed / f;
            func_0038CE20(velocity, velocity, speed);
        } else {
            qzero(velocity);
        }
        bomb = func_L39_00537998(moby, *(u8 **)(*(u8 **)(pvars + 0x384) + 0x2DC), muzzle, velocity, 1, shooter_id);
        if (bomb != 0) {
            if (shooter_id == 0xFFFFFFFF) {
                if (*(s32 *)(*(u8 **)(pvars + 0x384) + 0x2DC) != 0) {
                    *(s32 *)(*(u8 **)(bomb + 0x68) + 0x74) = func_L39_0066E010(*(u8 **)(*(u8 **)(pvars + 0x384) + 0x2DC), 9, bomb, 0, target);
                }
                *(s32 *)(pvars + 0x3B8) = 0x25;
            }
            pvars[0x381] ^= 1;
        }
    }
}
/* localdecomp:end func_L39_005455C8 */
