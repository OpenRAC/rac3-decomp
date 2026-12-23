#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_00434290 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00434290;
typedef struct { V4_00434290 v[2]; } KerwanExhaustPoints;
typedef struct {
    s16 life;
    s16 life2;
    f32 w;
    f32 h;
    f32 spin;
    f32 spread;
    s32 c0;
    s32 c1;
    s32 n;
} KerwanExhaustParams;
extern const KerwanExhaustPoints D_001D6C20;
extern void vec_jitter(f32 *v, f32 r);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Puffs a spinning sprite from each of two fixed points with a little random velocity and life. */
void kerwan_cinematic_exhaust(void) {
    V4_00434290 point;
    V4_00434290 velocity;
    KerwanExhaustParams params;
    KerwanExhaustPoints points;
    s32 i;

    params.c0 = 0x23802020;
    params.c1 = 0x202020;
    params.life = 0x78;
    params.life2 = 0x5A;
    params.n = 5;
    params.w = 0.6f;
    params.spin = 0.004f;
    params.spread = 0.002f;
    points = D_001D6C20;
    params.h = 0.0f;
    for (i = 0; i < 2; i++) {
        point = points.v[i];
        vec_jitter(&point.x, 0.15f);
        velocity.x = rand_range(-params.spread, params.spread);
        velocity.y = rand_range(-params.spread, params.spread);
        velocity.z = rand_range(params.spin, params.spin + params.spin);
        particle_spawn_spinning_sprite(&point, &velocity, rand_int(params.life2, params.life), 0, params.c0, params.c1,
                          (s32)(params.w * 210000.0f), (s32)(params.h * 210000.0f), 0.0f, 1);
    }
}
/* localdecomp:end func_L16_00434290 */
