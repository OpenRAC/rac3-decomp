#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"

/* localdecomp:start func_L14_0040BD90 */
typedef struct {
    u8 pad[0x184];
    u8 *unk_184;
} KorosParticleListsView;
extern KorosParticleListsView D_L14_0021F958_0040BD90;
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, u32, u32, s32, f32, f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_range_signed_us(f32, f32);
/* Spawns a burst of 15 to 20 spinning sprites scattered round a point, each drifting outward,
   about half with an extra small spark. */
void koros_spark_burst_spawn_us(void *pos) {
    vu0_v4 p;
    vu0_v4 q;
    vu0_v4 d;
    s32 r;
    s32 n;
    s32 life;
    s32 life2;
    s32 k;
    s32 c;
    f32 spd;
    f32 sz;
    f32 rad;
    f32 a;
    struct Particle *e;
    vu0_v4 *pp;
    f32 sz2;
    p = *(vu0_v4 *)pos;
    pp = &p;
    r = rand_int_us(15, 20);
    spd = rand_range_us(0.0f, 0.035f);
    for (n = 0; n < r; n++) {
        life = rand_int_us(100, 150);
        sz = rand_range_us(1.0f, 2.0f);
        sz2 = sz + sz;
        q = *pp;
        rad = rand_range_us(0.6f, 3.0f);
        a = rand_range_us(-3.1415927f, 3.1415927f);
        vec_add_dir_from_angles(&q, &q, rad, a, rand_range_us(-3.1415927f, 3.1415927f));
        vec_sub_ab(&d, &q, pp);
        vec_set_length_us(&d, &d, spd);
        k = rand_int_us(-1, 1);
        e = particle_spawn_spinning_sprite(&q, &d, life, k, 0x7F407FFF, 0x001020FF, 0, sz * 210000.0f, sz2 * 210000.0f, 0.0f);
        if (e != 0) {
            e->draw_range = 0xF2;
            e->texture = D_L14_0021F958_0040BD90.unk_184[3];
            if (rand_below_us(2) == 0) {
                e->blend = 0x44;
            }
        }
        if (rand_below_us(2) == 0) {
            vec_set_length_us(&d, &d, rand_range_us(0.1f, 0.3f));
            c = (s32)rand_range_signed_us(2.0f, 5.0f);
            life2 = rand_int_us(40, 65);
            e = particle_spawn_sprite_us(&q, &d, life2, 0x7F407FFF, c, 0x7F, 0x7F, rand_range_us(0.5f, 1.0f) * 210000.0f, 0.0f, 0.0f, 1);
            if (e != 0) {
                e->draw_range = 0xF2;
                if (rand_below_us(2) == 0) {
                    e->blend = 0x44;
                }
            }
        }
    }
}
/* localdecomp:end func_L14_0040BD90 */
