#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* localdecomp:start func_L24_0035B1F8 */
f32 vec3_dot(void *, void *);

/* Starts a four-frame turn through the given angle, negated when the moby's +0xE0 axis points
   along the vector in pvars+0x1B0. The per-frame step goes to pvars+0x1AC and the frame count to
   pvars+0x196. */
void start_four_frame_turn(struct Moby *moby, f32 angle) {
    struct HoverEnemyVars *pvars = moby->pvar;
    f32 *axis_vec = (f32 *)pvars->unk_1B0;
    Vec4f axis;
    f32 frames;

    axis.x = axis_vec[0];
    axis.y = axis_vec[1];
    axis.z = axis_vec[2];
    axis.w = 0.0f;
    if (vec3_dot(&moby->matrix[2], &axis) > 0.0f) {
        angle = -angle;
    }
    frames = 4.0f;
    pvars->timer = 4;
    pvars->unk_1AC = angle / frames;
}
/* localdecomp:end func_L24_0035B1F8 */
