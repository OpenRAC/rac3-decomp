#include "common.h"

/* localdecomp:start func_L30_004437E8 */
typedef int u128_004437E8 __attribute__((mode(TI)));

extern u8 *D_L30_0021F28C[];
extern u8 *func_L01_004618E0(s32);
extern s32 func_00382468(s32);

/* Spawns a type 0x7D sprite particle whose size goes from size to end over its life, with a
   start and an end color and a random spin. Returns it, or 0. */
u8 *func_L30_004437E8(void *position, s32 color, s32 end_color, s32 life, f32 size, f32 end_size) {
    u8 *particle = func_L01_004618E0(0x7D);
    u8 *data;

    if (particle != 0) {
        *(u128_004437E8 *)(particle + 0x10) = *(u128_004437E8 *)position;
        *(s32 *)(particle + 4) = color;
        data = particle + 0x20;
        particle[9] = 0x44;
        particle[1] = 0;
        particle[3] = 0x44;
        particle[2] = *D_L30_0021F28C[0];
        *(s16 *)(particle + 0xA) = life;
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        particle[8] = func_00382468(0xFF);
        *(s32 *)(data + 4) = color;
        *(s32 *)(data + 8) = end_color;
        *(f32 *)(data + 0) = (end_size - size) / (f32)life * 210000.0f;
        *(f32 *)(data + 0xC) = 1.0f / (f32)life;
    }
    return particle;
}
/* localdecomp:end func_L30_004437E8 */
