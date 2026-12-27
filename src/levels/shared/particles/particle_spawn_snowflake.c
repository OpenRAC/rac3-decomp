#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L13_0044DB78 */
extern Particle *particle_alloc(s32);
extern f32 rand_range(f32, f32);
extern u8 *snowflake_texture_lists_holostar[];

/* Spawns one particle of system 0x49 at pos carrying the vector vec, in one of two kinds
   (opacity, size and texture differ) with a random spin. */
void particle_spawn_snowflake(vu0_v4 *pos, s32 kind, vu0_v4 velocity, f32 scale)
{
    Particle *particle = particle_alloc(0x49);
    f32 size;
    s32 alpha;

    if (particle != 0) {
        size = 0.0f;
        alpha = 0;
        switch (kind) {
        case 0:
            size = 0.12f;
            /* BUG: the result is not used, and it could only be 0.25; the same goes for the call
               below. */
            rand_range(0.25f, 0.25f);
            alpha = 0x20;
            break;
        case 1:
            size = 0.5f;
            rand_range(1.0f, 1.0f);
            alpha = 0xD;
            break;
        }
        particle->timer = 0x2E;
        particle->color = (alpha << 24) | 0xFFFFFF;
        particle->draw_range = 0x24;
        particle->blend = 0x48;
        particle->shape = 0;
        particle->texture = snowflake_texture_lists_holostar[1][kind];
        particle->size = size * 210000.0f;
        particle->spin = (s32)rand_range(0.0f, 360.0f);
        particle->position = *pos;
        particle->data.velocity_only.velocity = velocity;
        particle->data.velocity_only.velocity.w = scale;
    }
}
/* localdecomp:end func_L13_0044DB78 */
