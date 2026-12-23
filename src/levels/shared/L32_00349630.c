#include "common.h"

/* localdecomp:start func_L32_00349630 */
#include "vu0.h"

extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_L32_00348900(u8 *);
extern s32 func_L31_00346838(void *, void *, vu0_v4 *, s32, f32, f32);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 D_L32_001DD000;
__asm__(".extern D_L32_001DD000, 4");

/* Sets the animation speed of a jumping moby so the sequence keeps step with the jump: before
   frame lo it aims to reach lo by the time vertical speed f1 runs out under gravity f2; after
   that it stops at hi until the ground is near, timing the rest to the predicted fall. Sets
   speed 1 when the probe below finds ground. Returns 1 if pos is outside the world bounds, else
   0. */
s32 func_L32_00349630(u8 *moby, f32 *pos, f32 probe_length, f32 z_speed, f32 gravity, f32 rise_frame, f32 hold_frame, f32 fall_gravity, f32 probe_height) {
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

    ground_z = func_003C3D30(pos, 0, 0, 0.5f);
    frame = func_L32_00348900(moby);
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
            func_003C4138((f32 *)(moby + 0x48), anim_speed, D_L32_001DD000);
        }
    } else if (frame > rise_frame) {
        qzero(&probe_dir);
        probe_dir.z = accel;
        if (func_L31_00346838(moby, pos, &probe_dir, 0, probe_length, height)) {
            *(f32 *)(moby + 0x48) = 1.0f;
        } else if (frame > hold_frame) {
            *(f32 *)(moby + 0x48) = 0.0f;
        } else {
            roots = func_L01_004461B8(&hit_time, &other_time, accel * 0.5f, z_speed, pos[2] - ground_z);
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
            func_003C4138((f32 *)(moby + 0x48), anim_speed, D_L32_001DD000);
        }
    }
    return 0;
}
/* localdecomp:end func_L32_00349630 */
