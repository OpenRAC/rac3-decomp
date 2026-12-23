#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_003B86E8 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback for the enemy shot: a trail beam one unit back along its velocity and a
   billboard at its head. */
void drone_shot_draw(u8 *moby) {
    u128_t ends[2];
    ends[0] = *(u128_t *)(moby + 0x10);
    vec_set_length(&ends[1], *(u8 **)(moby + 0x68) + 0x10, 1.0f);
    vec_sub_ab(&ends[1], &ends[0], &ends[1]);
    fx_beam(&ends[0], &ends[1], 0xE, 1, 0x80007080, 0x80007080, 0x4080, 0x4080, 0.1f, 1.0f, 0.0f);
    fx_billboard(&ends[0], 6, 0xFF008080, 1, 0.2f, 0.0f, 0.0f);
}
/* localdecomp:end func_L19_003B86E8 */
