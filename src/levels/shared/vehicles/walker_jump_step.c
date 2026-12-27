#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_0045C2A0 */
extern struct WalkerRecord *moby_get_walker(struct Moby *);
extern f32 fast_atan2(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void walker_turn_towards(void *, f32);
extern void walker_move_by(struct Moby *, void *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void walker_step_in_place_yaw(void *, f32);

extern s32 frame_counter;

/* Runs a walker's jump against its animation: between the two outer frames it moves and falls,
   and sets the animation speed so the middle frame meets the apex and the last one the landing.
   Returns 1 and stops it once the animation's end bit is set. */
s32 walker_jump_step(struct Moby *moby, f32 takeoff_frame, f32 apex_frame, f32 land_frame) {
    struct WalkerRecord *walker;
    f32 heading;
    f32 frame;
    f32 fall_frames;
    f32 root;
    f32 roots[2];
    s32 root_count;

    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 0;
    }
    heading = fast_atan2(walker->velocity.x, walker->velocity.y);
    frame = moby_anim_frame_number(moby);
    if (moby->prev_seq == moby->cur_seq && takeoff_frame <= frame && frame <= land_frame) {
        if (!(walker->flags & 0x10)) {
            walker_turn_towards(moby, heading);
        }
        walker->velocity.z = walker->velocity.z - walker->gravity;
        walker_move_by(moby, &walker->velocity);
        if (0.0f < walker->velocity.z) {
            moby->anim_speed = (apex_frame - frame) * 2.0f / (walker->velocity.z / walker->gravity);
        } else if (moby->position.z > walker->ground_z) {
            root_count = quadratic_solve(&roots[0], &roots[1], walker->gravity * -0.5f,
                                  walker->velocity.z - walker->gravity * -0.5f,
                                  moby->position.z - walker->ground_z);
            fall_frames = 500.0f;
            if (root_count > 0) {
                root = roots[0];
                if (0.0f < root && root < 60.0f) {
                    fall_frames = root;
                }
            }
            moby->anim_speed = (land_frame - frame) * 2.0f / fall_frames;
        } else {
            moby->position.z = walker->ground_z;
            moby->anim_speed = 1.0f;
        }
        if (moby->anim_speed > 5.0f) {
            moby->anim_speed = 5.0f;
        } else if (moby->anim_speed < 0.0f) {
            moby->anim_speed = 0.0f;
        }
    } else if (takeoff_frame <= 0.0f || takeoff_frame < frame) {
        walker_step_in_place_yaw(moby, heading);
        moby->anim_speed = 1.0f;
    }
    walker->last_frame = frame_counter;
    if (moby->anim_flags & 2) {
        qzero(&walker->velocity);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045C2A0 */
