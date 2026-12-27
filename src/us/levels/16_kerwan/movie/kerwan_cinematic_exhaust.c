#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/movie_types.h"

/*
 * NTSC-U version of `kerwan_cinematic_exhaust`. Constants changed from PAL to NTSC-U: 0.004 ->
 * 0.00333333; 0.002 -> 0.00166667.
 */
/* localdecomp:start func_L16_00431280 */
extern const KerwanExhaustPoints D_L16_001D6C20;
extern void vec_jitter_us(f32 *v, f32 r);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Puffs a spinning sprite from each of two fixed points with a little random velocity and life.
   */
void kerwan_cinematic_exhaust_us(void) {
    vu0_v4 v;
    vu0_v4 d;
    KerwanExhaustParams p;
    KerwanExhaustPoints l;
    s32 i;

    p.start_color = 0x23802020;
    p.end_color = 0x202020;
    p.life = 0x78;
    p.life2 = 0x5A;
    p.n = 5;
    p.w = 0.6f;
    p.spin = 0.00333333365f;
    p.spread = 0.00166666682f;
    l = D_L16_001D6C20;
    p.h = 0.0f;
    for (i = 0; i < 2; i++) {
        v = l.v[i];
        vec_jitter_us(&v.x, 0.15f);
        d.x = rand_range_us(-p.spread, p.spread);
        d.y = rand_range_us(-p.spread, p.spread);
        d.z = rand_range_us(p.spin, p.spin + p.spin);
        particle_spawn_spinning_sprite(&v, &d, rand_int_us(p.life2, p.life), 0, p.start_color, p.end_color,
                          (s32)(p.w * 210000.0f), (s32)(p.h * 210000.0f), 0.0f, 1);
    }
}
/* localdecomp:end func_L16_00431280 */
