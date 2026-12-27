#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"


/* declared by functions of L13_003ADA98.c, which this file was cut from */
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void tyhrranoid_start_move_seq2(void *);
extern void tyhrranoid_start_move_seq3(void *);

/* localdecomp:start func_L13_003AEB48 */
extern f32 tyhrranoid_seq2_max_speed;
__asm__(".extern D_L13_001DE678, 4");
extern f32 tyhrranoid_seq2_acceleration;
__asm__(".extern D_L13_001DE67C, 4");
extern f32 tyhrranoid_seq2_deceleration;
__asm__(".extern D_L13_001DE680, 4");
extern void walker_set_speed_params(u8 *, f32, f32, f32);

/* Applies the first set of movement speeds and accelerations to the walker and plays animation
   2. */
void tyhrranoid_start_move_seq2(void *moby_arg) {
    struct Moby *moby = moby_arg;
    walker_set_speed_params((u8 *)moby->pvar + 0x150, tyhrranoid_seq2_max_speed * 0.020000001f, tyhrranoid_seq2_acceleration * 0.00040000002f, tyhrranoid_seq2_deceleration * 0.00040000002f);
    if (moby->cur_seq != 2) {
        moby_anim_blend(moby, 2, 0, 10);
    }
}
/* localdecomp:end func_L13_003AEB48 */

/* localdecomp:start func_L13_003AEBC8 */
extern f32 tyhrranoid_seq3_max_speed;
__asm__(".extern D_L13_001DE684, 4");
extern f32 tyhrranoid_seq3_acceleration;
__asm__(".extern D_L13_001DE688, 4");
extern f32 tyhrranoid_seq3_deceleration;
__asm__(".extern D_L13_001DE68C, 4");

/* Applies the second set of movement speeds and accelerations to the walker and plays animation
   3. */
void tyhrranoid_start_move_seq3(void *moby_arg) {
    struct Moby *moby = moby_arg;
    walker_set_speed_params((u8 *)moby->pvar + 0x150, tyhrranoid_seq3_max_speed * 0.020000001f, tyhrranoid_seq3_acceleration * 0.00040000002f, tyhrranoid_seq3_deceleration * 0.00040000002f);
    if (moby->cur_seq != 3) {
        moby_anim_blend(moby, 3, 0, 8);
    }
}
/* localdecomp:end func_L13_003AEBC8 */

/* localdecomp:start func_L13_003AEC48 */
#include "vu0.h"
extern f32 tyhrranoid_hover_bob_height, tyhrranoid_hover_bob_rate, tyhrranoid_bank_ease;
__asm__(".extern D_L13_001DE6DC, 4");
__asm__(".extern D_L13_001DE6E0, 4");
__asm__(".extern D_L13_001DE6EC, 4");
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* Hovers in place: bobs the moby, stops its movement and turning, and eases its tilt back to
   level. */
void tyhrranoid_hover(struct Moby *moby) {
    struct Moby *moby_floats = moby;
    struct TyhrranoidHoverVars *pvars = moby->pvar;
    f32 keep;

    moby_bob(moby, pvars->unk_3B0, pvars->unk_3B4, tyhrranoid_hover_bob_height, tyhrranoid_hover_bob_rate * 0.017453292f * 0.020000001f, -1.0f);
    qzero(&pvars->walker_velocity);
    keep = 1.0f - tyhrranoid_bank_ease;
    pvars->unk_204 = 0;
    moby_floats->rotation.x *= keep;
    moby_floats->rotation.y *= keep;
}
/* localdecomp:end func_L13_003AEC48 */

/* localdecomp:start func_L13_003AECE0 */
__asm__(".extern D_L13_001DE6DC, 4");
__asm__(".extern D_L13_001DE6E0, 4");
extern f32 tyhrranoid_hover_bob_height;
extern f32 tyhrranoid_hover_bob_rate;
extern s32 walker_step_facing_point(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void moby_bank_with_velocity(struct Moby *, u8 *, f32);
extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/* One frame of flying to a point (passed through in a1): steps the walker without the bob
   offset, reapplies the bob, tilts with the motion and turns towards the target. Returns the
   walker's flags. */
s32 tyhrranoid_fly_to_point(struct Moby *moby) {
    struct TyhrranoidFlyVars *pvars;
    s32 result;
    f32 angle;
    u8 *yaw = &moby->rotation.z;

    pvars = moby->pvar;
    moby->position.z = moby->position.z - pvars->unk_3B4;
    result = walker_step_facing_point(moby);
    angle = angle_add(pvars->angle, tyhrranoid_hover_bob_rate * 0.017453292f * 0.020000001f);
    pvars->angle = angle;
    pvars->unk_3B4 = fast_sin(angle) * tyhrranoid_hover_bob_height;
    moby->position.z = moby->position.z + pvars->unk_3B4;
    moby_bank_with_velocity(moby, &pvars->walker.velocity.x, pvars->walker.turn_speed);
    angle = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
    angle_approach(yaw, &pvars->walker.turn_speed, 0, angle, pvars->walker.turn_accel, pvars->walker.turn_brake, pvars->walker.max_turn_speed);
    return result;
}
/* localdecomp:end func_L13_003AECE0 */

/* localdecomp:start func_L13_003AEDD8 */
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 walker_turn_towards(void *, f32);
__asm__(".extern D_L13_001DE6E0, 4");
__asm__(".extern D_L13_001DE6DC, 4");

/* Like `tyhrranoid_fly_to_point`, but follows the path with this index. Returns the path follower's
   result. */
s32 tyhrranoid_fly_path(struct Moby *moby, s32 path_index) {
    struct TyhrranoidFlyVars *pvars = moby->pvar;
    s32 result;
    f32 angle;

    moby->position.z -= pvars->unk_3B4;
    result = walker_follow_path_by_index(moby, path_index);
    angle = angle_add(pvars->angle, tyhrranoid_hover_bob_rate * 0.017453292f * 0.020000001f);
    pvars->angle = angle;
    pvars->unk_3B4 = fast_sin(angle) * tyhrranoid_hover_bob_height;
    moby->position.z += pvars->unk_3B4;
    moby_bank_with_velocity(moby, &pvars->walker.velocity.x, pvars->walker.turn_speed);
    walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
    return result;
}
/* localdecomp:end func_L13_003AEDD8 */

/* localdecomp:start func_L13_003AEEB0 */
__asm__(".extern D_L13_001DE6E8, 4");
__asm__(".extern D_L13_001DE6EC, 4");
__asm__(".extern D_L13_001DE6E4, 4");
__asm__(".extern D_L13_001DE660, 4");
extern f32 tyhrranoid_bank_turn_gain;
extern f32 tyhrranoid_bank_ease;
extern f32 tyhrranoid_bank_max_angle;
extern f32 tyhrranoid_bank_full_speed;
extern f32 vec3_dot(void *, void *);

/* Tilts a flying moby: roll follows the sideways velocity and the turn rate, pitch follows the
   forward velocity, both eased. */
void moby_bank_with_velocity(struct Moby *moby, u8 *velocity, f32 turn_speed) {
    f32 roll_limit;
    f32 pitch_limit;
    f32 roll_target;
    f32 pitch_target;

    f32 roll = moby->rotation.x;
    roll_limit = -(tyhrranoid_bank_max_angle * 0.017453292f);
    moby->rotation.x = roll - turn_speed * tyhrranoid_bank_turn_gain * tyhrranoid_bank_ease;
    roll_target = (vec3_dot(velocity, &moby->matrix[1]) / (tyhrranoid_bank_full_speed * 0.020000001f) < 1.0f)
            ? roll_limit * (vec3_dot(velocity, &moby->matrix[1]) / (tyhrranoid_bank_full_speed * 0.020000001f))
            : roll_limit;
    pitch_limit = tyhrranoid_bank_max_angle * 0.017453292f;
    moby->rotation.x = moby->rotation.x * (1.0f - tyhrranoid_bank_ease) + roll_target * tyhrranoid_bank_ease;
    pitch_target = (vec3_dot(velocity, moby->matrix) / (tyhrranoid_bank_full_speed * 0.020000001f) < 1.0f)
            ? pitch_limit * (vec3_dot(velocity, moby->matrix) / (tyhrranoid_bank_full_speed * 0.020000001f))
            : pitch_limit;
    moby->rotation.y = moby->rotation.y * (1.0f - tyhrranoid_bank_ease) + pitch_target * tyhrranoid_bank_ease;
}
/* localdecomp:end func_L13_003AEEB0 */
