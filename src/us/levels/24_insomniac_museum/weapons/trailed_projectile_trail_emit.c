#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0034C480 */
#include "vu0.h"
extern u8 *D_L24_0021EFD8_0034C480[];
extern u8 *D_L24_0021F0AC_0034C480[];
extern vu0_v4 hero_gravity_down_us;
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern struct TrailedProjectileTrailRecord *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(f32 *, f32);
extern struct TrailedProjectileTrailRecord *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Leaves a spark trail between the projectile's previous position (pb) and its current one (pa):
   ember particles spaced along its movement and one fire puff at the projectile. */
void trailed_projectile_trail_emit_us(struct Moby *m, vu0_v4 *pa, vu0_v4 *pb) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v30;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 *vel;
    f32 len;
    s32 n;
    s32 i;
    s32 color;
    s32 x;
    struct TrailedProjectileTrailRecord *p;
    a = *pa;
    vel = m->pvar;
    b = *pb;
    len = vec_length_us(vel);
    n = (s32)(len / 0.1f);
    c = b;
    vec_sub_ab(&d, &a, &b);
    vec_set_length_us(&d, &d, len / (f32)n);
    v60 = hero_gravity_down_us;
    for (i = 0; i < n; i++) {
        s32 life = (s32)rand_range_signed_us(1.0f, 3.0f);
        s32 r;
        s32 size;
        s32 color;
        struct TrailedProjectileTrailRecord *p;
        f32 s = rand_range_us(0.1f, 0.2f) * 0.0166666675359f;
        vec_scale_us(&v30, &v60, -s);
        r = rand_int_us(2, 4);
        if (random_next_us() & 2) {
            size = 0x40;
            color = 0x7F0000FF;
        } else {
            size = 0x60;
            color = 0x7F0000FF;
        }
        p = particle_spawn_ember_us(&c, &v30, r, size, color, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&c, &c, &d);
        if (p != 0) {
            p->unk_02 = *D_L24_0021EFD8_0034C480[0x5C / 4];
            p->unk_03 = (size == 0x40) ? 0x48 : 0x44;
        }
    }
    vec_scale_us(&v70, vel, -0.0333333350718f);
    color = 0x7F1010FF;
    vec_jitter_us(&v70.x, 0.0333333350718f);
    v70.z += 0.0333333350718f;
    if (rand_below_us(2)) color = 0x7F2020FF;
    x = rand_int_us(10, 20);
    p = particle_spawn_fire_puff_us(&m->position, &v70, color, 0xFF, x, 0, -1, -1, 0, 73500.0f);
    if (p != 0) {
        p->unk_2C = 0.00166666670702f;
        p->unk_02 = *D_L24_0021F0AC_0034C480[0];
    }
}
/* localdecomp:end func_L24_0034C480 */
