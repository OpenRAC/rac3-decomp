#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

#include "vu0.h"

/* localdecomp:start func_L08_0039D270 */
#include "vu0.h"
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

/* While visible, randomly leaves small and larger gas cloud puffs at the moby's position, at 0.7
   of the large enemy's size. */
void splitter_medium_trail_us(u8 *a0) {
    vu0_v4 v;
    f32 ang;
    f32 r;
    f32 c;
    f32 d;
    s32 n;
    f32 scale;

    if (a0[0x31] == 0) {
        return;
    }
    scale = 0.7f;
    if (rand_below_us(14) == 0) {
        ang = rand_angle_us();
        r = rand_range_us(0.0f, 0.1f);
        c = rand_range_us(0.0f, 1.0f) * scale;
        d = rand_range_us(1.0f, 2.0f) * scale;
        n = rand_range_us(180.0f, 240.0f);
        v.x = fast_cos_us(ang) * r;
        v.y = fast_sin_us(ang) * r;
        v.z = 0.0f;
        vec_add_ba(&v, &v, a0 + 0x10);
        particle_spawn_gas_cloud(c, d, &v, 0x40005840, 0x5840, n);
    }
    if (rand_below_us(4) == 0) {
        ang = rand_angle_us();
        r = rand_range_us(0.0f, 0.1f);
        c = rand_range_us(0.0f, 3.5f) * scale;
        d = rand_range_us(3.5f, 4.5f) * scale;
        n = rand_range_us(180.0f, 240.0f);
        v.x = fast_cos_us(ang) * r;
        v.y = fast_sin_us(ang) * r;
        v.z = 0.0f;
        vec_add_ba(&v, &v, a0 + 0x10);
        particle_spawn_gas_cloud(c, d, &v, 0x30005840, 0x7040, n);
    }
}
/* localdecomp:end func_L08_0039D270 */
