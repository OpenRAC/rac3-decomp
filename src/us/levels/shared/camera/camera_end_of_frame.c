#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
extern f32 func_L01_003F13A8_003E4008(f32 *, f32, f32, f32, f32, f32);
#include "vu0.h"
#include "structs/camera_types.h"
#include "structs/hero.h"

/* localdecomp:start func_U_L01_003E4008 */
__asm__(".extern D_L01_001DF6A4, 4");
__asm__(".extern D_L01_001DF6A8, 4");
__asm__(".extern D_L01_001DF6AC, 4");
__asm__(".extern D_L01_001DF6B0, 4");
extern f32 camera_look_spring_h_gain_us;
extern f32 D_L01_001DF6A8;
extern f32 camera_look_spring_damping_us;
extern s32 camera_look_blend_frames_us;
extern f32 camera_stick_turn_speeds[2];
extern s32 camera_sweep_coll_masks_us[2];      /* one per player: 8 bytes, so its address is one `la` */
extern void approach_eased_us(f32 *, f32 *, f32, f32, f32, f32);
extern void camera_look_springs_h(s32, f32, f32);

extern u8 D_L01_001E5150[];

/*
 * struct HeroJointSpring the distance (gain 0.003, damping 0.2), height and look height to their targets and
 * resets the per-frame overrides. The fields are struct members on purpose: a member store cannot
 * alias a scalar global, which is what lets retail load the look-spring defaults ahead of the
 * stores around them. Ps2EeAs only uses $gp for these if it knows they are small before the use.
 */
void camera_end_of_frame_us(Update *update) {
    Stick *stick = &update->follow->stick;
    FollowCameraData *follow;
    FollowCameraArm *springs;
    Look *look;
    FollowCameraData *rest;
    Look *rest_look;
    FollowCameraArm *rest_springs;
    FollowCameraLookUp *view;
    Steer *steer;
    Approach *approach;

    /* the virtual stick */
    stick->unk_14 = camera_stick_turn_speeds[update->player];
    stick->max_speed = 0.0f;
    stick->unk_20 = 0.0f;
    stick->unk_10 = 0;
    stick->unk_24 = 0.0f;

    follow = update->follow;
    springs = &follow->springs;
    look = &follow->look;
    /* the follow camera at rest gives the targets nothing set this frame */
    rest = ((CameraAim2SpringSlot *)(D_L01_001E5150 + update->player * 0xB0))->follow;
    rest_springs = &rest->springs;
    rest_look = &rest->look;
    /* the distance: towards this frame's target if one was set, else the resting one */
    if (springs->distance_set != 0) {
        springs->distance = func_L01_003F13A8_003E4008(&follow->springs.distance_velocity, springs->distance,
            springs->distance_target, springs->distance_gain, 0.2f, stick->max_speed);
    } else {
        springs->distance = func_L01_003F13A8_003E4008(&follow->springs.distance_velocity, springs->distance,
            rest_springs->distance, springs->distance_gain, 0.2f, stick->max_speed);
    }
    /* the height */
    if (springs->height_set != 0) {
        springs->height = func_L01_003F13A8_003E4008(&springs->height_velocity, springs->height,
            springs->height_target, springs->height_gain, 0.2f, 0.0f);
    } else {
        springs->height = func_L01_003F13A8_003E4008(&springs->height_velocity, springs->height,
            rest_springs->height, springs->height_gain, 0.2f, 0.0f);
    }
    /* the look height */
    if (look->height_set != 0) {
        look->height = func_L01_003F13A8_003E4008(&look->height_velocity, look->height,
            look->height_target, look->height_gain, 0.2f, 0.0f);
    } else {
        look->height = func_L01_003F13A8_003E4008(&look->height_velocity, look->height,
            rest_look->height, look->height_gain, 0.2f, 0.0f);
    }
    springs->distance_set = 0;
    springs->height_set = 0;
    springs->distance_target = 0.0f;
    springs->height_target = 0.0f;
    springs->rest_distance = rest_springs->distance;
    look->height_set = 0;
    look->height_target = 0.0f;

    update->follow->unk_10 = 1;
    view = &update->follow->view;
    /* the look-up's spring */
    view->gain = 0.005f;
    view->damping = 0.2f;
    view->unk_02 = 0;
    if (view->target != 0.0f) {
        approach_eased_us(&view->value, &view->velocity, view->target, view->accel, view->decel, 1.0f);
    } else if (view->value != 0.0f) {
        approach_eased_us(&view->value, &view->velocity, 0.0f, view->accel, view->decel, 1.0f);
    }
    view->target = 0.0f;

    /* the look point's springs back to their defaults */
    camera_look_springs_h(update->player, camera_look_spring_h_gain_us, camera_look_spring_damping_us);
    look->spring_gain = D_L01_001DF6A8;
    look->spring_damping = camera_look_spring_damping_us;
    look->unk_F9 = 0;
    look->spring_frames = (camera_look_blend_frames_us);

    steer = &update->follow->steer;
    steer->unk_44 = 0.1f;
    steer->unk_3C = 1.0f;
    steer->unk_40 = 8.0f;
    steer->unk_48 = camera_sweep_coll_masks_us[update->player];
    steer->unk_4E = 0;
    /* the approach's far distance, and its per-frame switch */
    approach = &update->follow->approach;
    approach->far_distance = 6.0f;
    approach->unk_06 = 0;
}
/* localdecomp:end func_U_L01_003E4008 */
