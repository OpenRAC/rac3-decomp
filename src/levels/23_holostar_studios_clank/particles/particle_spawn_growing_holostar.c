#include "common.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "vu0.h"
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u32 color;
    u8 unk_08;
    u8 unk_09;
    u8 padA[2];
    f32 size;
    vu0_q pos;
    s32 count;
    f32 step;
} GrowingParticle;

/* localdecomp:start func_L23_004450E0 */
extern GrowingParticle *particle_alloc(s32);
extern u8 *growing_particle_texture_holostar[];

/* Spawns a type 5 particle at `pos` with color (r, g, b) that lasts `count` steps; `total` is
   divided evenly over those steps and `size` is its starting scalar. Does nothing if `count` is
   0. */
void particle_spawn_growing_holostar(vu0_q *pos, u8 r, u8 g, u8 b, s32 count, f32 total, f32 size) {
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
    particle->unk_09 = 0xA4;
    particle->unk_03 = 0x48;
    particle->size = size;
    particle->unk_01 = 0;
    particle->unk_08 = 0;
    particle->unk_02 = *growing_particle_texture_holostar[0];
    particle->count = count;
    particle->step = total / (f32)count;
}
/* localdecomp:end func_L23_004450E0 */
