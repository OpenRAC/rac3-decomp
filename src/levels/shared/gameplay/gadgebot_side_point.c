#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00349A18 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00349A18;
typedef struct { V4_00349A18 r[4]; } M4_00349A18;

extern f32 gadgebot_side_distance_class_e87;
__asm__(".extern D_L19_001DD440, 4");
extern f32 gadgebot_side_distance;

extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_to_moby_space(void *, void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Writes to out a point along the moby's local x axis, on the side (ahead or behind) where
   target lies. The distance is one tuned value for class 0xE87 and another for other classes. */
void gadgebot_side_point(u8 *moby, void *target, void *out) {
    V4_00349A18 local_offset;
    M4_00349A18 rotation;
    M4_00349A18 inverse;
    f32 distance;

    matrix_from_angles(&rotation, moby + 0xF0);
    matrix_transpose_rotation(&inverse, &rotation);
    vec_sub_ab(&local_offset, target, moby + 0x10);
    vec_to_moby_space(moby, &local_offset, &local_offset, 0);
    if (*(s16 *)(moby + 0xAA) == 0xE87) {
        distance = gadgebot_side_distance_class_e87;
    } else {
        distance = gadgebot_side_distance;
    }
    if (local_offset.x < 0.0f) {
        distance = -distance;
    }
    vec_set_length(out, &rotation, distance);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L19_00349A18 */
