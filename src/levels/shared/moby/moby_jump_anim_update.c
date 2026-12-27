#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_00349630 */
#include "vu0.h"

extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 moby_anim_frame_position(struct Moby *);
extern s32 vidcomic_cast_and_push(void *, void *, vu0_v4 *, s32, f32, f32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 moby_jump_anim_speed_step;
__asm__(".extern D_L32_001DD000, 4");

/* Sets the animation speed of a jumping moby so the sequence keeps step with the jump: before
   frame lo it aims to reach lo by the time vertical speed f1 runs out under gravity f2; after
   that it stops at hi until the ground is near, timing the rest to the predicted fall. Sets
   speed 1 when the probe below finds ground. Returns 1 if pos is outside the world bounds, else
   0. */
s32 moby_jump_anim_update(struct Moby *moby, f32 *pos, f32 probe_length, f32 z_speed, f32 gravity, f32 rise_frame, f32 hold_frame, f32 fall_gravity, f32 probe_height) {
    vu0_v4 probe_dir;
    f32 hit_time, other_time;
    f32 accel;
    f32 ground_z;
    f32 frame;
    f32 anim_speed;
    f32 ticks_to_apex;
    f32 height;
    f32 rise_left;
    f32 land_left;
    f32 ticks_left;
    s32 roots;

    ground_z = raycast_down_height_front(pos, 0, 0, 0.5f);
    frame = moby_anim_frame_position(moby);
    ticks_to_apex = fabs_asm(z_speed / gravity);
    accel = gravity;
    if (fabs_asm(fall_gravity) > 0.0f && z_speed < 0.0f) {
        accel = fall_gravity;
    }
    height = probe_length;
    if (probe_height >= 0.0f) {
        height = probe_height;
    }
    if (pos[0] < 2.0f || pos[0] > 1021.0f || pos[1] < 2.0f || pos[1] > 1021.0f || pos[2] < 2.0f ||
        pos[2] > 1021.0f) {
        return 1;
    }
    if (frame < rise_frame && ticks_to_apex > 2.0f) {
        rise_left = rise_frame - frame;
        rise_left = rise_left + rise_left;
        anim_speed = rise_left / ticks_to_apex;
        if (anim_speed > 0.0f) {
            approach_float(&moby->anim_speed, anim_speed, moby_jump_anim_speed_step);
        }
    } else if (frame > rise_frame) {
        qzero(&probe_dir);
        probe_dir.z = accel;
        if (vidcomic_cast_and_push(moby, pos, &probe_dir, 0, probe_length, height)) {
            moby->anim_speed = 1.0f;
        } else if (frame > hold_frame) {
            moby->anim_speed = 0.0f;
        } else {
            roots = quadratic_solve(&hit_time, &other_time, accel * 0.5f, z_speed, pos[2] - ground_z);
            ticks_left = 60.0f;
            if (roots > 0 && hit_time > 0.0f && hit_time < 60.0f) {
                ticks_left = hit_time;
            }
            if (ticks_left < 0.0001f) {
                ticks_left = 0.0001f;
            }
            land_left = hold_frame - frame;
            land_left = land_left + land_left;
            anim_speed = land_left / ticks_left;
            if (anim_speed > 2.0f) {
                anim_speed = 2.0f;
            } else if (anim_speed < 0.0f) {
                anim_speed = 0.0f;
            }
            approach_float(&moby->anim_speed, anim_speed, moby_jump_anim_speed_step);
        }
    }
    return 0;
}
/* localdecomp:end func_L32_00349630 */
