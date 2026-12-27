#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_U_L08_0039AF00 */
#include "vu0.h"
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x31];
    /* 0x31 */ u8 unk_31;
} SplitterLargeTrailData;


/* While visible, randomly leaves small and larger gas cloud puffs at the moby's position. */
void splitter_large_trail_us(u8 *a0)
{
    vu0_v4 v;
    f32 mid = 1.0f;

    if (((SplitterLargeTrailData *)a0)->unk_31 != 0) {
        if (rand_below_us(0xE) == 0) {
            f32 ang, r, a, b;
            s32 n;

            ang = rand_angle_us();
            r = rand_range_us(0.0f, 0.1f);
            a = rand_range_us(0.0f, mid);
            b = rand_range_us(mid, 2.0f);
            n = rand_range_us(180.0f, 240.0f);
            v.x = fast_cos_us(ang) * r;
            v.y = fast_sin_us(ang) * r;
            v.z = 0.0f;
            vec_add_ba(&v, &v, a0 + 0x10);
            particle_spawn_gas_cloud(a, b, &v, 0x40005840, 0x5840, n);
        }
        if (rand_below_us(4) == 0) {
            f32 ang, r, a, b;
            s32 n;

            ang = rand_angle_us();
            r = rand_range_us(0.0f, 0.1f);
            a = rand_range_us(0.0f, 3.5f);
            b = rand_range_us(3.5f, 4.5f);
            n = rand_range_us(180.0f, 240.0f);
            v.x = fast_cos_us(ang) * r;
            v.y = fast_sin_us(ang) * r;
            v.z = 0.0f;
            vec_add_ba(&v, &v, a0 + 0x10);
            particle_spawn_gas_cloud(a, b, &v, 0x30005840, 0x7040, n);
        }
    }
}
/* localdecomp:end func_U_L08_0039AF00 */
