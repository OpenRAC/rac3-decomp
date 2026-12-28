#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_fly_path` in src/levels/shared/enemies/tyhrranoid_hover.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"
extern f32 tyhrranoid_hover_bob_height_us, tyhrranoid_hover_bob_rate_us, D_L13_001DE6EC_003ACFF0;
extern f32 tyhrranoid_hover_bob_height_us;
extern f32 tyhrranoid_hover_bob_rate_us;
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void moby_bank_with_velocity_us(struct Moby *, u8 *, f32);
extern f32 fast_atan2_us(f32, f32);

/* localdecomp:start func_L13_003ACFF0 */
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 walker_turn_towards(void *, f32);
__asm__(".extern D_L13_001DE710, 4");
__asm__(".extern D_L13_001DE70C, 4");

/* Like `tyhrranoid_fly_to_point`, but follows the path with this index. Returns the path
   follower's result. */
s32 tyhrranoid_fly_path_us(struct Moby *obj, s32 path_index) {
    struct TyhrranoidFlyVars *sub = obj->pvar;
    s32 result;
    f32 a;

    obj->position.z -= sub->unk_3B4;
    result = walker_follow_path_by_index(obj, path_index);
    a = angle_add_us(sub->angle, tyhrranoid_hover_bob_rate_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    sub->angle = a;
    sub->unk_3B4 = fast_sin_us(a) * tyhrranoid_hover_bob_height_us;
    obj->position.z += sub->unk_3B4;
    moby_bank_with_velocity_us(obj, &sub->walker.velocity.x, sub->walker.turn_speed);
    walker_turn_towards(obj, fast_atan2_us(sub->target_info.position.x - obj->position.x, sub->target_info.position.y - obj->position.y));
    return result;
}
/* localdecomp:end func_L13_003ACFF0 */
