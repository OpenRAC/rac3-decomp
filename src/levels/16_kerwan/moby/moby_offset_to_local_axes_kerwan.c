#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003D6BA0 */
#include "vu0.h"
extern f32 moby_local_offset_max_length_kerwan;
extern f32 moby_local_offset_left_scale_kerwan;
extern f32 moby_local_offset_forward_scale_kerwan;
__asm__(".extern D_L16_001DEC98, 4");
__asm__(".extern D_L16_001DEC9C, 4");
__asm__(".extern D_L16_001DECA0, 4");
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/*
 * Takes the offset from a point to the moby, capped in length, and writes its scaled components
 * along the moby's left and forward axes.
 */
void moby_offset_to_local_axes_kerwan(struct Moby *moby, s32 unused, vu0_v4 *point, f32 *out_left, f32 *out_forward) {
    vu0_v4 p = *point;
    vu0_v4 offset;
    vec_sub_ab(&offset, &moby->position, &p);
    if (moby_local_offset_max_length_kerwan < vec_length(&offset)) {
        vec_set_length(&offset, &offset, moby_local_offset_max_length_kerwan);
    }
    *out_left = vec3_dot(&offset, &moby->matrix[1]) * moby_local_offset_left_scale_kerwan;
    *out_forward = vec3_dot(&offset, moby->matrix) * moby_local_offset_forward_scale_kerwan;
}
/* localdecomp:end func_L16_003D6BA0 */
