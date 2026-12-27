#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/effects_types.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_00323518 */
#include "vu0.h"
extern struct ParticleTypeTextures particle_type_textures_us[];
extern s32 D_L01_001DCA40_00323518;
__asm__(".extern D_L01_001DCA40_00323518, 4");
extern s32 D_L01_001DCA20_00323518;
__asm__(".extern D_L01_001DCA20_00323518, 4");
extern u8 zero_vector_us_l01[8];
/* Spawns the N90's muzzle flame at the barrel that just fired: nine pairs of flame particles
   stepping along the gun. */
void n90_muzzle_flames_spawn_us(struct Moby *obj) {
    extern void vec_scale_us(void *, void *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern s32 rand_below_us(s32);
    extern struct Particle *particle_spawn_flame(void *, u8 *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    N90MuzzleFlamesSpawnView pos, delta, step, jitter;
    struct N90Vars *vars = obj->pvar;
    f32 size, spread;
    s32 i, spin;
    struct Particle *p;
    if (D_L01_001DCA40_00323518) {
        pos.q = *(vu0_q *)&vars->position;
    }
    else {
        pos.q = *(vu0_q *)&vars->muzzle_right;
    }
    vec_scale_us(&delta, &obj->matrix[1], -0.1f);
    vec_add_ba(&pos, &pos, &delta);
    vec_scale_us(&step, &obj->matrix[2], 0.15f);
    vec_add_ab(&pos, &pos, &step);
    vec_scale_us(&step, &obj->matrix[2], -0.033333335f);
    if (D_L01_001DCA20_00323518) { size = 0.2f; spread = 0.15f; }
    else { size = 0.175f; spread = 0.1f; }
    for (i = 0; i < 9; i++) {
        jitter.f[0] = pos.f[0] + rand_range_signed_us(0.0f, spread);
        jitter.f[1] = pos.f[1] + rand_range_signed_us(0.0f, spread);
        jitter.f[2] = pos.f[2] + rand_range_signed_us(0.0f, spread);
        spin = rand_below_us(255);
        particle_spawn_flame(&jitter, zero_vector_us_l01, 4, 0x808080, spin, 127, 127,
                          size * 210000.0f, size * 210000.0f, 0.0f, 1);
        p = particle_spawn_flame(&pos, zero_vector_us_l01, 4, 0x203080, spin, 16, 16,
                             262500.0f, 262500.0f, 0.0f, 1);
        if (p) {
            p->texture = *particle_type_textures_us[0].texture;
        }
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L01_00323518 */
