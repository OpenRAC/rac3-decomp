#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_004512F8 */
extern u8 *cuboids[];
extern void pose_lerp(u8 *a0, u8 *a1, s32 a2, s32 a3, u8 *t0, u8 *t1);
/* Places a moby part of the way from a start pose to a cuboid's position and rotation. The
   fraction is passed through in a float register; a cuboid index of -1 does nothing. */
void moby_lerp_to_cuboid(struct Moby *moby, s32 from_position, s32 from_angles, s32 cuboid) {
    if (cuboid != -1) {
        u8 *cuboid_data = cuboids[0] + (cuboid << 7);
        pose_lerp(&moby->position, &moby->rotation, from_position, from_angles, cuboid_data + 48, cuboid_data + 112);
    }
}
/* localdecomp:end func_L05_004512F8 */
