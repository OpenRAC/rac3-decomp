#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

extern u8 D_L01_001E2AC0_003AC9D0[];

/* localdecomp:start func_L01_003AC9D0 */
__asm__(".extern D_L01_001DE4FC_003AC9D0, 4");
__asm__(".extern D_L01_001DE500_003AC9D0, 4");
__asm__(".extern D_L01_001DE504_003AC9D0, 4");
__asm__(".extern D_L01_001DE508_003AC9D0, 4");
__asm__(".extern D_L01_001DE50C_003AC9D0, 4");
__asm__(".extern D_L01_001DE510_003AC9D0, 4");
__asm__(".extern D_L01_001DE514_003AC9D0, 4");
extern s32 D_L01_001DE4FC_003AC9D0;
extern f32 D_L01_001DE500_003AC9D0;
extern s32 D_L01_001DE504_003AC9D0;
extern s32 D_L01_001DE508_003AC9D0;
extern s32 D_L01_001DE50C_003AC9D0;
extern s32 D_L01_001DE510_003AC9D0;
extern s32 D_L01_001DE514_003AC9D0;

extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
/* Spawns the bomb's explosion effects: debris pieces, fireballs and blast flashes, with more
   fireballs when the camera point at `camera_transform` is near and an extra flash when it is
   farther than 9 units. */
void bomb_explosion_effects_us(struct Moby *m) {
    extern f32 vec_length_us(void *);
    extern void clamp_vector_length(void *, void *, f32);
    extern u8 *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
    extern void *particle_spawn_fireball(void *pos, vu0_v4 *vel, s32 color, s32 endColor, s32 life,
                                  s32 a, s32 b, f32 size, f32 jitter, s32 c);
    extern u8 *explosion_l01_dome_spawn(s32, void *, vu0_v4 *, s32, f32, u8, u8, u8, u8);
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    struct Bomb3Vars *vars;
    s32 i;
    s32 n;
    f32 d;
    f32 extra;
    f32 s;
    s32 cg, cb, ca;

    v0 = (vu0_v4){0};
    v0.z = 0.033333335f;
    vars = m->pvar;
    for (i = 0; i < D_L01_001DE4FC_003AC9D0; i++) {
        v2 = (vu0_v4){0};
        v2.x = rand_range_us(-1.0f, 1.0f);
        v2.y = rand_range_us(-1.0f, 1.0f);
        v1 = v2;
        vec_set_length_us(&v1, &v1, rand_range_us(6.5f, 10.0f) * 0.016666668f);
        v1.z = D_L01_001DE500_003AC9D0 * 0.016666668f;
        debris_piece_spawn_us(&m->position, &v1, rand_int_us(60, 90), 1, 4, 0);
    }
    vec_sub_ba(&v1, &D_L01_001E2AC0_003AC9D0, &m->position);
    d = vec_length_us(&v1);
    v3 = (vu0_v4){0};
    v3.x = rand_range_us(-1.0f, 1.0f);
    v3.y = rand_range_us(-1.0f, 1.0f);
    v3.z = rand_range_us(-1.0f, 1.0f);
    v1.z += d * 0.5f;
    v2 = v3;
    vec_set_length_us(&v2, &v2, d * 0.2f * 0.016666668f);
    vec_set_length_us(&v1, &v1, (d + d) * 0.016666668f);
    vec_add_ab(&v2, &v2, &v1);
    clamp_vector_length(&v2, &v2, 0.16666667f);
    debris_piece_spawn_us(&m->position, &v2, rand_int_us(60, 90), 1, 4, 0);
    if (d < 6.0f) {
        n = (s32)d + 1;
    } else {
        n = 4;
    }
    extra = 0.0f;
    if (d < 7.0f) {
        extra = 7.0f - d;
    }
    if (n > 0) {
        i = n;
        do {
            s32 a, b;
            s = rand_range_us(8.0f, 10.0f) * 0.016666668f - extra * 0.016666668f;
            a = rand_int_us(15, 20);
            b = rand_int_us(25, 30);
            particle_spawn_fireball(&m->position, &v0, D_L01_001DE510_003AC9D0, D_L01_001DE514_003AC9D0, a, b, 0, 400000.0f, s, 0);
        } while (--i != 0);
    }
    if (9.0f < d) {
        cb = D_L01_001DE508_003AC9D0 >> 16;
        cg = D_L01_001DE508_003AC9D0 >> 8;
        ca = D_L01_001DE508_003AC9D0 >> 24;
        explosion_l01_dome_spawn((s32)m, &m->position, &v0, 24, 3.0f, D_L01_001DE508_003AC9D0, cg, cb, ca);
    }
    cb = D_L01_001DE504_003AC9D0 >> 16;
    cg = D_L01_001DE504_003AC9D0 >> 8;
    ca = D_L01_001DE504_003AC9D0 >> 24;
    explosion_l01_dome_spawn((s32)m, &m->position, &v0, 20, 3.0f, D_L01_001DE504_003AC9D0, cg, cb, ca);
    cb = D_L01_001DE50C_003AC9D0 >> 16;
    cg = D_L01_001DE50C_003AC9D0 >> 8;
    ca = D_L01_001DE50C_003AC9D0 >> 24;
    explosion_l01_dome_spawn((s32)m, &m->position, &v0, 29, 2.0f, D_L01_001DE50C_003AC9D0, cg, cb, ca);
    vars->unk_00 = 0;
}
/* localdecomp:end func_L01_003AC9D0 */
