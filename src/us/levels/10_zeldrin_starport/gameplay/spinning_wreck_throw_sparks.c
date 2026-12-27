#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `spinning_wreck_throw_sparks`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667; 0.0004 -> 0.000277778; 50 -> 60.
 */
#include "vu0.h"

/* localdecomp:start func_L10_003C5B18 */
__asm__(".extern D_L10_001DE954, 4");
__asm__(".extern D_L10_001DE958, 4");
__asm__(".extern D_L10_001DE95C, 4");
extern f32 spinning_wreck_spark_spread_us;
extern f32 spinning_wreck_spark_speed_us;
extern f32 spinning_wreck_spark_acceleration_us;
extern f32 rand_range_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void rand_direction_us(void *, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);

/* Spawns two glare particles at the moby's position, each with a random direction around a rotated
 * axis and a random speed. */
void spinning_wreck_throw_sparks_us(struct Moby *m) {
    struct SpinningWreckThrowSparksVars *v = m->pvar;
    vu0_v4 a;
    vu0_v4 p;
    vu0_v4 t;
    s32 i;
    f32 f;

    f = rand_range_us(0.7853982f, -0.7853982f);
    vec_rotate_axis_us(&a, v, &m->matrix[1], f);
    p = *(vu0_v4 *)&m->position;
    for (i = 0; i < 2; i++) {
        rand_direction_us(&t, spinning_wreck_spark_spread_us, spinning_wreck_spark_spread_us);
        vec_add_ab(&t, &t, &a);
        vec_scale_us(&t, &t, rand_range_us(spinning_wreck_spark_speed_us * 0.75f, spinning_wreck_spark_speed_us * 1.25f) * 0.0166666675f);
        particle_spawn_glare_us(&p, &t, 0x3C, spinning_wreck_spark_acceleration_us * 0.000277777785f);
    }
}
/* localdecomp:end func_L10_003C5B18 */
