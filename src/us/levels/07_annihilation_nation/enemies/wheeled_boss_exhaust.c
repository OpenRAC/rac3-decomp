#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L07_003B3508 */
typedef struct ParticleTextureLists {
    u8 pad0[0x1F0];
    u8 *sounds;
} ParticleTextureLists;
extern ParticleTextureLists particle_texture_lists_l07_us;
__asm__(".extern D_L07_0021EC98, 16");
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns flame particles at joints 0xE and 0xF of the moby, two per joint, with random life and
 * speeds, moving backwards along its direction and tagging them with a sound id. */
void wheeled_boss_exhaust_us(void *moby) {
    u8 *obj = moby;
    f32 pos[4];
    f32 vel[4];
    s32 i;
    s32 j;
    s32 life;
    f32 a;
    f32 b;
    f32 c;
    struct Particle *p;

    for (i = 0; i < 2; i++) {
        moby_point_position_us(obj, i + 0xE, pos);
        for (j = 1; j >= 0; j--) {
            vec_scale_us(vel, obj + 0xC0, -rand_range_us(0.16666667f, 0.25f));
            vec_jitter_us(vel, 0.06666667f);
            life = rand_int_us(0x28, 0x3C);
            a = rand_range_us(63000.004f, 1.47e+05f);
            b = rand_range_us(3.15e+05f, 5.25e+05f);
            c = rand_range_us(-0.0027777778f, -0.0055555557f);
            p = particle_spawn_flame(pos, vel, life, 0x202020, rand_below_us(2) ? 3 : -3, 0x60, 0, 0, a, b, c);
            if (p != 0) {
                p->texture = particle_texture_lists_l07_us.sounds[1];
                p->blend = 0x44;
            }
        }
    }
}
/* localdecomp:end func_L07_003B3508 */
