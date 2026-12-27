#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"
#include "vu0.h"


/* localdecomp:start func_L23_00453470 */
extern struct ParticleSpawnDropletRecord2 *particle_alloc(s32);
extern float rand_range(float, float);
extern u8 *particle_texture_lists_holostar[];
/* Spawns a type 0x32 particle at `position` moving with `velocity`, with a random starting
   rotation and spin. `floor_z` is probably the height it stops at and `gravity` its gravity.
   Returns the particle or 0. */
struct ParticleSpawnDropletRecord2 *particle_spawn_droplet(void *position, void *velocity, s32 word, s32 color, float sprite_size, float floor_z, s32 texture_index, float gravity) {
    struct ParticleSpawnDropletRecord2 *particle = particle_alloc(0x32);
    struct ParticleSpawnDropletRecord3 *data;
    if (particle) {
        data = (u8 *)particle + 0x20;
        *(vu0_q *)&particle->unk_10 = *(vu0_q *)position;
        particle->unk_09 = 0x41;
        particle->unk_03 = 0x44;
        particle->unk_01 = 0;
        particle->unk_02 = particle_texture_lists_holostar[0][texture_index];
        particle->color = color;
        particle->unk_0C = sprite_size * 210000.0f;
        particle->unk_08 = (s32)rand_range(0.0f, 255.0f);
        particle->unk_0A = 12;
        *(vu0_q *)&data->unk_00 = *(vu0_q *)velocity;
        data->unk_1C = word;
        data->floor_z = floor_z;
        data->unk_14 = (s32)rand_range(-3.0f, 3.0f);
        data->gravity = gravity;
    }
    return particle;
}
/* localdecomp:end func_L23_00453470 */
