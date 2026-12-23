#include "common.h"

/* localdecomp:start func_L39_00554A70 */
#include "vu0.h"
extern u8 D_L39_00296818[];
extern u8 *D_L39_002968EC __attribute__((section(".data")));
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern s32 func_0019D510(void);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern s32 func_L39_005B4398(s32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L39_005C7B40(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);

/* Spawns the deployable's exhaust: a line of ember particles from the previous position to the
   current one, thrown along the hero's vector at +0x250, and early in its life sometimes one
   extra falling particle. */
void func_L39_00554A70(u8 *moby, vu0_v4 *current_pos, vu0_v4 *previous_pos) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 spacing;
    vu0_v4 p;
    u8 *pvars;
    u8 *hero;
    f32 speed;
    f32 drift;
    s32 count;
    s32 i;
    s32 life;
    s32 r;
    s32 size;
    s32 color;
    u32 c;
    u8 *particle;
    vu0_q qa, qb;

    from = *current_pos;
    pvars = *(u8 **)(moby + 0x68);
    to = *previous_pos;
    hero = *(u8 **)(pvars + 0x2C);
    speed = func_0038CEA8(pvars);
    count = speed / 0.1f;
    pos = to;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(from));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(spacing) : "j"(qa));
    func_0038CF68(&spacing, &spacing, speed / (f32)count);
    for (i = 0; i < count; i++) {
        u8 *g = D_L39_00296818;

        life = func_L39_005B4468(1.0f, 3.0f);
        drift = func_L39_005B4410(0.1f, 0.2f) * 0.020000001f;
        func_0038CE20(&velocity, hero + 0x250, -drift);
        r = func_L39_005B43C8(3, 6);
        if (func_0019D510() & 2) {
            size = 0x40;
            color = 0xFF7F40;
        } else {
            size = 0x60;
            color = 0xFF4040;
        }
        particle = func_L01_0046A610(&pos, &velocity, (r * 5 + 2) / 6, size, color, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(spacing));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        if (particle != 0) {
            particle[2] = **(u8 **)(g + 0x5C);
            particle[3] = size == 0x40 ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(pvars + 0x14) >= 0x32) {
        return;
    }
    if (func_L39_005B4398(2) != 0) {
        func_0038CE20(&p, pvars, -0.040000003f);
        func_003C4C18(&p, 0.120000005f);
        p.z += 0.060000002f;
        c = 0x7F80DFFF;
        if (func_L39_005B4398(2) != 0) {
            c = 0x7F407FFF;
        }
        particle = func_L39_005C7B40(moby + 0x10, &p, c, 0xFF, func_L39_005B43C8(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(f32 *)(particle + 0x2C) = 0.0024f;
            particle[2] = *D_L39_002968EC;
        }
    }
}
/* localdecomp:end func_L39_00554A70 */
