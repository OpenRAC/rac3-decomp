#include "common.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"

/* localdecomp:start func_L05_00355698 */
typedef struct {
    u8 pad0[0x10];
    f32 position[4];
    u8 pad20[0x31 - 0x20];
    u8 b31;
    u8 pad32[0x6F - 0x32];
    u8 b6F;
} GroundProbedMoby;

extern f32 camera_position[];
extern f32 vec_distance_squared(f32 *a0, f32 *a1);
extern void moby_ground_probe(GroundProbedMoby *a0);

/* When the moby is drawn and within 24 units of the point at `camera_position` (probably the
   camera), probes the ground under it and sets byte +0x6F to 22. */
void probe_ground_when_near(GroundProbedMoby *moby) {
    if (moby->b31 != 0) {
        if (vec_distance_squared(camera_position, moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->b6F = 22;
        }
    }
}
/* localdecomp:end func_L05_00355698 */
