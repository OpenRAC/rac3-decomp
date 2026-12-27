#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"


/* localdecomp:start func_L24_0042C1C8 */
extern struct CollisionResult collision_result;
extern s32 coll_line(void *a, void *b, s32 c, void *d, s32 e);

/* Probes for ground with a vertical line from a height above the point to a depth below it (not
   below z 0). Returns the line test's result, but 0 if the surface value hit is negative, or,
   when the third argument is set, if a moby was hit. */
s32 func_L24_0042C1C8(void *point, void *skip_moby, s32 reject_mobys, f32 above, f32 below) {
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    s32 hit;
    *(vu0_q *)top = *(vu0_q *)point;
    top[2] += above;
    *(vu0_q *)bottom = *(vu0_q *)point;
    bottom[2] -= below;
    if (bottom[2] < 0.0f)
        bottom[2] = 0.0f;
    hit = coll_line(top, bottom, 0x22, skip_moby, 0);
    if (collision_result.count <= -1)
        hit = 0;
    if (reject_mobys != 0 && collision_result.hit != 0)
        hit = 0;
    return hit;
}
/* localdecomp:end func_L24_0042C1C8 */
