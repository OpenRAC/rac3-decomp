#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"

/* declared by functions of L34_003515A0.c, which this file was cut from */
extern f32 angle_between(f32, f32);
extern s32 rand_int(s32, s32);
typedef struct {
    u8 pad0[0x10];
    u8 *f10;
    u8 pad14[0x16C - 0x14];
    u8 *f16C;
} VidcomicParticleTextureTable;
extern VidcomicParticleTextureTable vidcomic_particle_type_textures_l34;
extern s32 rand_below(s32);

/* localdecomp:start func_L34_00352430 */
#include "vu0.h"
extern void vidcomic_flame_jet_spawn_particles(u8 *, void *);
extern s32 ball_damage_pushed(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_tuned_puff(void *, void *, s32, f32);
extern f32 vidcomic_flame_jet_stream_puffs_per_frame;
__asm__(".extern D_L34_001DD788, 4");
extern f32 vidcomic_flame_jet_stream_spread_full;
__asm__(".extern D_L34_001DD750, 4");
extern f32 vidcomic_flame_jet_stream_spread_base;
__asm__(".extern D_L34_001DD754, 4");

/* Runs the flame jet for a frame: with the moby drawn, damages along five points up or down from
   it; with a positive strength also emits its flame particles. */
void vidcomic_flame_jet_emit(u8 *moby, f32 strength, f32 reach) {
    u8 *pvars;
    u8 *particle;
    s32 i;
    f32 direction, big, spread;
    f32 nozzle_pos[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 axis_velocity[4] __attribute__((aligned(16)));

    pvars = *(u8 **)(moby + 0x68);
    direction = -1.0f;
    if (1.5707964f < angle_between(*(f32 *)(moby + 0xF4), 0.0f)) {
        direction = 1.0f;
    }
    if (moby[0x31] != 0) {
        for (i = 0; i < 5; i++) {
            *(vu0_q *)nozzle_pos = *(vu0_q *)(moby + 0x10);
            nozzle_pos[2] += (((f32)i * 1.5f) * reach + 0.7f) * direction;
            ball_damage_pushed(moby, nozzle_pos, 0x30001, 0, 1, 0, (f32)i * 0.13f + 0.2f, 20.0f, 1.0f);
        }
    }
    if (!(0.0f < strength)) {
        return;
    }
    qzero(nozzle_pos);
    vec_add_ba(nozzle_pos, nozzle_pos, moby + 0x10);
    nozzle_pos[0] = nozzle_pos[0] - direction * 0.2f;
    vidcomic_flame_jet_spawn_particles(moby, nozzle_pos);
    *(f32 *)(pvars + 0x24) += vidcomic_flame_jet_stream_puffs_per_frame;
    while (1.0f <= *(f32 *)(pvars + 0x24)) {
        big = strength * 17.0f;
        spread = (((vidcomic_flame_jet_stream_spread_full - vidcomic_flame_jet_stream_spread_base) * (big / 17.0f) + vidcomic_flame_jet_stream_spread_base) * 0.020000001f) * strength;
        *(f32 *)(pvars + 0x24) -= 1.0f;
        *(vu0_q *)axis_velocity = 0;
        axis_velocity[2] = big * 0.020000001f * direction;
        vec_random_direction_length(velocity, 0.0f, spread);
        vec_add_ab(velocity, velocity, axis_velocity);
        particle = particle_spawn_tuned_puff(nozzle_pos, velocity, rand_int(0, 1) & 0xFF, big);
        if (particle != 0) {
            if (rand_below(3) == 0) {
                particle[2] = vidcomic_particle_type_textures_l34.f16C[4];
                particle[3] = (rand_below(2) != 0) ? 0x44 : 0x48;
            }
        }
    }
}
/* localdecomp:end func_L34_00352430 */
