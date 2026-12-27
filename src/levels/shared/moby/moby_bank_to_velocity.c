#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L02_003A3898 */
extern f32 flying_enemy_max_bank_degrees;
__asm__(".extern D_L02_001DDD18, 4");
extern f32 flying_enemy_turn_bank_scale;
__asm__(".extern D_L02_001DDD1C, 4");
extern f32 flying_enemy_bank_blend_rate;
__asm__(".extern D_L02_001DDD20, 4");
extern f32 vec3_dot(void *, void *);

/*
 * Banks a moby into its sideways motion: moves its x angle toward a lean proportional to the
 * velocity along its left axis, full lean at 0.12 units a frame, after first pushing it against
 * the turn rate.
 */
void moby_bank_to_velocity(struct Moby *moby, void *velocity, f32 turn_rate) {
    f32 max_bank;
    f32 side_ratio;
    f32 target_bank;

    max_bank = flying_enemy_max_bank_degrees * 0.017453292f;
    moby->rotation.x = moby->rotation.x - turn_rate * flying_enemy_turn_bank_scale * flying_enemy_bank_blend_rate;
    side_ratio = vec3_dot(velocity, &moby->matrix[1]) / 0.120000005f;
    if (side_ratio < 1.0f) {
        target_bank = max_bank * (vec3_dot(velocity, &moby->matrix[1]) / 0.120000005f);
    } else {
        target_bank = max_bank;
    }
    moby->rotation.x = moby->rotation.x * (1.0f - flying_enemy_bank_blend_rate) + target_bank * flying_enemy_bank_blend_rate;
}
/* localdecomp:end func_L02_003A3898 */
