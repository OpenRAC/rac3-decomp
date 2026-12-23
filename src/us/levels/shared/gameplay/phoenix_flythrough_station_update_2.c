#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_003C8918 (src/levels/shared/L03_003C81D0.c). */
#include "common.h"
#include "vu0.h"
extern void phoenix_station_ring_particles_us(u8 *m);


/* localdecomp:start func_L03_003C6A80 */
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_0037E2F0(void *, f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_spin(void *, void *, f32, s32, s32, s32);
extern s32 level_frame_count_us;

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
        a = func_00389380(a, (f32)i * 6.2831855f * 0.0625f);
        p.x = func_00388960(a) * 1.05f;
        p.y = func_00388978(a) * 1.05f;
        *(s32 *)&p.z = 0;
        vec_add_ab(&p, m + 0x10, &p);
        func_0037E2F0(&v, 0.00333333365f, 0.00666666729f);
        v.z += func_0037E250(0.0216666665f, 0.0266666692f);
        t = func_0037E250(0.1f, 0.25f);
        n = (func_0037E208(15, 30));
        particle_spawn_spin(&p, &v, t, n, func_0037E208(-8, 8), 0x60FFFFFF);
    }
}
/* localdecomp:end func_L03_003C6A80 */
