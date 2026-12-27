#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
extern void phoenix_station_ring_particles_us(u8 *m);


/* localdecomp:start func_L03_003C6A80 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_spin(void *, void *, f32, s32, s32, s32);
extern s32 level_frame_count_us;

/* Emits rising particles from a ring of radius 1.05 around the moby, filling a quarter of its 16
   points each frame. */
void phoenix_station_ring_particles_us(u8 *m) {
    s32 i;
    f32 a;
    f32 t;
    s32 n;
    vu0_v4 p;
    vu0_v4 v;

    for (i = 0; i < 16; i++) {
        a = 0.0f;
        if ((level_frame_count_us & 3) != (i & 3)) {
            continue;
        }
        a = angle_add_us(a, (f32)i * 6.2831855f * 0.0625f);
        p.x = fast_cos_us(a) * 1.05f;
        p.y = fast_sin_us(a) * 1.05f;
        *(s32 *)&p.z = 0;
        vec_add_ab(&p, m + 0x10, &p);
        rand_direction_us(&v, 0.00333333365f, 0.00666666729f);
        v.z += rand_range_us(0.0216666665f, 0.0266666692f);
        t = rand_range_us(0.1f, 0.25f);
        n = (rand_int_us(15, 30));
        particle_spawn_spin(&p, &v, t, n, rand_int_us(-8, 8), 0x60FFFFFF);
    }
}
/* localdecomp:end func_L03_003C6A80 */
