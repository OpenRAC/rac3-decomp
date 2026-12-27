#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/particles_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L14_0035D670 */
#include "vu0.h"
__asm__(".extern D_L14_001DD6E0, 4");
__asm__(".extern D_L14_001DD6E8, 4");
__asm__(".extern D_L14_001DD6EC, 4");
__asm__(".extern D_L14_001DD6F0, 4");
__asm__(".extern D_L14_001DD6F4, 4");
__asm__(".extern D_L14_001DD6F8, 4");
__asm__(".extern D_L14_001DD6FC, 4");
__asm__(".extern D_L14_001DD700, 4");
__asm__(".extern D_L14_001DD704, 4");
__asm__(".extern D_L14_001DD708, 4");
__asm__(".extern D_L14_001DD70C, 4");
__asm__(".extern D_L14_001DD710, 4");
__asm__(".extern D_L14_001DD714, 4");
__asm__(".extern D_L14_001DD718, 4");
extern s32 koros_vent_jet_sprite_count;
extern s32 koros_vent_jet_sprite_life_frames;
extern s32 koros_vent_jet_glare_life_frames;
extern s32 koros_vent_jet_color_rare;
extern s32 koros_vent_jet_end_color;
extern s32 koros_vent_jet_color_main;
extern f32 koros_vent_jet_start_size;
extern f32 koros_vent_jet_end_size;
extern f32 koros_vent_nozzle_height;
extern f32 koros_vent_nozzle_radius;
extern f32 koros_vent_reference_scale;
extern f32 koros_vent_jet_spread;
extern f32 koros_vent_jet_speed;
extern f32 koros_vent_jet_gravity;
extern KorosVentJetEmitKorosParticleTextureLists koros_particle_texture_lists;
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);
/* Emits one frame of the jet venting from one of the moby's four sides: spinning sprites that
   fade as the vent timer (pvar +0x44) runs out, with an occasional glare. */
void koros_vent_jet_emit(struct Moby *moby, s32 side) {
    vu0_v4 nozzle;
    vu0_v4 velocity;
    vu0_v4 offset0 = { koros_vent_nozzle_radius, 0.0f, koros_vent_nozzle_height };
    vu0_v4 offset1 = { 0.0f, koros_vent_nozzle_radius, koros_vent_nozzle_height };
    vu0_v4 offset2 = { -koros_vent_nozzle_radius, 0.0f, koros_vent_nozzle_height };
    vu0_v4 offset3 = { 0.0f, -koros_vent_nozzle_radius, koros_vent_nozzle_height };
    vu0_v4 rise_point;
    vu0_v4 d;
    vu0_q qp1, qp2, qv, qw;
    struct KorosVentVars *pvars = moby->pvar;
    struct Particle *particle;
    f32 scale;
    f32 x;
    s32 i;
    s32 spin;
    s32 frames_left;
    s32 alpha;
    s32 color;
    s32 life;
    switch (side) {
    case 0:
        nozzle = offset0;
        break;
    case 1:
        nozzle = offset1;
        break;
    case 2:
        nozzle = offset2;
        break;
    case 3:
        nozzle = offset3;
        break;
    }
    scale = moby->scale / koros_vent_reference_scale;
    vec_scale(&nozzle, &nozzle, scale);
    vec_rotate_by_matrix(&nozzle, &nozzle, moby->matrix);
    __asm__("lqc2 %0, %1" : "=j"(qp1) : "m"(moby->position));
    __asm__("lqc2 %0, %1" : "=j"(qp2) : "m"(moby->position));
    __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(nozzle));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp1));
    __asm__("sqc2 %1, %0" : "=m"(nozzle) : "j"(qv));
    *(vu0_q *)&d = 0;
    d.z = koros_vent_nozzle_height * scale;
    rise_point = d;
    __asm__("lqc2 %0, %1" : "=j"(qw) : "m"(rise_point));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qw) : "j"(qw), "j"(qp2));
    __asm__("sqc2 %1, %0" : "=m"(rise_point) : "j"(qw));
    frames_left = pvars->vent_frames;
    if (frames_left < 50) {
        alpha = (u8)(s32)((f32)frames_left * 127.0f / 50.0f);
    } else {
        alpha = 0x7F;
    }
    for (i = 0; i < koros_vent_jet_sprite_count; i++) {
        vec_sub_ba(&d, &nozzle, &rise_point);
        x = koros_vent_jet_spread * scale;
        rand_direction(&velocity, x * 0.5f, x);
        vec_add_ab(&velocity, &velocity, &d);
        vec_set_length(&velocity, &velocity, rand_range(koros_vent_jet_speed * 0.5f, koros_vent_jet_speed) * 0.020000001f);
        color = rand_below(4) ? koros_vent_jet_color_main : koros_vent_jet_color_rare;
        life = (koros_vent_jet_sprite_life_frames * 5 + 2) / 6;
        color |= alpha << 24;
        spin = rand_int(-2, 2);
        particle = particle_spawn_spinning_sprite(&nozzle, &velocity, life, spin, color, koros_vent_jet_end_color, 0, koros_vent_jet_start_size * 210000.0f, koros_vent_jet_end_size * 210000.0f,
                              rand_range(koros_vent_jet_gravity * 0.3f, koros_vent_jet_gravity));
        if (particle != 0) {
            particle->texture = koros_particle_texture_lists.unk_10[0];
            particle->blend = rand_below(2) ? 0x48 : 0x44;
        }
    }
    if (rand_below(6) == 0) {
        particle_spawn_glare(&nozzle, &velocity, (rand_int(koros_vent_jet_glare_life_frames - 5, koros_vent_jet_glare_life_frames) * 5 + 2) / 6, rand_range(40.0f, 80.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L14_0035D670 */
