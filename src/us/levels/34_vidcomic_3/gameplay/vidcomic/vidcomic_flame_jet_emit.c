#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* declared by functions of L34_003515A0.c, which this file was cut from */
extern f32 angle_between_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct VidcomicParticleTypeTextures vidcomic_particle_type_textures_l34_us;
extern s32 rand_below_us(s32);


/* localdecomp:start func_L34_00351710 */
#include "vu0.h"
extern void vidcomic_flame_jet_spawn_particles_us(struct Moby *, void *);
extern s32 ball_damage_pushed(struct Moby *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern struct Particle *particle_spawn_tuned_puff_us(void *, void *, s32, f32);
extern f32 vidcomic_flame_jet_stream_puffs_per_frame_us;
__asm__(".extern D_L34_001DD7C8, 4");
extern f32 vidcomic_flame_jet_stream_spread_full_us;
__asm__(".extern D_L34_001DD790, 4");
extern f32 vidcomic_flame_jet_stream_spread_base_us;
__asm__(".extern D_L34_001DD794, 4");

/* Runs the flame jet for a frame: with the moby drawn, damages along five points up or down from
   it; with a positive strength also emits its flame particles. */
void vidcomic_flame_jet_emit_us(struct Moby *obj, f32 p1, f32 p2) {
    struct VidcomicFlameJetSpawnParticlesVars *st;
    struct Particle *fx;
    s32 i;
    f32 sign, big, mag;
    f32 pos[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 jit[4] __attribute__((aligned(16)));

    st = obj->pvar;
    sign = -1.0f;
    if (DEG_TO_RAD(90.0f) < angle_between_us(obj->rotation.y, 0.0f)) {
        sign = 1.0f;
    }
    if (obj->in_view != 0) {
        for (i = 0; i < 5; i++) {
            *(vu0_q *)pos = *(vu0_q *)&obj->position;
            pos[2] += (((f32)i * 1.5f) * p2 + 0.7f) * sign;
            ball_damage_pushed(obj, pos, 0x30001, 0, 1, 0, (f32)i * 0.13f + 0.2f, 20.0f, 1.0f);
        }
    }
    if (0.0f < p1) {
        qzero(pos);
        vec_add_ba(pos, pos, &obj->position);
        pos[0] = pos[0] - sign * 0.2f;
        vidcomic_flame_jet_spawn_particles_us(obj, pos);
        st->unk_24 += vidcomic_flame_jet_stream_puffs_per_frame_us;
        while (1.0f <= st->unk_24) {
            big = p1 * 17.0f;
            mag = (((vidcomic_flame_jet_stream_spread_full_us - vidcomic_flame_jet_stream_spread_base_us) * (big / 17.0f) + vidcomic_flame_jet_stream_spread_base_us) * NTSC_FRAME_TIME) * p1;
            st->unk_24 -= 1.0f;
            *(vu0_q *)jit = 0;
            jit[2] = big * NTSC_FRAME_TIME * sign;
            vec_random_direction_length(vel, 0.0f, mag);
            vec_add_ab(vel, vel, jit);
            fx = particle_spawn_tuned_puff_us(pos, vel, rand_int_us(0, 1) & 0xFF, big);
            if (fx != 0) {
                if (rand_below_us(3) == 0) {
                    fx->texture = vidcomic_particle_type_textures_l34_us.unk_16C[4];
                    fx->blend = (rand_below_us(2) != 0) ? 0x44 : 0x48;
                }
            }
        }
    }
}
/* localdecomp:end func_L34_00351710 */
