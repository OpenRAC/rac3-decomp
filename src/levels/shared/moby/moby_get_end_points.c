#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_0030D928 */
#include "vu0.h"

extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 moby_end_point_distance;
__asm__(".extern D_L19_001DC610, 4");

/* Writes two points on either side of the moby along its forward row, at the distance in
   `moby_end_point_distance`. */
void moby_get_end_points(u8 *moby, void *front, void *back) {
    vu0_v4 offset;
    vu0_v4 back_offset;

    vec_set_length(&offset, moby + 0xC0, moby_end_point_distance);
    vec_scale(&back_offset, &offset, -1.0f);
    vec_add_ba(front, &offset, moby + 0x10);
    vec_add_ab(back, &back_offset, moby + 0x10);
}
/* localdecomp:end func_L19_0030D928 */
