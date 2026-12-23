#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054CF30 */
extern u8 *func_003C24B0(s32, s32);
extern float func_L39_005B4410(float, float);
extern s32 func_L39_005FF538(u8 *, u8 *, float, float, float);
extern void func_003C7C38(u8 *);

/* Spawns a thrown bomb (class 0x108E) at position with velocity direction, random spin rates,
   the thrower's body moby and hero, and returns it. */
u8 *func_L39_0054CF30(s32 launcher, u8 *position, u8 *velocity, s32 shot_id, s32 thrower_moby, s32 hero) {
    u8 *bomb = func_003C24B0(0x108E, 0x80);
    u8 *pvars;
    float spin_x, spin_y;
    u8 stamp;
    if (bomb != 0) {
        pvars = *(u8 **)(bomb + 0x68);
        stamp = 0xFF;
        bomb[0x20] = 0;
        *(u16 *)(bomb + 0x32) = stamp;
        bomb[0x30] = stamp;
        *(u128_t *)(bomb + 0x10) = *(u128_t *)position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(float *)(bomb + 0x2C) = 0.01f;
        *(s32 *)(pvars + 0x50) = hero;
        spin_x = func_L39_005B4410(0.06283186f, 0.12566371f);
        *(float *)(pvars + 0x10) = spin_x;
        spin_y = func_L39_005B4410(0.06283186f, 0.12566371f);
        *(s32 *)(pvars + 0x4C) = thrower_moby;
        *(s32 *)(pvars + 0x48) = shot_id;
        *(s32 *)(pvars + 0x18) = 0;
        *(s32 *)(pvars + 0x40) = launcher;
        *(float *)(pvars + 0x14) = spin_y;
        *(s32 *)(pvars + 0x44) = func_L39_005FF538(bomb, 0, 1.0f, 1.0f, 1.0f);
        *(s32 *)(bomb + 0xB8) = launcher;
        func_003C7C38(bomb);
    }
    return bomb;
}
/* localdecomp:end func_L39_0054CF30 */
