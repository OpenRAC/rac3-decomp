#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `scene_moby_burst_spawn`. Constants changed from PAL to NTSC-U: 0.03 -> 0.025;
 * 0.01 -> 0.00833333.
 */
#include "vu0.h"

/* localdecomp:start func_L08_00403E80 */
typedef struct {
    /* 0x000 */ u8 pad0[0x1A0];
    /* 0x1A0 */ u8 *mobys[1];
} SceneMobyList;
extern SceneMobyList D_L08_001E6080_00403E80;
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_jitter_us(void *, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_shapes_spark_burst_us(void *, s32, s32, s32, f32, f32, f32);

/* Burst effect on entry idx of the moby table at `aquatos_playing_scene`: two clouds of rising
   drift particles around its position plus an offset, then sparks all over its body in
   burst_color. */
void scene_moby_burst_spawn_us(s32 idx, vu0_v4 *pos, s32 n1, s32 n2, s32 p4, s32 p5, s32 p6, s32 p7, f32 sz1, f32 sz2, s32 extra) {
    u8 *e;
    vu0_v4 base;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    s32 i;

    base = *pos;
    v30 = *pos;
    e = D_L08_001E6080_00403E80.mobys[idx];
    vec_add_ab(&v30, e + 0x10, &v30);
    if (n1 > 0) {
        vu0_v4 *q10 = &v10;
        vu0_v4 *q20 = &v20;
        i = n1;
        do {
            v10 = v30;
            vec_jitter_us(q10, 1.0f);
            qzero(&v20);
            v20.z = rand_range_us(0.0f, 0.0250000022f);
            particle_spawn_drift(q10, q20, p6, sz1 * rand_range_us(0.2f, 0.5f), p4, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
            i--;
        } while (i != 0);
    }
    if (n2 > 0) {
        vu0_v4 *q10 = &v10;
        vu0_v4 *q20 = &v20;
        i = n2;
        do {
            v10 = v30;
            vec_jitter_us(q10, 0.3f);
            qzero(&v20);
            v20.z = rand_range_us(0.0f, 0.00833333377f);
            particle_spawn_drift(q10, q20, p7, sz2 * rand_range_us(1.5f, 2.5f), p5, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
            i--;
        } while (i != 0);
    }
    moby_shapes_spark_burst_us(e, extra, extra, 10, 3.0f, 7.0f, 3.0f);
}
/* localdecomp:end func_L08_00403E80 */
