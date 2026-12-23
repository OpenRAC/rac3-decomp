#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/particles/particle_falling_update_mp.h"

/* localdecomp:start func_L39_005CAD78 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    vu0_v4 vel;
    s32 state;
    s32 timer;
    f32 min_z;
    f32 gravity;
} FallingParticleDataMp;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9[7];
    vu0_v4 pos;
    FallingParticleDataMp v;
} FallingParticleMp;
typedef struct { u8 pad[0x20]; vu0_v4 v; } CollResultPointView;
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern u8 *func_L39_005CCB70(void *, f32, s32, s32, f32);
extern u8 *particle_spawn_drifting_puff_mp(void *, s32, f32, f32);
extern f32 surface_height_at(void *, s32);
extern void particle_free(void *);
extern u8 coll_hit_point_mp[];
extern CollResultPointView coll_result;
extern s32 D_L39_00243264;
extern s32 water_plane_height_ptr;

/* Updates a type 35 particle according to its state: it flies freely, or ends where a line test
   hits the world or where it drops below a height (probably water), spawning a splash-like
   particle there in some cases. Gravity pulls it down, and once its timer ends or it falls below
   a floor it fades out and is freed. */
void particle_falling_update_mp(FallingParticleMp *particle) {
    FallingParticleDataMp *data = &particle->v;
    s32 state = data->state;
    vu0_v4 next_pos;
    f32 surface_z;

    if (state == 0) {
        vec_add_ab(&particle->pos, &particle->pos, &particle->v.vel);
    } else if (state == 1) {
        vec_add_ab(&next_pos, &particle->pos, &particle->v.vel);
        if (coll_line(&particle->pos, &next_pos, 2, 0, 0) != 0) {
            if (collision_hit_material() == 0) {
                func_L39_005CCB70(&coll_result.v, 0.2f, D_L39_00243264, -1, 5250.0f);
            }
            particle_free(particle);
            return;
        }
        *(u128_t *)&particle->pos = *(u128_t *)&next_pos;
    } else if (state == 3) {
        vec_add_ab(&particle->pos, &particle->pos, &particle->v.vel);
        surface_z = surface_height_at(&particle->pos, 0);
        if (particle->pos.z < surface_z) {
            particle->pos.z = surface_z;
            func_L39_005CCB70(&particle->pos, 0.2f, water_plane_height_ptr, -1, 5250.0f);
            particle_free(particle);
            return;
        }
    } else {
        vec_add_ab(&next_pos, &particle->pos, &particle->v.vel);
        if (coll_line(&particle->pos, &next_pos, 2, 0, 0) != 0) {
            if (collision_hit_material() != 0) {
                coll_result.v.z += 0.05f;
                particle_spawn_drifting_puff_mp(&coll_result.v, -1, 0.25f, 3150.0f);
            }
            particle_free(particle);
            return;
        }
        *(u128_t *)&particle->pos = *(u128_t *)&next_pos;
    }
    data->vel.z -= data->gravity;
    particle->roll += 2;
    if (--data->timer <= 0 || particle->pos.z < data->min_z) {
        particle->color += 0xF0000000;
        if (particle->color < 0) {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L39_005CAD78 */
