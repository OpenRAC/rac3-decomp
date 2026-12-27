#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L07_003D8618 */
#include "vu0.h"

extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(f32, f32, void *, void *, s32, s32, s32, s32, s32, s32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 explosion_l07_flame_speed;
__asm__(".extern D_L07_001DE8D0, 4");
extern s32 explosion_l07_flame_life;
__asm__(".extern D_L07_001DE8D4, 4");
extern f32 explosion_l07_spark_speed;
__asm__(".extern D_L07_001DE8D8, 4");
extern f32 explosion_l07_red_spark_speed_scale;
__asm__(".extern D_L07_001DE8DC, 4");
extern f32 explosion_l07_spark_size;
__asm__(".extern D_L07_001DE8E0, 4");
extern s32 explosion_l07_spark_life;
__asm__(".extern D_L07_001DE8E4, 4");
extern f32 explosion_l07_orange_spark_gravity;
__asm__(".extern D_L07_001DE8E8, 4");
extern f32 explosion_l07_red_spark_gravity;
__asm__(".extern D_L07_001DE8EC, 4");
extern u8 particle_texture_lists_l07[];


/* Emits a burst at p: one glow effect, with a 1 in cnt chance of an explosion, and n pairs of
   spinning sparks. x scales the sizes. */
void explosion_l07_burst_spawn(f32 scale, void *pos, s32 count, s32 a, s32 explosion_odds) {
    u8 velocity[0x10];
    struct Particle *particle;

    rand_direction(velocity, explosion_l07_flame_speed * 0.5f * 0.020000001f, explosion_l07_flame_speed * 0.020000001f);
    fire_burst_spawn(-1e+05f, scale * 3.5f, pos, velocity, explosion_l07_flame_life, 7, 5, count, a, 0, -5.0f);
    if (explosion_odds > 0) {
        if (rand_below(explosion_odds) == 0) {
            explosion_spawn(pos, scale, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (count > 0) {
        ExplosionL07BurstSpawnTextures *textures = particle_texture_lists_l07;
        do {
            rand_direction(velocity, explosion_l07_spark_speed * 0.5f * 0.020000001f, explosion_l07_spark_speed * 0.020000001f);
            {
                s32 k = (explosion_l07_spark_life * 5 + 2) / 6;
                s32 j = rand_int(-2, 2);
                f32 s = explosion_l07_spark_size * scale * 210000.0f;
                f32 t = rand_range(explosion_l07_orange_spark_gravity * 0.6f, explosion_l07_orange_spark_gravity);
                particle = particle_spawn_spinning_sprite(pos, velocity, k, j, 0x7F407FFF, 0x407FFF, s, s, t, 0);
            }
            if (particle != 0) {
                particle->draw_range = 0xF2;
                particle->texture = (textures->unk_184)[3];
            }
            vec_scale(velocity, velocity, explosion_l07_red_spark_speed_scale);
            ((vu0_v4 *)velocity)->z = fabs_asm(((vu0_v4 *)velocity)->z);
            {
                s32 k = (explosion_l07_spark_life * 5 + 2) / 6;
                s32 j = rand_int(-2, 2);
                f32 u = explosion_l07_spark_size * scale;
                f32 s0 = u * 0.4f * 210000.0f;
                f32 s1 = u * 0.04f * 210000.0f;
                f32 t = rand_range(explosion_l07_red_spark_gravity * 0.6f, explosion_l07_red_spark_gravity);
                particle = particle_spawn_spinning_sprite(pos, velocity, k, j, 0x7F0048FF, 0x48FF, s0, s1, t, 0);
            }
            if (particle != 0) {
                particle->draw_range = 0xF2;
                particle->texture = (textures->unk_184)[3];
            }
            count--;
        } while (count != 0);
    }
}
/* localdecomp:end func_L07_003D8618 */

/* localdecomp:start func_L07_003D89A8 */
#include "vu0.h"


extern s32 sphere_frustum_classify(void *, f32);
extern void explosion_l07_burst_spawn(f32, void *, s32, s32, s32);
extern s32 explosion_l07_burst_count;
__asm__(".extern D_L07_001DE8F0, 4");

/* If a sphere at the moby is in view, scatters `explosion_l07_burst_count` bursts around a random point near
   it. height raises that point, spread scatters it, jitter scatters the bursts and size sets how
   big they are. */
void moby_explosions_l07_spawn(f32 height, f32 spread, f32 jitter, f32 size, struct Moby *moby, s32 n, s32 col, s32 cnt) {
    vu0_v4 sphere;
    vu0_v4 centre;
    vu0_v4 burst_pos;
    f32 f;
    s32 i;

    col = (col == 0x1FF) ? 0xFF : col;
    sphere = *(vu0_v4 *)&moby->position;
    sphere.w = size + size;
    f = 128.0f;
    if (col > 0x80) {
        f = (f32)col;
    }
    if (sphere_frustum_classify(&sphere, f) >= 0) {
        rand_direction(&centre, spread * 0.8f, spread * 1.2f);
        centre.z += height;
        vec_add_ba(&centre, &centre, &moby->position);
        for (i = 0; i < explosion_l07_burst_count; i++) {
            rand_direction(&burst_pos, jitter * 0.75f, jitter * 1.25f);
            vec_add_ab(&burst_pos, &centre, &burst_pos);
            explosion_l07_burst_spawn(size * 0.75f, &burst_pos, n, col, cnt);
        }
    }
}
/* localdecomp:end func_L07_003D89A8 */
