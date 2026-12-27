#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00645780 */

typedef struct {
    u8 pad0[0xA0];
    f32 x;
    f32 y;
    u8 padA8[0x2C0 - 0xA8];
    f32 z;
} Obj;


extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_00645780(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_falling_us(f32 *, f32 *, s32, s32);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern void particle_spawn_ripple_mp_us(void *, f32 *, s32, f32, f32);

/* Spawns a burst of effects at an object: optionally a ring (fx_ring_spawn_level), n1 jittered
 * particles around it and n2 rising particles with random angle, speed and life. */
void hero_water_splash_mp_us(Obj *obj, s32 n1, s32 n2, s32 flag) {
    ArcingShotImpactBurstView v;
    f32 p2[4];
    s32 i;
    s32 j;

    if (flag) {
        v.q = *(vu0_q *)&obj->x;
        v.f[2] = obj->z;
        fx_ring_spawn_level(&v, 3, 2.25f, 1.025f);
    }
    for (i = 0; i < n1; i++) {
        v.f[0] = obj->x + rand_range_mp_us(-0.3f, 0.3f);
        v.f[1] = obj->y + rand_range_mp_us(-0.3f, 0.3f);
        v.f[2] = obj->z;
        particle_spawn_ripple_mp_us(&v, &obj->z, -1, rand_range_mp_us(0.3f, 0.6f), 5250.0f);
    }
    for (j = 0; j < n2; j++) {
        f32 angle = func_L39_005B25C8_00645780();
        f32 r = rand_range_mp_us(0.0f, 0.0500000045f);
        s32 k;
        s32 life;

        v.f[0] = fast_cos_us(angle) * r;
        v.f[1] = fast_sin_us(angle) * r;
        v.f[2] = rand_range_mp_us(0.0500000045f, 0.133333340f);
        p2[0] = obj->x + v.f[0] * 8.0f;
        p2[1] = obj->y + v.f[0] * 8.0f;
        p2[2] = obj->z - rand_range_mp_us(0.0f, 0.2f);
        k = rand_below_mp_us(2);
        life = rand_int_mp_us(90, 120);
        particle_spawn_falling_us(p2, v.f, k, life);
    }
}
/* localdecomp:end func_L39_00645780 */
