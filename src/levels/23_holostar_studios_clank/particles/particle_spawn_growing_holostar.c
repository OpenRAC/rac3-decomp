#include "common.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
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
} GrowingParticle;

/* localdecomp:start func_L23_004450E0 */
extern GrowingParticle *particle_alloc(s32);
extern u8 *growing_particle_texture_holostar[];

/* Spawns a type 5 particle at `pos` with color (r, g, b) that lasts `count` steps; `total` is
   divided evenly over those steps and `size` is its starting scalar. Does nothing if `count` is
   0. */
void particle_spawn_growing_holostar(u128_t *pos, u8 r, u8 g, u8 b, s32 count, f32 total, f32 size) {
    GrowingParticle *particle;

    if (count == 0) {
        return;
    }
    particle = particle_alloc(5);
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
    particle->x2 = *growing_particle_texture_holostar[0];
    particle->count = count;
    particle->step = total / (f32)count;
}
/* localdecomp:end func_L23_004450E0 */
