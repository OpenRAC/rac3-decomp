#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_00355698 */

extern f32 camera_position[];
extern f32 vec_distance_squared(f32 *a0, f32 *a1);
extern void moby_ground_probe(struct Moby *a0);

/* When the moby is drawn and within 24 units of the point at `camera_position` (probably the
   camera), probes the ground under it and sets byte +0x6F to 22. */
void probe_ground_when_near(struct Moby *moby) {
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, (u8 *)&moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 22;
        }
    }
}
/* localdecomp:end func_L05_00355698 */
