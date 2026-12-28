#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L09_003DC3C0 */
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void fire_burst_spawn_us(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_lists_tyhrranosis_us[];


__asm__(".extern D_L09_00220098, 16");

/* Spawns an effect burst at the given place: one `fire_burst_spawn_us` call, sometimes a
 * `explosion_spawn_us` flash, then n pairs of `particle_spawn_spinning_sprite` particles in two colour/size sets with
 * random directions from rand_direction. */
void spawn_fire_burst_us(f32 x, u8 *p, s32 n) {
    u8 loc[0x10];
    struct Particle *r;
    s32 cnt;

    rand_direction_us(loc, NTSC_FRAME_TIME, 0.033333335f);
    fire_burst_spawn_us(p, loc, 60, 7, 5, n, 0x1FF, 0, -1e+05f, x * 3.5f, -5.0f);
    if (rand_below_us(2) != 0) {
            explosion_spawn_us(p, x, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    if (n > 0) {
        SpawnFireBurstTextureTable *tb = particle_texture_lists_tyhrranosis_us;
        cnt = n;
        do {
            rand_direction_us(loc, 0.05833333731f, 0.1166666746f);
            r = particle_spawn_spinning_sprite(p, loc, 60, rand_int_us(-2, 2), 0x7F407FFF, 0x407FFF, (x * 3.0f) * 2.1e+05f, (x * 3.0f) * 2.1e+05f, rand_range_us(-6.0f, -10.0f), 0);
            if (r != 0) {
                r->draw_range = 0xF2;
                r->texture = ((u8 *)tb->unk_184)[3];
            }
            vec_scale_us(loc, loc, 2.0f);
            ((vu0_v4 *)loc)->z = fabs_asm(((vu0_v4 *)loc)->z);
            r = particle_spawn_spinning_sprite(p, loc, 60, rand_int_us(-2, 2), 0x7F0048FF, 0x48FF, ((x * 3.0f) * 0.4f) * 2.1e+05f, ((x * 3.0f) * 0.04f) * 2.1e+05f, rand_range_us(24.0f, 4e+01f), 0);
            if (r != 0) {
                r->draw_range = 0xF2;
                r->texture = ((u8 *)tb->unk_184)[3];
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L09_003DC3C0 */
