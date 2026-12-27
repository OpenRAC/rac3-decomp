#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/particles/particle_spawn_on_joint_holostar.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_00448CD8 */
#include "vu0.h"
extern struct ParticleSpawnOnRecord *particle_alloc(int);
extern int random_next(void);
extern void moby_point_position(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern unsigned char *joint_particle_texture_holostar[];
extern vu0_v4 camera_position;

/* Spawns a type 0x1A particle tied to `moby`, at joint `joint` pulled 0.4 units toward the point
   at `camera_position` (probably the camera), or at the moby's position if `joint` is -1. Returns
   the particle or 0. */
struct ParticleSpawnOnRecord *particle_spawn_on_joint_holostar(struct Moby *moby, int color, int lifetime, int joint, float size)
{
    struct ParticleSpawnOnRecord *particle;
    struct ParticleSpawnOnRecord2 *data;
    vu0_v4 joint_pos;
    vu0_v4 offset;

    particle = particle_alloc(0x1A);
    if (particle != 0) {
        data = &particle->moby;
        particle->moby = moby;
        data->unk_0C = color >> 24;
        data->joint = joint;
        data->lifetime_8 = lifetime;
        data->lifetime_4 = lifetime;
        if ((s16)joint == -1) {
            particle->position = moby->position;
        } else {
            moby_point_position((s32)particle->moby, (s16)joint, &joint_pos);
            vec_sub_ba(&offset, &camera_position, &joint_pos);
            vec_set_length(&offset, &offset, 0.4f);
            vec_add_ab(&particle->position, &joint_pos, &offset);
        }
        particle->unk_08 = random_next();
        particle->color = color;
        particle->unk_09 = 0x74;
        particle->unk_03 = 0x48;
        particle->size = size;
        particle->unk_01 = 0;
        particle->unk_02 = **joint_particle_texture_holostar;
    }
    return particle;
}
/* localdecomp:end func_L23_00448CD8 */
