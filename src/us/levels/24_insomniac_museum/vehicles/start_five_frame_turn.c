#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* localdecomp:start func_L24_0035A0C8 */

extern f32 vec3_dot_us(u8 *, Vec4f *);

/* Sets a sideways turn step: stores x / 5, negated when the vector at s+0x1B0 lies on the positive
 * side of the moby's axis, and sets a 5 tick counter. */
void start_five_frame_turn_us(struct Moby *obj, f32 x) {
    struct HoverEnemyVars *s = obj->pvar;
    Vec4f v;
    f32 side;
    f32 *pos = (f32 *)s->unk_1B0;

    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2];
    v.w = 0.0f;
    side = vec3_dot_us(&obj->matrix[2], &v);
    if (0.0f < side) {
        x = -x;
    }
    s->timer = 5;
    s->unk_1AC = x / 5.0f;
}
/* localdecomp:end func_L24_0035A0C8 */
