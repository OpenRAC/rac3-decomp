#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    u32 color;
    u8 x8;
    u8 x9;
    u8 padA[2];
    f32 xC;
    u128_t pos;
    s32 count;
    f32 step;
} Fx_4450E0;

/* localdecomp:start func_L23_004450E0 */
extern Fx_4450E0 *func_L01_004618E0(s32);
extern u8 *D_L23_0021ED6C[];

/* Spawns a type 5 particle at `pos` with color (r, g, b) that lasts `count` steps; `total` is
   divided evenly over those steps and `size` is its starting scalar. Does nothing if `count` is
   0. */
void func_L23_004450E0(u128_t *pos, u8 r, u8 g, u8 b, s32 count, f32 total, f32 size) {
    Fx_4450E0 *particle;

    if (count == 0) {
        return;
    }
    particle = func_L01_004618E0(5);
    if (particle == 0) {
        return;
    }
    particle->pos = *pos;
    particle->color = 0x7F000000 | (b << 16) | (g << 8) | r;
    particle->x9 = 0xA4;
    particle->x3 = 0x48;
    particle->xC = size;
    particle->x1 = 0;
    particle->x8 = 0;
    particle->x2 = *D_L23_0021ED6C[0];
    particle->count = count;
    particle->step = total / (f32)count;
}
/* localdecomp:end func_L23_004450E0 */
