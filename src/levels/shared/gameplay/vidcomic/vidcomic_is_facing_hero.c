#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00346798 */

extern f32 hero_position[];
extern f32 angle_sub(f32 a, f32 b);

/* Returns 1 if the moby's yaw is within c of the direction towards the hero's side along x (b
   when the hero is to its right, else a). */
s32 vidcomic_is_facing_hero(struct Moby *moby, f32 yaw_left, f32 yaw_right, f32 tolerance) {
    f32 yaw = yaw_left;
    if (moby->position.x < hero_position[0]) {
        yaw = yaw_right;
    }
    if (tolerance < __builtin_fabsf(angle_sub(moby->rotation.z, yaw))) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L31_00346798 */

/* localdecomp:start func_L31_00346800 */
#include "vu0.h"

extern s32 vidcomic_cast_and_push(void *, void *, vu0_v4 *, s32, f32, f32);

/* Casts straight down from height f above the position and snaps it onto the ground found;
   returns 1 if the ray hit. */
s32 vidcomic_snap_to_ground(struct Moby *moby, void *pos, s32 force, f32 height) {
    vu0_v4 down;

    qzero(&down);
    down.z = -1.0f;
    return vidcomic_cast_and_push(moby, pos, &down, force, height, height);
}
/* localdecomp:end func_L31_00346800 */
