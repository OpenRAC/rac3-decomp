#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* NTSC-U version of `particle_spawn_snowflake`: lifetime 0x37 frames for 60 Hz. */
/* localdecomp:start func_L13_0044A168 */
extern Particle *particle_alloc(s32);
extern f32 rand_range_us(f32, f32);
extern u8 *snowflake_texture_lists_holostar_us[];

/* Spawns one particle of system 0x49 at pos carrying the vector vec, in one of two kinds
   (opacity, size and texture differ) with a random spin. */
void particle_spawn_snowflake_us(vu0_v4 *pos, s32 kind, vu0_v4 vec, f32 scale)
{
    Particle *particle = particle_alloc(0x49);
    f32 f;
    s32 c;

    if (particle != 0) {
        f = 0.0f;
        c = 0;
        switch (kind) {
        case 0:
            f = 0.12f;
            /* BUG: the result is not used, and it could only be 0.25; the same goes for the call
               below. */
            rand_range_us(0.25f, 0.25f);
            c = 0x20;
            break;
        case 1:
            f = 0.5f;
            rand_range_us(1.0f, 1.0f);
            c = 0xD;
            break;
        }
        particle->timer = 0x37;
        particle->color = (c << 24) | 0xFFFFFF;
        particle->draw_range = 0x24;
        particle->blend = 0x48;
        particle->shape = 0;
        particle->texture = snowflake_texture_lists_holostar_us[1][kind];
        particle->size = f * 210000.0f;
        particle->spin = (s32)rand_range_us(0.0f, 360.0f);
        particle->position = *pos;
        particle->data.velocity_only.velocity = vec;
        particle->data.velocity_only.velocity.w = scale;
    }
}
/* localdecomp:end func_L13_0044A168 */
