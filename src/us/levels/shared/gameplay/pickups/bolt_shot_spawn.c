#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `bolt_shot_spawn` in src/levels/shared/gameplay/pickups/bolt_shot_update.c.
 * Levers: the three w stores as a CHAIN (like the matched `projectile_spawn`): *(f32*)(obj+0xCC) =
 * *(f32*)(obj+0xDC) = *(f32*)(obj+0xEC) = 0.0f gives retail's mtc1 zero,f0 + three swc1;
 * D_L01_001D66B0_003CB388 as `extern s32 X; .extern X,16` + &X (la macro, no hoisted lui); the vec
 * copy of a2 right after the vec copy of a1 and the s+0x20 store before s+0x24. Loop 3 is retail's
 * UP-counter because `i` is NOT re-initialised: it carries on from loop 2 (i == 4 there), `for (j
 * = 0; i < 7; j++, i++)`. loop.c optimises loop 3 before loop 2, so i's initial value is unknown
 * to it: no iteration count, no reversal to a down-counter, i stays the counter (slti 7) and only
 * the pointer givs are strength-reduced. `i = 4` in the header (tried at every earlier effort
 * level) makes the start constant and gcc reverses the loop. j++ before i++ gives retail's order
 * of the pointer increments (s5 first). Parameters are declared (s32 a0, u8 *a1, u8 *a2, f32 a4,
 * s32 a3): same ABI as (.., s32 a3, f32 a4) (f32 -> $f12, ints a0..a3), only the order of the
 * entry copies changes (retail: mov.s f21,f12 before move s7,a3; callers' prototype order is
 * irrelevant to the bytes).
 */
/* localdecomp:start func_L01_003CB388 */
extern f32 D_001DEFD0_sda;
extern f32 D_001DEFD4_sda;
extern f32 D_001DEFD8_sda;
extern f32 D_001DEFDC_sda;
extern s32 D_001DEFE0_sda;
extern f32 D_001DF000_sda;
extern f32 D_001DF020_sda;
extern s32 D_001DF030_sda;
extern s32 D_001DF040_sda;
__asm__(".extern D_001DF040_sda, 4");
__asm__(".extern D_001DEFD0_sda, 4");
__asm__(".extern D_001DEFD4_sda, 4");
__asm__(".extern D_001DEFD8_sda, 4");
__asm__(".extern D_001DEFDC_sda, 4");
__asm__(".extern D_001DEFE0_sda, 4");
__asm__(".extern D_001DF000_sda, 4");
__asm__(".extern D_001DF020_sda, 4");
__asm__(".extern D_001DF030_sda, 4");
extern s32 D_L01_001D66B0_003CB388;
__asm__(".extern D_L01_001D66B0_003CB388, 16");
extern void gravity_direction_us(void *, void *, s32);
extern struct Moby *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_moving_ray(f32, f32, f32, f32, void *, void *, s32, s32, s32, s32, s32);
extern u8 *particle_spawn_sparkle(f32, f32, f32, void *, s32, s32, s32, s32, void *, s32);
extern u8 *particle_spawn_burst(f32, f32, void *, s32, s32, s32, s32, void *, s32, s32, s32, s32);

/* Spawns a class 0x1B33 moby at a1 with direction a2, a size a4 and two ints, builds an orthonormal
 * basis around the direction, and emits ten bursts, four sparkles and three bursts of particles at
 * a1. */
struct Moby *bolt_shot_spawn_us(s32 a0, u8 *a1, u8 *a2, f32 a4, s32 a3) {
    f32 tmp10[4] __attribute__((aligned(16)));
    f32 tmp20[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    struct Moby *obj;
    struct BoltShot2Vars *s;
    s32 i, j;

    gravity_direction_us(a1, tmp10, 1);
    obj = moby_spawn_us(0x1B33, 0x80);
    if (obj != 0) {
        s = obj->pvar;
        s->frames_left = 0x50;
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->state = 0;
        *(vu0_q *)&obj->position = *(vu0_q *)a1;
        *(vu0_q *)&s->dir = *(vu0_q *)a2;
        s->damage = a4;
        s->distance_travelled = 0;
        s->scroll_phase = 0;
        vec_set_length_us(tmp20, a2, 1.0f);
        *(vu0_q *)&obj->matrix[0] = *(vu0_q *)tmp20;
        vec3_cross_us(&obj->matrix[1], obj->matrix, tmp10);
        vec_set_length_us(&obj->matrix[1], &obj->matrix[1], 1.0f);
        vec3_cross_us(&obj->matrix[2], &obj->matrix[1], obj->matrix);
        obj->matrix[0].w = obj->matrix[1].w = obj->matrix[2].w = 0.0f;
        s->unk_20 = a0;
        s->full_push = a3;
        for (i = 0; i < 10; i++) {
            rand_direction_us(vel, 0.083333336f, 0.16666667f);
            particle_spawn_moving_ray(D_001DEFD0_sda, D_001DEFD4_sda, D_001DEFD8_sda, D_001DEFDC_sda, a1, vel, rand_int_us(10, 25), D_001DEFE0_sda, (&D_001DEFE0_sda)[1], 0, 0);
        }
        for (i = 0; i < 4; i++) {
            particle_spawn_sparkle((&D_001DF000_sda)[i], (&D_001DF020_sda)[i], 0.0f, a1, 0xE, (&D_001DEFE0_sda)[i], 2, 1, &D_L01_001D66B0_003CB388, 1);
        }
        for (j = 0; i < 7; j++, i++) {
            particle_spawn_burst((&D_001DF000_sda)[i], (&D_001DF020_sda)[i], a1, 0x14, (&D_001DEFE0_sda)[i], 2, 2, &D_L01_001D66B0_003CB388, 0, (&D_001DF040_sda)[j], 6, 1);
        }
    }
    return obj;
}
/* localdecomp:end func_L01_003CB388 */
