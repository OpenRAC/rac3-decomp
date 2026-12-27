#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

extern s32 rand_below_us(s32);
void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "structs/globals_gameplay.h"
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void sprayer_enemy_spray_particles_us(void *, void *, void *, f32);

/* localdecomp:start func_L03_0039D850 */
extern struct ParticleTextureLists particle_texture_lists_l03_us;
__asm__(".extern D_L03_0021F318, 16");
extern f32 rand_range_us(f32, f32);
extern void vec_jitter_us(f32 *v, f32 r);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void particle_spawn_cold_splash(void *, void *, f32, s32, s32, s16, s32);

/* Emits the spray particles from 'src' along 'dir'; 'reach' (0 to 1) sets how many and how far.
   About one frame in 20 also adds a splash particle. */
void sprayer_enemy_spray_particles_us(void *arg, void *src, void *dir, f32 r) {
    vu0_v4 p0;
    vu0_v4 d;
    vu0_v4 pos;
    vu0_v4 t;
    vu0_v4 vel;
    int n;
    vu0_v4 *pp = &p0;
    vu0_v4 *pd = &d;
    p0 = *(vu0_v4 *)src;
    d = *(vu0_v4 *)dir;
    n = (s32)(r * 8.0f);
    {
        int j;
        for (j = 0; j < n; j++) {
            f32 k = rand_range_us(0.0f, r);
            s32 life;
            f32 sz;
            struct Particle *p;
            vec_scale_us(&t, pd, k);
            vec_add_ba(&pos, pp, &t);
            vec_jitter_us(&pos.x, k * 0.19f + 0.01f);
            *(vu0_q *)&vel = 0;
            vel.z = k * 0.1000000089f + 0.1666666716f;
            life = rand_int_us(4, 6);
            sz = k * 294000.0f + 126000.01f;
            p = particle_spawn_ember_us(&pos, &vel, life, 0x7F, 0xFF4040, rand_below_us(2) != 0 ? 3 : -3, sz, -sz / (f32)life, 1.0f, 0.0f, 0.0f);
            if (p != 0) {
                p->texture = particle_texture_lists_l03_us.unk_16C[1];
            }
        }
    }
    if (rand_below_us(20) == 0) {
        f32 sz;
        vec_set_length_us(&pos, pd, rand_range_us(0.05000000447f, 0.1333333403f));
        vec_jitter_us(&pos.x, 0.01666666754f);
        sz = rand_range_us(21000.0f, 63000.004f);
        particle_spawn_cold_splash(pp, &pos, sz, 0x80A02020, 0x20808080, rand_int_us(40, 60), 0);
    }
}
/* localdecomp:end func_L03_0039D850 */
