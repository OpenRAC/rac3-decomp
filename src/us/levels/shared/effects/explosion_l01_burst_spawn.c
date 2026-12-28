#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_003B6CF0 */
extern f32 D_001DE80C_sda;
__asm__(".extern D_001DE80C_sda, 4");
extern s32 D_001DE814_sda;
__asm__(".extern D_001DE814_sda, 4");
extern f32 D_001DE818_sda;
__asm__(".extern D_001DE818_sda, 4");
extern f32 D_001DE81C_sda;
__asm__(".extern D_001DE81C_sda, 4");
extern f32 D_001DE820_sda_003B6CF0;
__asm__(".extern D_001DE820_sda_003B6CF0, 4");
extern f32 D_001DE828_sda;
__asm__(".extern D_001DE828_sda, 4");
extern f32 D_001DE82C_sda;
__asm__(".extern D_001DE82C_sda, 4");
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void fire_burst_spawn_us(void *, void *, f32, f32, s32, f32, s32, s32, s32, void *, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_type_textures_us[];


__asm__(".extern D_L01_00221118, 16");

/* Spawns a spray of particles at a position: one larger burst, an occasional extra effect, then n
 * random-direction particles via `particle_spawn_spinning_sprite`, some with a second smaller flatter particle. */
void explosion_l01_burst_spawn_us(f32 x, u8 *p, s32 n, u8 *a, s32 cnt, s32 w) {
    u8 loc[0x10];
    struct Particle *r;
    s32 k;
    f32 fa, f21, f20, t;
    s32 v;

    rand_direction_us(loc, D_001DE80C_sda * 0.5f * NTSC_FRAME_TIME, D_001DE80C_sda * NTSC_FRAME_TIME);
    fire_burst_spawn_us(p, loc, -1e+05f, x * 3.5f, D_001DE814_sda, -5.0f, 7, 5, n, a, 0);
    if (cnt > 0) {
        if (rand_below_us(cnt) == 0) {
            explosion_spawn_us(p, x, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        ExplosionL01BurstSpawnTextures *tb = particle_type_textures_us;
        cnt = n;
        v = 0xF2;
        do {
            rand_direction_us(loc, D_001DE818_sda * 0.5f * NTSC_FRAME_TIME, D_001DE818_sda * NTSC_FRAME_TIME);
            k = rand_int_us(-2, 2);
            fa = D_001DE820_sda_003B6CF0;
            fa = fa * x;
            fa = fa * 2.1e+05f;
            t = rand_range_us(D_001DE828_sda * 0.6f, D_001DE828_sda);
            r = particle_spawn_spinning_sprite(p, loc, w, k, 0x7F407FFF, 0x407FFF, fa, fa, t, 0);
            if (r != 0) {
                r->draw_range = v;
                r->texture = ((u8 *)tb->unk_184)[3];
            }
            if (rand_below_us(5) == 0) {
                vec_scale_us(loc, loc, D_001DE81C_sda);
                ((vu0_v4 *)loc)->z = fabs_asm(((vu0_v4 *)loc)->z);
                k = rand_int_us(-2, 2);
                f20 = D_001DE820_sda_003B6CF0;
                f20 = f20 * x;
                f21 = f20 * 0.04f;
                f20 = f20 * 0.4f;
                f21 = f21 * 2.1e+05f;
                f20 = f20 * 2.1e+05f;
                t = rand_range_us(D_001DE82C_sda * 0.6f, D_001DE82C_sda);
                r = particle_spawn_spinning_sprite(p, loc, w, k, 0x7F0048FF, 0x48FF, f20, f21, t, 0);
                if (r != 0) {
                    r->draw_range = v;
                    r->texture = ((u8 *)tb->unk_184)[3];
                }
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L01_003B6CF0 */
