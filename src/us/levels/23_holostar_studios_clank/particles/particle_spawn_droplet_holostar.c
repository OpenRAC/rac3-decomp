#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"
#include "vu0.h"

/* localdecomp:start func_L23_0044FD88 */
extern struct ParticleSpawnDropletRecord *particle_alloc(s32 size);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_texture_lists_holostar_us[];

/* Allocates a particle (type 0x32) with particle_alloc and fills in its position, direction,
 * colour, size, random phase and extra parameters; returns it or null. */
struct ParticleSpawnDropletRecord *particle_spawn_droplet_holostar_us(vu0_q *pos, vu0_q *dir, s32 a2, u32 rgba, s32 index, f32 scale, f32 f13, f32 f14) {
    struct ParticleSpawnDropletRecord *m = particle_alloc(0x32);
    struct ParticleSpawnDropletRecord3 *p;
    if (m != 0) {
        *(vu0_q *)&m->unk_10 = *pos;
        p = &m->unk_20;
        m->unk_09 = 0x41;
        m->unk_03 = 0x44;
        m->unk_01 = 0;
        m->unk_02 = particle_texture_lists_holostar_us[0][index];
        m->rgba = rgba;
        m->unk_0C = scale * 210000.0f;
        m->unk_08 = (int)rand_range_us(0.0f, 255.0f);
        m->unk_0A = 0xF;
        *(vu0_q *)&m->unk_20 = *dir;
        p->unk_1C = a2;
        p->floor_z = f13;
        p->unk_14 = (int)rand_range_us(-3.0f, 3.0f);
        p->gravity = f14;
    }
    return m;
}
/* localdecomp:end func_L23_0044FD88 */
