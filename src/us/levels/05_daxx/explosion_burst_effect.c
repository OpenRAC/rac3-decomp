#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_00430348 */
/*
 * `explosion_spawn_us` takes its float second and `particle_spawn_spinning_sprite` its int after
 * the three floats (the order of the argument moves); the fabs is include/vu0.h's fabs_asm, which
 * retail's abs.s after `vec_scale_us` is scheduled as.
 */
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void fire_burst_spawn_us(void *, void *, f32, f32, s32, f32, s32, s32, s32, void *, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_001DC2C4_sda;
__asm__(".extern D_001DC2C4_sda, 4");
extern f32 D_001DC2D0_sda;
__asm__(".extern D_001DC2D0_sda, 4");
extern f32 D_001DC2D4_sda;
__asm__(".extern D_001DC2D4_sda, 4");
extern f32 D_001DC2D8_sda;
__asm__(".extern D_001DC2D8_sda, 4");
extern f32 D_001DC2DC_sda;
__asm__(".extern D_001DC2DC_sda, 4");
extern f32 D_001DC2E8_sda;
__asm__(".extern D_001DC2E8_sda, 4");
extern f32 D_001DC2EC_sda;
__asm__(".extern D_001DC2EC_sda, 4");
extern s32 D_001DC2CC_sda;
__asm__(".extern D_001DC2CC_sda, 4");
extern s32 D_001DC2C8_sda;
__asm__(".extern D_001DC2C8_sda, 4");
extern s32 D_001DC2E0_sda;
__asm__(".extern D_001DC2E0_sda, 4");
extern s32 D_001DC2E4_sda;
__asm__(".extern D_001DC2E4_sda, 4");
extern s32 D_001DC2F0_sda;
__asm__(".extern D_001DC2F0_sda, 4");
extern u8 particle_texture_table_us[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ExplosionBurstEffectData;

__asm__(".extern D_L40_0029B0D8, 16");

/* Spawns a burst of impact effects at the point p: a ring of random-direction particles via
 * `fire_burst_spawn_us`, an occasional bigger burst via `explosion_spawn_us`, and n pairs of colored
 * particles via `particle_spawn_spinning_sprite`. */
void explosion_burst_effect_us(f32 x, u8 *p, s32 n, u8 *a, s32 cnt) {
    u8 loc[0x10];
    struct Particle *r;
    s32 k;
    f32 f22, f20, f21, f23, t;
    s32 v;

    rand_direction_us(loc, (D_001DC2C4_sda * 0.5f)*0.016666668f, D_001DC2C4_sda*0.016666668f);
    fire_burst_spawn_us(p, loc, -1e+05f, x * D_001DC2D0_sda, D_001DC2CC_sda, -5.0f, 7, 5, D_001DC2C8_sda, a, 0);
    if (cnt > 0) {
        if (rand_below_mp_us(cnt) == 0) {
            explosion_spawn_us(p, x*0.6f, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        ExplosionBurstEffectData *tb = particle_texture_table_us;
        cnt = n;
        v = 0xF2;
        do {
            rand_direction_us(loc, (D_001DC2D4_sda*0.5f)*0.016666668f, D_001DC2D4_sda*0.016666668f);
            k = rand_int_mp_us(-2, 2);
            f23 = (D_001DC2DC_sda * x) * 2.1e+05f;
            t = rand_range_mp_us(D_001DC2E8_sda*0.6f, D_001DC2E8_sda);
            r = particle_spawn_spinning_sprite(p, loc, D_001DC2E0_sda, k, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (r != 0) {
                r->draw_range = v;
                r->blend = rand_below_mp_us(D_001DC2F0_sda) ? 0x44 : 0x48;
                r->texture = ((u8 *)tb->unk_184)[3];
            }
            if(rand_below_mp_us(4)) {
            vec_scale_us(loc, loc, D_001DC2D8_sda);
            ((vu0_v4 *)loc)->z = fabs_asm(((vu0_v4 *)loc)->z);
            k = rand_int_mp_us(-2, 2);
            f22 = D_001DC2DC_sda * x;
            f21 = (f22 * 0.3f) * 2.1e+05f;
            f20 = (f22 * 0.04f) * 2.1e+05f;
            t = rand_range_mp_us(D_001DC2EC_sda*0.6f, D_001DC2EC_sda);
            r = particle_spawn_spinning_sprite(p, loc, D_001DC2E4_sda, k, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (r != 0) {
                r->draw_range = v;
                r->blend = rand_below_mp_us(D_001DC2F0_sda) ? 0x44 : 0x48;
                r->texture = ((u8 *)tb->unk_184)[3];
            }
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L40_00430348 */
