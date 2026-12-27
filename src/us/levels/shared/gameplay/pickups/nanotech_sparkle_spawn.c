#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `nanotech_sparkle_spawn`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
#include "vu0.h"

/* localdecomp:start func_L01_00301968 */
extern vu0_v4 D_L01_001E2A40_00301968;
extern vu0_v4 hero_gravity_down_us;
extern f32 nanotech_spark_speed_min_us;
__asm__(".extern D_L01_001DC538, 4");
extern f32 nanotech_spark_speed_max_us;
__asm__(".extern D_L01_001DC53C, 4");
extern s32 nanotech_spark_life_us;
__asm__(".extern D_L01_001DC540, 4");
extern s32 nanotech_spark_color_us;
__asm__(".extern D_L01_001DC544, 4");
extern s32 nanotech_spark_core_color_us;
__asm__(".extern D_L01_001DC548, 4");
extern s32 nanotech_spark_alt_color_us;
__asm__(".extern D_L01_001DC54C, 4");
extern f32 nanotech_spark_size_us;
__asm__(".extern D_L01_001DC550, 4");
extern f32 nanotech_spark_core_size_us;
__asm__(".extern D_L01_001DC554, 4");
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 rand_below_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);

/* Throws two drifting particles from the moby, in a random direction around the line to the
   camera, colored by the holder's variant. */
void nanotech_sparkle_spawn_us(struct Moby *o) {
    vu0_v4 d;
    vu0_v4 v10;
    vu0_v4 v20;
    struct NanotechVars *st;
    s32 color;

    vec_sub_ab(&d, &D_L01_001E2A40_00301968, &o->position);
    st = o->pvar;
    vec_scale_us(&v10, &hero_gravity_down_us, rand_range_us(nanotech_spark_speed_min_us * 0.0166666675f, nanotech_spark_speed_max_us * 0.0166666675f));
    vec_rotate_axis_us(&v20, &v10, &d, rand_angle_us());
    if (st->variant != 0) {
        color = nanotech_spark_alt_color_us;
    } else {
        color = nanotech_spark_color_us;
    }
    particle_spawn_drift(&o->position, &v20, color, nanotech_spark_size_us, nanotech_spark_life_us, rand_below_us(0xFF) & 0xFF, 1, 0x40, 0);
    particle_spawn_drift(&o->position, &v20, nanotech_spark_core_color_us, nanotech_spark_core_size_us, nanotech_spark_life_us, rand_below_us(0xFF) & 0xFF, 1, 0x40, 0);
}
/* localdecomp:end func_L01_00301968 */
