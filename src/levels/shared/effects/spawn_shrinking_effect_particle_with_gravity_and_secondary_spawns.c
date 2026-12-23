#include "common.h"

/* localdecomp:start func_L39_005C7B40 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 b8;
    u8 b9;
    s16 hA;
    float fC;
    u128_t v10;
    u128_t v20;
    s32 w30;
    s32 w34;
    s16 h38;
    s16 h3A;
    float f3C;
} Eff005C7B40;

extern u8 *D_L39_00296854[];
extern void *func_003CD108(s32);
extern s32 func_0019D510(void);

/* from func_L39_005C9A00's shape */
/* Spawns a type 15 particle with a position, velocity, color, lifetime and size; a texture or
   blend of -1 takes the default. Returns the particle, or 0 if the lifetime is 0 or none is
   free. */
Eff005C7B40 *func_L39_005C7B40(u128_t *pos, u128_t *velocity, s32 color, s32 a3, s32 life, s32 a5, s32 texture, s32 blend, float size, s32 a9) {
    Eff005C7B40 *particle;
    u8 *data;
    if (life == 0) {
        return 0;
    }
    particle = func_003CD108(0xF);
    if (particle != 0) {
        particle->v10 = *pos;
        particle->w4 = color;
        *(float *)((u8 *)&particle->v10 + 12) = (float)a9;
        particle->b9 = 0xA4;
        if (blend != -1) {
            particle->b3 = blend;
        } else {
            particle->b3 = 0x48;
        }
        particle->b1 = 0;
        particle->fC = size;
        particle->b8 = func_0019D510();
        if (texture == -1) {
            particle->b2 = *D_L39_00296854[0];
        } else {
            particle->b2 = texture;
        }
        particle->hA = life;
        data = (u8 *)&particle->v20;
        *(s16 *)(data + 0x18) = life;
        *(float *)(data + 0x1C) = size;
        *(s32 *)(data + 0x10) = color;
        *(s32 *)(data + 0x14) = a3;
        *(s16 *)(data + 0x1A) = a5;
        particle->v20 = *velocity;
        *(float *)(data + 0xC) = 0.00584f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C7B40 */
