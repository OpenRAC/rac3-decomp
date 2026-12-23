#include "common.h"

/* localdecomp:start func_L39_005D3B70 */
typedef int u128_005D3B70 __attribute__((mode(TI)));

typedef struct Q_005D3B70 {
    u128_005D3B70 v;
    s32 w10;
} Q_005D3B70;

typedef struct S_005D3B70 {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w4;
    u8 b8;
    u8 b9;
    s16 h0A;
    f32 f0C;
    u128_005D3B70 v10;
    Q_005D3B70 q;
} S_005D3B70;

extern u8 *D_L39_002969CC[];
extern void *func_003CD108(s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_L39_005B4410(f32, f32);

/* Spawns a type 109 particle (probably an orange ember) with random roll, lifetime, alpha and
   shade. `blend` is its blend mode. Returns the particle, or 0 if none is free. */
void *func_L39_005D3B70(void *position, void *velocity, s32 blend, f32 size) {
    S_005D3B70 *particle;
    Q_005D3B70 *data;

    particle = func_003CD108(0x6D);
    if (particle != 0) {
        u128_005D3B70 pos = *(u128_005D3B70 *)position;
        s32 value = 0x44;
        do {
            particle->b3 = blend;
            particle->v10 = pos;
            particle->b1 = 0;
            data = &particle->q;
            particle->b9 = value;
            particle->b8 = func_L39_005B4398(0xFF);
            particle->h0A = (func_L39_005B43C8(5, 0x32) * 5 + 2) / 6;
            data->v = *(u128_005D3B70 *)velocity;
            particle->f0C = size * 210000.0f * 2.5f;
            data->w10 = func_L39_005B43C8(0x40, 0x80);
            particle->b2 = *D_L39_002969CC[0];
            particle->w4 = func_0038DBD8(0x103080, 0, func_L39_005B4410(0.0f, 0.5f)) | (data->w10 << 24);
        } while (0);
    }
    return particle;
}
/* localdecomp:end func_L39_005D3B70 */
