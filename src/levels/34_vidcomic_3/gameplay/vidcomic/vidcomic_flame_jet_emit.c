#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* declared by functions of L34_003515A0.c, which this file was cut from */
extern f32 angle_between(f32, f32);
extern s32 rand_int(s32, s32);
extern struct VidcomicParticleTypeTextures vidcomic_particle_type_textures_l34;
extern s32 rand_below(s32);

/* localdecomp:start func_L34_00352430 */
#include "vu0.h"
extern void vidcomic_flame_jet_spawn_particles(struct Moby *, void *);
extern s32 ball_damage_pushed(struct Moby *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern struct Particle *particle_spawn_tuned_puff(void *, void *, s32, f32);
extern f32 vidcomic_flame_jet_stream_puffs_per_frame;
__asm__(".extern D_L34_001DD788, 4");
extern f32 vidcomic_flame_jet_stream_spread_full;
__asm__(".extern D_L34_001DD750, 4");
extern f32 vidcomic_flame_jet_stream_spread_base;
__asm__(".extern D_L34_001DD754, 4");

/* Runs the flame jet for a frame: with the moby drawn, damages along five points up or down from
   it; with a positive strength also emits its flame particles. */
void vidcomic_flame_jet_emit(struct Moby *moby, f32 strength, f32 reach) {
    struct VidcomicFlameJetSpawnParticlesVars *pvars;
    struct Particle *particle;
    s32 i;
    f32 direction, big, spread;
    f32 nozzle_pos[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 axis_velocity[4] __attribute__((aligned(16)));

    pvars = moby->pvar;
    direction = -1.0f;
    if (1.5707964f < angle_between(moby->rotation.y, 0.0f)) {
        direction = 1.0f;
    }
    if (moby->in_view != 0) {
        for (i = 0; i < 5; i++) {
            *(vu0_q *)nozzle_pos = *(vu0_q *)&moby->position;
            nozzle_pos[2] += (((f32)i * 1.5f) * reach + 0.7f) * direction;
            ball_damage_pushed(moby, nozzle_pos, 0x30001, 0, 1, 0, (f32)i * 0.13f + 0.2f, 20.0f, 1.0f);
        }
    }
    if (!(0.0f < strength)) {
        return;
    }
    qzero(nozzle_pos);
    vec_add_ba(nozzle_pos, nozzle_pos, &moby->position);
    nozzle_pos[0] = nozzle_pos[0] - direction * 0.2f;
    vidcomic_flame_jet_spawn_particles(moby, nozzle_pos);
    pvars->unk_24 += vidcomic_flame_jet_stream_puffs_per_frame;
    while (1.0f <= pvars->unk_24) {
        big = strength * 17.0f;
        spread = (((vidcomic_flame_jet_stream_spread_full - vidcomic_flame_jet_stream_spread_base) * (big / 17.0f) + vidcomic_flame_jet_stream_spread_base) * 0.020000001f) * strength;
        pvars->unk_24 -= 1.0f;
        *(vu0_q *)axis_velocity = 0;
        axis_velocity[2] = big * 0.020000001f * direction;
        vec_random_direction_length(velocity, 0.0f, spread);
        vec_add_ab(velocity, velocity, axis_velocity);
        particle = particle_spawn_tuned_puff(nozzle_pos, velocity, rand_int(0, 1) & 0xFF, big);
        if (particle != 0) {
            if (rand_below(3) == 0) {
                particle->texture = vidcomic_particle_type_textures_l34.unk_16C[4];
                particle->blend = (rand_below(2) != 0) ? 0x44 : 0x48;
            }
        }
    }
}
/* localdecomp:end func_L34_00352430 */
