#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003F3F28 */
extern f32 vec_distance_xy(f32 *, f32 *);
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
extern f32 approach_float(f32 *, f32, f32);
extern f32 D_L20_001DF408;
__asm__(".extern D_L20_001DF408, 4");

/* Eases the value D_L20_001DF408 according to the moby's x-y distance from the point
   `final_boss_game_camera` (probably the camera): toward 0 within 1 unit, 0.5 between 1 and 2, and 2
   beyond that. */
void homing_missile_camera_distance_ease(struct Moby *moby) {
    f32 distance = vec_distance_xy(&moby->position.x, final_boss_game_camera);

    if (distance <= 2.0f && 1.0f < distance) {
        approach_float(&D_L20_001DF408, 0.5f, 0.2f);
    } else if (distance <= 1.0f) {
        approach_float(&D_L20_001DF408, 0.0f, 0.2f);
    } else {
        approach_float(&D_L20_001DF408, 2.0f, 0.1f);
    }
}
/* localdecomp:end func_L20_003F3F28 */
