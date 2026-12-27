#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00346470 */
extern f32 hero_position[];
extern s32 moby_turn_to_side(struct Moby *, f32, f32, f32, s32, f32, f32, f32, f32);

/* Turns a moby's yaw towards a or b, whichever faces the hero's side along x; returns 1 once it
   is within tolerance f. */
void vidcomic_turn_to_hero(struct Moby *moby, s32 turn_speed, f32 yaw_left, f32 yaw_right, f32 c, f32 d, f32 e, f32 tolerance) {
    moby_turn_to_side(moby, hero_position[0], yaw_left, yaw_right, turn_speed, c, d, e, tolerance);
}
/* localdecomp:end func_L31_00346470 */

/* localdecomp:start func_L31_003464C0 */
#include "vu0.h"

extern f32 angle_sub(f32, f32);
extern f32 angle_approach(u8 *, f32, s32, f32, f32, f32, s32);

/*
 * Turns a moby's yaw towards C when it is left of x = A, else towards B, with the given turn
 * limits; returns 1 once it is within G of that yaw, else 0.
 */
s32 moby_turn_to_side(struct Moby *moby, f32 target_x, f32 B, f32 C, s32 turn_speed, f32 D, f32 E, f32 F, f32 tolerance) {
    f32 yaw;
    s32 direction;
    f32 diff;

    if (moby->position.x < target_x) {
        yaw = C;
        direction = 1;
    } else {
        yaw = B;
        direction = -1;
    }
    diff = angle_sub(moby->rotation.z, yaw);
    if (tolerance < fabs_asm(diff)) {
        angle_approach(&moby->rotation.z, yaw, turn_speed, E, F, D, direction);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L31_003464C0 */
