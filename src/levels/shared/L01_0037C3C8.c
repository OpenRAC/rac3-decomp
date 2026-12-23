#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037C3C8 */
extern u8 D_L01_00221098[];
extern vu0_v4 D_001A4EC0;
extern u8 *D_L01_0022116C __attribute__((section(".data")));
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern s32 func_0013D3E0(void);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L01_00465738(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);

/* Emits the Holo Shield's particles: embers every 0.1 units between its old and new positions
   and, in its first 50 frames, an occasional fire puff. */
void func_L01_0037C3C8(u8 *shield, vu0_v4 *new_position, vu0_v4 *old_position) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 drift;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 puff_velocity;
    u8 *pvars;
    f32 travelled;
    f32 drift_speed;
    s32 steps;
    s32 i;
    s32 spin;
    s32 life_roll;
    s32 alpha;
    s32 colour;
    u32 puff_colour;
    u8 *particle;
    vu0_q qa, qb;
    vu0_v4 *po;

    from = *new_position;
    pvars = *(u8 **)(shield + 0x68);
    to = *old_position;
    travelled = func_0038CEA8(pvars);
    steps = travelled / 0.1f;
    pos = to;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(from));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qa));
    func_0038CF68(&step, &step, travelled / (f32)steps);
    for (i = 0; i < steps; i++) {
        u8 *textures = D_L01_00221098;


        spin = func_L01_00443A18(1.0f, 3.0f);
        drift_speed = func_003824E0(0.1f, 0.2f);
        func_0038CE20(&drift, &D_001A4EC0, -(drift_speed * 0.020000001f));
        life_roll = func_00382498(3, 6);
        if (func_0013D3E0() & 2) {
            alpha = 0x40;
            colour = 0xFF7F40;
        } else {
            alpha = 0x60;
            colour = 0xFF4040;
        }
        particle = func_L01_0046A610(&pos, &drift, (life_roll * 5 + 2) / 6, alpha, colour, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        if (particle != 0) {
            particle[2] = **(u8 **)(textures + 0x5C);
            particle[3] = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(pvars + 0x14) >= 0x32) {
        return;
    }
    if (func_00382468(2) != 0) {
        func_0038CE20(&puff_velocity, pvars, -0.040000003f);
        func_003C4C18(&puff_velocity, 0.120000005f);
        puff_velocity.z += 0.060000002f;
        puff_colour = 0x7F80DFFF;
        if (func_00382468(2) != 0) {
            puff_colour = 0x7F407FFF;
        }
        particle = func_L01_00465738(shield + 0x10, &puff_velocity, puff_colour, 0xFF, func_00382498(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(f32 *)(particle + 0x2C) = 0.0024f;
            particle[2] = *D_L01_0022116C;
        }
    }
}
/* localdecomp:end func_L01_0037C3C8 */
