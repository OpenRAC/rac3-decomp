#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003B1218 */
extern u8 D_L13_001E2140[];
extern f32 vec_distance_squared(void *a, void *b);
extern void moby_ground_probe(void *a);

/* While byte +0x31 is set and the moby is within 32 units of D_L13_001E2140 (probably the
   camera), probes the ground under it and sets byte +0x6F to 30. */
void moby_ground_probe_when_near(struct Moby *moby)
{
    if (moby->in_view != 0) {
        if (vec_distance_squared(D_L13_001E2140, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 30;
        }
    }
}
/* localdecomp:end func_L13_003B1218 */
