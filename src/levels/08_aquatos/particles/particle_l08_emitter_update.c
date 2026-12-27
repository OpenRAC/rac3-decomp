#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L08_0037CD98 */

extern void moby_set_state(void *, s32, s32);
extern void particle_emitter_emit(void *);
extern struct Hero hero;

/* Update of a particle emitter moby: on the first frame it copies the orientation of the hero's
   moby, then it emits every frame while the flag at pvars +0x24 is set. */
void particle_l08_emitter_update(struct Moby *moby) {
    struct ParticleEmitterVars *pvars = moby->pvar;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        moby->update_dist = 0xFF;
        moby->matrix[0] = hero.body_moby->matrix[0];
        moby->matrix[1] = hero.body_moby->matrix[1];
        moby->matrix[2] = hero.body_moby->matrix[2];
        break;
    case 1:
        if (pvars->unk_24 != 0) {
            particle_emitter_emit(moby);
        }
        break;
    }
}
/* localdecomp:end func_L08_0037CD98 */

/* localdecomp:start func_L08_0037CE30 */
#include "vu0.h"


extern u8 *aquatos_particle_texture_ids[];

extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int(s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern struct Particle *particle_spawn_drift(void *, void *, u32, s32, f32, s32, s32, s32, s32);

/* On one frame in N (N at pvars +0x20), spawns a drifting particle at a random point of a disc
   around the moby, moving along its axes. Speed, radius, size and lifetime are each drawn from a
   min/max pair in pvars. */
void particle_emitter_emit(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    vu0_v4 position;
    vu0_v4 velocity;
    struct ParticleEmitterEmitVars *pvars;
    struct Particle *particle;
    f32 angle;
    f32 radius;
    f32 size;
    s32 lifetime;
    s32 vis;

    pvars = moby->pvar;
    if (rand_below(pvars->unk_20) != 0) {
        return;
    }
    qzero(&velocity);
    velocity.z = rand_range(pvars->unk_00, pvars->unk_04) * 0.020000001f;
    vec_rotate_by_matrix(&velocity, &velocity, moby->matrix);
    angle = rand_angle();
    radius = rand_range(pvars->unk_18, pvars->unk_1C);
    position.x = fast_cos(angle) * radius;
    position.y = fast_sin(angle) * radius;
    position.z = 0.0f;
    vec_rotate_by_matrix(&position, &position, moby->matrix);
    vec_add_ba(&position, &position, &moby->position);
    lifetime = ((rand_int(pvars->unk_10, pvars->unk_14) * 5) + 2) / 6;
    size = rand_range(pvars->unk_08, pvars->unk_0C);
    particle = particle_spawn_drift(&position, &velocity, 0x4F808080, lifetime, size, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
    if (particle != 0) {
        particle->texture = *aquatos_particle_texture_ids[0];
        particle->draw_range = ((pvars->unk_28 >> 5) << 4) + 4;
    }
}
/* localdecomp:end func_L08_0037CE30 */
