#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L34_00351370 */
extern f32 D_001DD798_sda;
__asm__(".extern D_001DD798_sda, 4");
extern f32 D_001DD79C_sda;
__asm__(".extern D_001DD79C_sda, 4");
extern f32 D_001DD7A0_sda;
__asm__(".extern D_001DD7A0_sda, 4");
extern s32 D_001DD7A8_sda;
__asm__(".extern D_001DD7A8_sda, 4");
extern s32 D_001DD7AC_sda;
__asm__(".extern D_001DD7AC_sda, 4");
extern f32 D_001DD7B0_sda;
__asm__(".extern D_001DD7B0_sda, 4");
extern f32 D_001DD7B4_sda;
__asm__(".extern D_001DD7B4_sda, 4");
extern f32 D_001DD7B8_sda;
__asm__(".extern D_001DD7B8_sda, 4");
extern f32 D_001DD7BC_sda;
__asm__(".extern D_001DD7BC_sda, 4");
extern f32 D_001DD7C0_sda;
__asm__(".extern D_001DD7C0_sda, 4");
extern f32 D_001DD7C4_sda;
__asm__(".extern D_001DD7C4_sda, 4");
extern u8 *vidcomic_particle_type_textures_l34_us[];


extern u32 colour_swap_channels(u32, s32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void particle_spawn_ash_flake_us(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Emits a stream of particles at a moby's position each step (fire puffs through
 * particle_spawn_fire_puff, `particle_spawn_ash_flake_us` and `particle_spawn_spinning_sprite`), each emitter on its own
 * fractional timer. */
void vidcomic_flame_jet_spawn_particles_us(struct Moby *a0, void *a1) {
    f32 v[4];
    struct VidcomicFlameJetSpawnParticlesVars *p;
    struct Particle *r;
    u32 c1;
    u32 c2;
    f32 sc;

    p = a0->pvar;
    sc = D_001DD798_sda;
    c1 = colour_swap_channels(0x4F007FFF, 0);
    c2 = colour_swap_channels(0x1F00007F, 0);
    p->unk_2C += D_001DD7BC_sda;
    while (p->unk_2C >= 1.0f) {
        p->unk_2C -= 1.0f;
        rand_direction_us(v, D_001DD79C_sda * 0.016666668f, D_001DD7A0_sda * 0.016666668f);
        {
            f32 t = -(D_001DD7A0_sda * 3.0f * 0.016666668f * a0->matrix[2].z);
            v[2] = fabs_asm(v[2]) + t;
        }
        particle_spawn_fire_puff_us(a1, v, c1, c2, rand_int_us(0x14, 0x23), 1, -1, -1, 0, sc * 40000.0f);
    }
    p->unk_28 += D_001DD7C0_sda;
    while (p->unk_28 >= 1.0f) {
        p->unk_28 -= 1.0f;
        rand_direction_us(v, D_001DD7B0_sda * 0.016666668f, D_001DD7B4_sda * 0.016666668f);
        {
            f32 a = fabs_asm(v[2]);
            f32 b = -(rand_range_us(D_001DD7A0_sda, D_001DD7A0_sda * 4.0f) * 0.016666668f * a0->matrix[2].z);
            v[2] = a + b + D_001DD7B8_sda;
        }
        particle_spawn_ash_flake_us(a1, v, rand_int_us(D_001DD7AC_sda, D_001DD7A8_sda));
    }
    p->unk_20 += D_001DD7C4_sda;
    while (p->unk_20 >= 1.0f) {
        p->unk_20 -= 1.0f;
        vec_scale_us(v, &a0->matrix[2], -0.15f);
        r = particle_spawn_spinning_sprite(a1, v, 0x1E, 1, 0x7F00B4FF, 0x3000B4FF, 0, 147000.0f, 42000.0f, -5.0f);
        if (r != 0) {
            r->texture = *vidcomic_particle_type_textures_l34_us[4];
            r->blend = rand_below_us(2) != 0 ? 0x44 : 0x48;
        }
        r = particle_spawn_spinning_sprite(a1, v, 0xF, 1, 0x7F007EFF, 0x40007EFF, 0, 63000.004f, 21000.0f, 0.0f);
        if (r != 0) {
            r->texture = *vidcomic_particle_type_textures_l34_us[0x16C / 4];
            r->blend = 0x48;
        }
    }
}
/* localdecomp:end func_L34_00351370 */
