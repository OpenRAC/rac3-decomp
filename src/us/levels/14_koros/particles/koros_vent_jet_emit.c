#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/particles_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L14_0035C620 */
#include "vu0.h"
__asm__(".extern D_L14_001DD720, 4");
__asm__(".extern D_L14_001DD728, 4");
__asm__(".extern D_L14_001DD72C, 4");
__asm__(".extern D_L14_001DD730, 4");
__asm__(".extern D_L14_001DD734, 4");
__asm__(".extern D_L14_001DD738, 4");
__asm__(".extern D_L14_001DD73C, 4");
__asm__(".extern D_L14_001DD740, 4");
__asm__(".extern D_L14_001DD744, 4");
__asm__(".extern D_L14_001DD748, 4");
__asm__(".extern D_L14_001DD74C, 4");
__asm__(".extern D_L14_001DD750, 4");
__asm__(".extern D_L14_001DD754, 4");
__asm__(".extern D_L14_001DD758, 4");
extern s32 koros_vent_jet_sprite_count_us;
extern s32 koros_vent_jet_sprite_life_frames_us;
extern s32 koros_vent_jet_glare_life_frames_us;
extern s32 koros_vent_jet_color_rare_us;
extern s32 koros_vent_jet_end_color_us;
extern s32 koros_vent_jet_color_main_us;
extern f32 koros_vent_jet_start_size_us;
extern f32 koros_vent_jet_end_size_us;
extern f32 koros_vent_nozzle_height_us;
extern f32 koros_vent_nozzle_radius_us;
extern f32 koros_vent_reference_scale_us;
extern f32 koros_vent_jet_spread_us;
extern f32 koros_vent_jet_speed_us;
extern f32 koros_vent_jet_gravity_us;
extern KorosVentJetEmitKorosParticleTextureLists D_L14_0021F958_0035C620;
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
/* Emits one frame of the jet venting from one of the moby's four sides: spinning sprites that
   fade as the vent timer (pvar +0x44) runs out, with an occasional glare. */
void koros_vent_jet_emit_us(struct Moby *a0, s32 dir) {
    vu0_v4 v;
    vu0_v4 r;
    vu0_v4 d0 = { koros_vent_nozzle_radius_us, 0.0f, koros_vent_nozzle_height_us };
    vu0_v4 d1 = { 0.0f, koros_vent_nozzle_radius_us, koros_vent_nozzle_height_us };
    vu0_v4 d2 = { -koros_vent_nozzle_radius_us, 0.0f, koros_vent_nozzle_height_us };
    vu0_v4 d3 = { 0.0f, -koros_vent_nozzle_radius_us, koros_vent_nozzle_height_us };
    vu0_v4 w;
    vu0_v4 d;
    vu0_q qp1, qp2, qv, qw;
    struct KorosVentVars *s = a0->pvar;
    struct Particle *e;
    f32 t;
    f32 x;
    s32 i;
    s32 k;
    s32 n;
    s32 alpha;
    s32 col;
    switch (dir) {
    case 0:
        v = d0;
        break;
    case 1:
        v = d1;
        break;
    case 2:
        v = d2;
        break;
    case 3:
        v = d3;
        break;
    }
    t = a0->scale / koros_vent_reference_scale_us;
    vec_scale_us(&v, &v, t);
    vec_rotate_by_matrix_us(&v, &v, a0->matrix);
    __asm__("lqc2 %0, %1" : "=j"(qp1) : "m"(a0->position));
    __asm__("lqc2 %0, %1" : "=j"(qp2) : "m"(a0->position));
    __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(v));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp1));
    __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qv));
    *(vu0_q *)&d = 0;
    d.z = koros_vent_nozzle_height_us * t;
    w = d;
    __asm__("lqc2 %0, %1" : "=j"(qw) : "m"(w));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qw) : "j"(qw), "j"(qp2));
    __asm__("sqc2 %1, %0" : "=m"(w) : "j"(qw));
    n = s->vent_frames;
    if (n < 50) {
        alpha = (u8)(s32)((f32)n * 127.0f / 50.0f);
    } else {
        alpha = 0x7F;
    }
    for (i = 0; i < koros_vent_jet_sprite_count_us; i++) {
        vec_sub_ba(&d, &v, &w);
        x = koros_vent_jet_spread_us * t;
        rand_direction_us(&r, x * 0.5f, x);
        vec_add_ab(&r, &r, &d);
        vec_set_length_us(&r, &r, rand_range_us(koros_vent_jet_speed_us * 0.5f, koros_vent_jet_speed_us) * NTSC_FRAME_TIME);
        col = rand_below_us(4) ? koros_vent_jet_color_main_us : koros_vent_jet_color_rare_us;
        col |= alpha << 24;
        k = rand_int_us(-2, 2);
        e = particle_spawn_spinning_sprite(&v, &r, koros_vent_jet_sprite_life_frames_us, k, col, koros_vent_jet_end_color_us, 0, koros_vent_jet_start_size_us * 210000.0f, koros_vent_jet_end_size_us * 210000.0f,
                              rand_range_us(koros_vent_jet_gravity_us * 0.3f, koros_vent_jet_gravity_us));
        if (e != 0) {
            e->texture = D_L14_0021F958_0035C620.unk_10[0];
            e->blend = rand_below_us(2) ? 0x48 : 0x44;
        }
    }
    if (rand_below_us(6) == 0) {
        particle_spawn_glare_us(&v, &r, rand_int_us(koros_vent_jet_glare_life_frames_us - 5, koros_vent_jet_glare_life_frames_us), rand_range_us(40.0f, 80.0f) * 0.00027777778f);
    }
}
/* localdecomp:end func_L14_0035C620 */
