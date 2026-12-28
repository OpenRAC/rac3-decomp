#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/hero.h"
#include "structs/koros_records.h"
#include "structs/particle.h"

#include "vu0.h"
extern void koros_blast_breakable_particles_us(struct KorosBlastBreakableRecord *, f32, f32);

/* localdecomp:start func_L14_0035C060 */
typedef struct {
    u8 pad[0x5C];
    u8 *unk_5C;
} S_35D088_c;
extern struct Hero hero_us;
extern CameraEyeView D_L14_001E1F80_0035C060;
extern S_35D088_c D_L14_0021F958_0035C060;
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns 15 dust sprites around the moby with particle_spawn_sprite, each drifting away from the
 * hero's direction at a random speed with a random life and colour. */
void koros_blast_breakable_particles_us(struct KorosBlastBreakableRecord *a0, f32 unused_f12, f32 unused_f13) {
    vu0_v4 m;
    vu0_v4 v;
    vu0_v4 p;
    f32 base;
    f32 r;
    f32 ang;
    s32 i;
    u32 col;
    s32 life;
    s32 k;
    struct Particle *e;
    s32 i2;
    u32 col2;
    s32 life2;
    f32 ang2;
    m = *(vu0_v4 *)&a0->unk_C0;
    base = fast_atan2_us(hero_us.pos.x - D_L14_001E1F80_0035C060.position.x, hero_us.pos.y - D_L14_001E1F80_0035C060.position.y);
    for (i = 14; i >= 0; i--) {
        col = 0x625D34;
        r = rand_range_us(0.004166666883975267f, 0.010000000707805157f);
        ang = angle_add_us(base, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
        v.x = fast_cos_us(ang) * r;
        v.y = fast_sin_us(ang) * r;
        v.z = 0.0f;
        p.x = a0->unk_10 + rand_range_us(-1.0f, 1.0f);
        p.y = a0->unk_14 + rand_range_us(-1.0f, 1.0f);
        p.z = a0->unk_18 + 0.5f;
        if (rand_below_us(4) != 0) {
            col = 0x4F5C8DC0;
        }
        life = rand_int_us(40, 60);
        /* BUG: the limits are the wrong way round, so this is always -1. */
        k = rand_int_us(-1, -3);
        e = particle_spawn_sprite_us(&p, &v, life, col, k, 0x3F, 0, 63000.004f, 336000.0f, rand_range_us(-0.5f, -3.0f) * 0.00027777778450399637f, 0);
        if (e != 0) {
            e->blend = 0x44;
            e->texture = D_L14_0021F958_0035C060.unk_5C[0];
        }
    }
    if (a0->unk_E8 == 1.0f) {
        for (i2 = 39; i2 >= 0; i2--) {
            col2 = 0x625D34;
            p.x = a0->unk_10 + rand_range_signed_us(0.0f, 0.15f);
            p.y = a0->unk_14 + rand_range_signed_us(0.0f, 0.15f);
            p.z = a0->unk_18 + 0.2f;
            ang2 = angle_add_us(base, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
            v.x = fast_cos_us(ang2) * 0.10000000894069672f;
            v.y = fast_sin_us(ang2) * 0.10000000894069672f;
            v.z = 0.0f;
            if (rand_below_us(3) != 0) {
                col2 = 0x4C777C;
            }
            life2 = rand_int_us(50, 70);
            /* BUG: the limits are the wrong way round, so this is always -2. */
            k = rand_int_us(-2, -4);
            e = particle_spawn_sprite_us(&p, &v, life2, col2, k, 0x40, 0, 63000.004f, 168000.0f, 0.0f, 0);
            if (e != 0) {
                e->texture = D_L14_0021F958_0035C060.unk_5C[0];
            }
        }
    }
}
/* localdecomp:end func_L14_0035C060 */
