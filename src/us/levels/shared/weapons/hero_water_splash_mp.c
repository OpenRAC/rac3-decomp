#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00645780 */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0xA0];
    f32 x;
    f32 y;
    u8 padA8[0x2C0 - 0xA8];
    f32 z;
} Obj_L39_00645780;

typedef union {
    s128 q;
    f32 f[4];
} Vec_L39_00645780;

extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_00645780(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void particle_spawn_falling_us(f32 *, f32 *, s32, s32);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern void func_L39_005CA760(void *, f32 *, s32, f32, f32);

/* Spawns a burst of effects at an object: optionally a ring (fx_ring_spawn_level), n1 jittered
 * particles around it and n2 rising particles with random angle, speed and life. */
void hero_water_splash_mp_us(Obj_L39_00645780 *obj, s32 n1, s32 n2, s32 flag) {
    Vec_L39_00645780 v;
    f32 p2[4];
    s32 i;
    s32 j;

    if (flag) {
        v.q = *(s128 *)&obj->x;
        v.f[2] = obj->z;
        fx_ring_spawn_level(&v, 3, 2.25f, 1.025f);
    }
    for (i = 0; i < n1; i++) {
        v.f[0] = obj->x + rand_range_mp_us(-0.3f, 0.3f);
        v.f[1] = obj->y + rand_range_mp_us(-0.3f, 0.3f);
        v.f[2] = obj->z;
        func_L39_005CA760(&v, &obj->z, -1, rand_range_mp_us(0.3f, 0.6f), 5250.0f);
    }
    for (j = 0; j < n2; j++) {
        f32 angle = func_L39_005B25C8_00645780();
        f32 r = rand_range_mp_us(0.0f, 0.0500000045f);
        s32 k;
        s32 life;

        v.f[0] = func_00388960(angle) * r;
        v.f[1] = func_00388978(angle) * r;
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
