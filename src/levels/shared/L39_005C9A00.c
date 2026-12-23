#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 b8;
    u8 b9;
    u8 padA[2];
    float fC;
    u128_t v10;
    u128_t v20;
    s32 w30;
    s32 w34;
    s32 w38;
} Eff005C9A00;

/* localdecomp:start func_L39_005C9A00 */
extern u8 *D_L39_00296884[];
extern void *func_003CD108(s32);
extern s32 func_0019D510(void);
/* Spawns a type 27 particle with a position, velocity, color and size; `val` is stored twice in
   its data. Returns the particle, or 0 if none is free. */
Eff005C9A00 *func_L39_005C9A00(u128_t *position, u128_t *velocity, s32 color, s32 val, float size) {
    Eff005C9A00 *particle = func_003CD108(0x1B);
    s32 *data;
    if (particle != 0) {
        particle->v10 = *position;
        data = (s32 *)&particle->v20;
        particle->b8 = func_0019D510();
        particle->b9 = 0x74;
        particle->b3 = 0x48;
        particle->fC = size;
        particle->w4 = color;
        particle->b1 = 0;
        particle->b2 = *D_L39_00296884[0];
        data[6] = color >> 24;
        particle->v20 = *velocity;
        data[4] = val;
        data[5] = val;
    }
    return particle;
}
/* localdecomp:end func_L39_005C9A00 */
