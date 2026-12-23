#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_0041C430 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct SparkVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) SparkVector;

extern s32 mp_map_id;
__asm__(".extern D_L41_002412DC, 16");
extern s32 fixed_spark_count;
extern f32 fixed_spark_xy_min;
extern f32 fixed_spark_xy_max;
extern f32 fixed_spark_z_min;
extern f32 fixed_spark_z_max;
extern f32 fixed_spark_speed;
extern s32 fixed_spark_life;
extern s32 D_L41_0024779C;
extern s32 D_L41_002477A0;

__asm__(".extern D_L41_002477A4, 4");
__asm__(".extern D_L41_002477AC, 4");
__asm__(".extern D_L41_002477B0, 4");
__asm__(".extern D_L41_002477B4, 4");
__asm__(".extern D_L41_002477B8, 4");
__asm__(".extern D_L41_002477A8, 4");
__asm__(".extern D_L41_00247798, 4");
__asm__(".extern D_L41_0024779C, 4");
__asm__(".extern D_L41_002477A0, 4");

extern f32 rand_range_mp(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void *func_L39_005C5FC8(void *, void *, s32, s32, s32, s32, s32, s32);

/* spark_burst_emit_fixed: Like spark_burst_emit but with the map's own constants (`fixed_spark_life` to `fixed_spark_z_max`) and no thinning for many players: emits sparks in the map's colour pair; on map 0x2D every other one is skipped.
 * @param o the moby.
 */
void spark_burst_emit_fixed(void *moby) {
    SparkVector v;
    SparkVector raw;
    s32 flag;
    s32 colour_a;
    s32 colour_b;
    s32 i;

    flag = 0;
    if (mp_map_id == 0x2D) {
        colour_a = 0x7FE9D09F;
        colour_b = 0x00E9D09F;
        flag = 1;
    } else {
        colour_a = 0x7F325C66;
        colour_b = 0x004C6C74;
    }
    for (i = 0; i < fixed_spark_count; i++) {
        if (flag != 0 && (i & 1) == 0) {
            continue;
        }
        *(u128_t *)&raw = 0;
        raw.x = rand_range_mp(fixed_spark_xy_min, fixed_spark_xy_max);
        raw.y = rand_range_mp(fixed_spark_xy_min, fixed_spark_xy_max);
        raw.z = rand_range_mp(fixed_spark_z_min, fixed_spark_z_max);
        *(u128_t *)&v = *(u128_t *)&raw;
        vec_set_length(&v, &v, fixed_spark_speed * 0.020000001f);
        func_L39_005C5FC8(moby, &v, colour_a, colour_b, fixed_spark_life, D_L41_0024779C, D_L41_002477A0, 0);
    }
}
/* localdecomp:end func_L41_0041C430 */
