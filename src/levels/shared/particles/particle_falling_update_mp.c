#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/particles/particle_falling_update_mp.h"
#include "structs/particle.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_005CAD78 */
#include "vu0.h"
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern u8 *particle_spawn_ripple_mp(void *, f32, s32, s32, f32);
extern u8 *particle_spawn_drifting_puff_mp(void *, s32, f32, f32);
extern f32 surface_height_at(void *, s32);
extern void particle_free(void *);
extern struct CollResult coll_result;
extern s32 D_L39_00243264;
extern s32 water_plane_height_ptr;

/* Updates a type 35 particle according to its state: it flies freely, or ends where a line test
   hits the world or where it drops below a height (probably water), spawning a splash-like
   particle there in some cases. Gravity pulls it down, and once its timer ends or it falls below
   a floor it fades out and is freed. */
void particle_falling_update_mp(Particle *particle) {
    FallingData *data = &particle->data.falling;
    s32 state = data->mode;
    vu0_v4 next_pos;
    f32 surface_z;

    if (state == 0) {
        vec_add_ab(&particle->position, &particle->position, &particle->data.falling.velocity);
    } else if (state == 1) {
        vec_add_ab(&next_pos, &particle->position, &particle->data.falling.velocity);
        if (coll_line(&particle->position, &next_pos, 2, 0, 0) != 0) {
            if (collision_hit_material() == 0) {
                particle_spawn_ripple_mp(&coll_result.pos, 0.2f, D_L39_00243264, -1, 5250.0f);
            }
            particle_free(particle);
            return;
        }
        particle->position = next_pos;
    } else if (state == 3) {
        vec_add_ab(&particle->position, &particle->position, &particle->data.falling.velocity);
        surface_z = surface_height_at(&particle->position, 0);
        if (particle->position.z < surface_z) {
            particle->position.z = surface_z;
            particle_spawn_ripple_mp(&particle->position, 0.2f, water_plane_height_ptr, -1, 5250.0f);
            particle_free(particle);
            return;
        }
    } else {
        vec_add_ab(&next_pos, &particle->position, &particle->data.falling.velocity);
        if (coll_line(&particle->position, &next_pos, 2, 0, 0) != 0) {
            if (collision_hit_material() != 0) {
                coll_result.pos.z += 0.05f;
                particle_spawn_drifting_puff_mp(&coll_result.pos, -1, 0.25f, 3150.0f);
            }
            particle_free(particle);
            return;
        }
        particle->position = next_pos;
    }
    data->velocity.z -= data->gravity;
    particle->spin += 2;
    if (--data->frames_left <= 0 || particle->position.z < data->floor_z) {
        particle->color += 0xF0000000;
        if (particle->color < 0) {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L39_005CAD78 */
