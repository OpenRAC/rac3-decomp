#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_0041B858 */
#include "vu0.h"
__asm__(".extern D_L41_00247748, 4");
extern s32 destructible_spark_count;
__asm__(".extern D_L41_0024774C, 4");
extern f32 destructible_spark_smoke_size_min;
__asm__(".extern D_L41_00247750, 4");
extern f32 destructible_spark_smoke_size_max;
__asm__(".extern D_L41_00247754, 4");
extern f32 destructible_spark_smoke_speed_min;
__asm__(".extern D_L41_00247758, 4");
extern f32 destructible_spark_smoke_speed_max;
__asm__(".extern D_L41_0024775C, 4");
extern f32 destructible_spark_smoke_rise_min;
__asm__(".extern D_L41_00247760, 4");
extern f32 destructible_spark_smoke_rise_max;
__asm__(".extern D_L41_00247764, 4");
extern f32 destructible_spark_up_offset;
__asm__(".extern D_L41_00247768, 4");
extern f32 destructible_spark_forward_offset;
__asm__(".extern D_L41_0024776C, 4");
extern f32 destructible_spark_forward_spread;
__asm__(".extern D_L41_00247770, 4");
extern f32 destructible_spark_side_spread;
__asm__(".extern D_L41_00247774, 4");
extern f32 destructible_spark_up_spread;
__asm__(".extern D_L41_00242930, 16");
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern s32 sphere_in_view_mp(vu0_v4 *, s32, f32);
extern f32 rand_range_mp(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void smoke_puff_burst(vu0_v4 *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void spark_burst_emit(vu0_v4 *);
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    vu0_v4 mC0;
    vu0_v4 mD0;
    vu0_v4 mE0;
} GeObj;
/* destructible_spark_burst: when the moby is on screen (sphere test 128), throws `destructible_spark_count` sparks (`smoke_puff_burst`, then `spark_burst_emit`) from points scattered round its position along its three axes, for a damaged machine.
 * @param moby the destructible */
void destructible_spark_burst(GeObj *moby) {
    vu0_v4 centre;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 step;
    s32 i;

    centre = moby->pos;
    centre.w = 5.0f;
    if (sphere_in_view_mp(&centre, 0, 128.0f) == -1) {
        return;
    }
    for (i = 0; i < destructible_spark_count; i++) {
        vec_scale(&step, &moby->mC0, destructible_spark_forward_offset + rand_range_mp(-destructible_spark_forward_spread, destructible_spark_forward_spread));
        vec_add_ab(&offset, &step, &zero_vector);
        vec_scale(&step, &moby->mD0, rand_range_mp(-destructible_spark_side_spread, destructible_spark_side_spread));
        vec_add_ba(&offset, &step, &offset);
        vec_scale(&step, &moby->mE0, destructible_spark_up_offset + rand_range_mp(-destructible_spark_up_spread, destructible_spark_up_spread));
        vec_add_ba(&offset, &step, &offset);
        vec_add_ba(&point, &moby->pos, &offset);
        smoke_puff_burst(&point, 3, 16.0f, destructible_spark_smoke_size_min, destructible_spark_smoke_size_max, destructible_spark_smoke_speed_min, destructible_spark_smoke_speed_max,
                          destructible_spark_smoke_rise_min, destructible_spark_smoke_rise_max);
        spark_burst_emit(&point);
    }
}
/* localdecomp:end func_L41_0041B858 */
