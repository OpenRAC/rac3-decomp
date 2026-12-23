#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "vu0.h"

/* localdecomp:start func_L01_0045C2A0 */
extern u8 *moby_get_walker(u8 *);
extern f32 fast_atan2(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void walker_turn_towards(void *, f32);
extern void walker_move_by(u8 *, void *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void walker_step_in_place_yaw(void *, f32);

extern s32 frame_counter;

/* Runs a walker's jump against its animation: between the two outer frames it moves and falls,
   and sets the animation speed so the middle frame meets the apex and the last one the landing.
   Returns 1 and stops it once the animation's end bit is set. */
s32 walker_jump_step(u8 *moby, f32 takeoff_frame, f32 apex_frame, f32 land_frame) {
    u8 *walker;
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
    heading = fast_atan2(*(f32 *)(walker + 0xA0), *(f32 *)(walker + 0xA4));
    frame = moby_anim_frame_number(moby);
    if (moby[0x42] == moby[0x43] && takeoff_frame <= frame && frame <= land_frame) {
        if (!(*(s32 *)(walker + 0x38) & 0x10)) {
            walker_turn_towards(moby, heading);
        }
        *(f32 *)(walker + 0xA8) = *(f32 *)(walker + 0xA8) - *(f32 *)(walker + 0x2C);
        walker_move_by(moby, walker + 0xA0);
        if (0.0f < *(f32 *)(walker + 0xA8)) {
            *(f32 *)(moby + 0x48) = (apex_frame - frame) * 2.0f / (*(f32 *)(walker + 0xA8) / *(f32 *)(walker + 0x2C));
        } else if (*(f32 *)(moby + 0x18) > *(f32 *)(walker + 0x90)) {
            root_count = quadratic_solve(&roots[0], &roots[1], *(f32 *)(walker + 0x2C) * -0.5f,
                                  *(f32 *)(walker + 0xA8) - *(f32 *)(walker + 0x2C) * -0.5f,
                                  *(f32 *)(moby + 0x18) - *(f32 *)(walker + 0x90));
            fall_frames = 500.0f;
            if (root_count > 0) {
                root = roots[0];
                if (0.0f < root && root < 60.0f) {
                    fall_frames = root;
                }
            }
            *(f32 *)(moby + 0x48) = (land_frame - frame) * 2.0f / fall_frames;
        } else {
            *(f32 *)(moby + 0x18) = *(f32 *)(walker + 0x90);
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        if (*(f32 *)(moby + 0x48) > 5.0f) {
            *(f32 *)(moby + 0x48) = 5.0f;
        } else if (*(f32 *)(moby + 0x48) < 0.0f) {
            *(f32 *)(moby + 0x48) = 0.0f;
        }
    } else if (takeoff_frame <= 0.0f || takeoff_frame < frame) {
        walker_step_in_place_yaw(moby, heading);
        *(f32 *)(moby + 0x48) = 1.0f;
    }
    *(s32 *)(walker + 0xBC) = frame_counter;
    if (moby[0x60] & 2) {
        qzero(walker + 0xA0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045C2A0 */
