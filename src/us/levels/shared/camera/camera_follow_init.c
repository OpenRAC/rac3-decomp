#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "version.h"
extern struct CameraTransform camera_transform_us[];
#include "vu0.h"
extern f32 camera_look_spring_h_gain_us;
extern f32 D_L01_001DF6A8;
extern f32 camera_look_spring_damping_us;
extern s32 camera_look_blend_frames_us;
extern f32 camera_stick_turn_speeds[2];
extern s32 camera_sweep_coll_masks_us[2];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"


/* localdecomp:start func_L01_003E52D0 */

extern f32 camera_arm_drag_blends[] __attribute__((section(".sdata")));
extern s32 camera_stick_held_frames_us, camera_stick_use_counted_us;
extern f32 camera_look_spring_h_gain_us, D_L01_001DF6A8, camera_look_spring_damping_us;


__asm__(".extern D_L01_001DF6A4, 4");
__asm__(".extern D_L01_001DF6A8, 4");
__asm__(".extern D_L01_001DF6AC, 4");
__asm__(".extern D_L01_001DF6B0, 4");
__asm__(".extern D_L01_001DF6B4, 4");
__asm__(".extern D_L01_001DF6B8, 4");
/* Sets up the player's follow camera: resets every block of the follow data to its defaults
   (distance 4.64, height 2, look height 1.5), then either adopts the current camera position
   (when the camera was asked for with value 2) or snaps the camera onto the arm. */
void camera_follow_init_us(struct CameraFollowCameraObj *obj) {
    extern void camera_follow_adopt_position(struct CameraFollowCameraObj *);
    extern void camera_follow_reset(struct CameraFollowCameraObj *);
    extern void func_L01_003E4F38_003E52D0(s32, s32);
    extern f32 vec3_dot_us(f32 *, f32 *);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern f32 vec_length_us(f32 *);
    vu0_q projection, delta;
    struct CameraFollowHero *hero;
    struct CameraFollowCamera *entry;
    struct CameraFollowRecord *viewbase;
    struct CameraFollowRecord *steerbase;
    FollowCameraLookPoint *look;
    State_springs *springs;
    FollowCameraControl *control;
    State_view *view;
    FollowCameraStick *stick;
    FollowCameraApproach *approach;
    FollowCameraSweep *steer;

    s32 player = obj->player;
    entry = &camera_transform_us[player];
    hero = entry->unk_150;
    obj->unk_98 = 0;
    look = (FollowCameraLookPoint *)((u8 *)obj->follow + 0x60);
    camera_stick_held_frames_us = 0;
    camera_stick_use_counted_us = 0;
    *(vu0_q *)look = *(vu0_q *)&entry->unk_190;
    look->unk_D0 = 1.5f;
    look->unk_E0 = hero->unk_F0;
    look->unk_E4 = 0;
    look->unk_F8 = 0;
    look->unk_F9 = 0;
    look->unk_F6 = 0;
    look->unk_10C = (camera_look_blend_frames_us);
    look->unk_10E = 0;
    look->unk_E6 = 0;
    look->unk_FC = camera_look_spring_h_gain_us;
    look->unk_100 = camera_look_spring_damping_us;
    look->unk_104 = D_L01_001DF6A8;
    look->unk_108 = camera_look_spring_damping_us;
    look->unk_D4 = 0;
    look->unk_FA = 0;
    look->unk_DC = 0;
    look->unk_D8 = 0.005f;
    look->unk_110 = 0;
    look->unk_114 = 0;
    look->unk_118 = 0;
    look->unk_11C = 0;
    springs = (State_springs *)((u8 *)obj->follow + 0x180);
    springs->unk_2C = 4.639999866485596f;
    springs->unk_30 = 2.0f;
    springs->unk_34 = 0;
    springs->unk_38 = 0;
    springs->unk_28 = 0;
    springs->unk_20 = 0;
    springs->unk_24 = 0;
    springs->unk_3C = 0;
    springs->unk_3E = 0;
    springs->unk_44 = 0;
    springs->unk_50 = 0;
    springs->unk_48 = 0.003000000026077032f;
    springs->unk_54 = 0.003000000026077032f;
    springs->unk_58 = springs->unk_2C;
    control = (obj->follow);
    control->unk_10 = 1;
    control->unk_12 = 0;
    control->unk_14 = 0;
    control->unk_16 = 0;
    camera_arm_drag_blends[player] = BY_VERSION(0.85f, 0.7f, 0.85f);
    viewbase = obj->follow;
    view = (State_view *)&viewbase->unk_20;
    view->unk_00 = 0;
    view->unk_1C = 0.005f;
    view->unk_20 = 0.2f;
    view->unk_10 = 0;
    view->unk_0C = 0;
    view->unk_02 = 0;
    view->unk_14 = 0;
    view->unk_18 = 0;
    view->unk_28 = 0;
    view->unk_2C = 0;
    view->unk_30 = 0;
    view->unk_38 = view->unk_34 = DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    stick = (FollowCameraStick *)((u8 *)obj->follow + 0x1E0);
    stick->unk_00 = 0;
    stick->unk_08 = 0;
    stick->unk_04 = 0;
    stick->unk_0C = 0;
    stick->unk_10 = 0;
    stick->unk_14 = camera_stick_turn_speeds[player];
    stick->unk_18 = DEG_TO_RAD(30.0f);
    stick->unk_1C = 0;
    stick->unk_20 = 0;
    stick->unk_24 = 0;
    approach = (FollowCameraApproach *)((u8 *)obj->follow + 0x260);
    approach->unk_00 = 0;
    approach->unk_10 = 0;
    approach->unk_04 = 0;
    approach->unk_06 = 0;
    approach->unk_08 = springs->unk_2C;
    approach->unk_0C = 6.0f;
    steerbase = obj->follow;
    steer = (FollowCameraSweep *)&steerbase->unk_1A0[112];
    steer->unk_34 = 0x7d0;
    steer->unk_44 = 0.1f;
    steer->unk_3C = 1.0f;
    steer->unk_40 = 8.0f;
    steer->unk_30 = 0;
    steer->unk_3A = 0;
    steer->unk_36 = 0;
    steer->unk_38 = 0;
    steer->unk_48 = camera_sweep_coll_masks_us[player];
    steer->unk_4C = 0;
    steer->unk_4E = 0;
    qzero(&steerbase->unk_220);
    if (obj->unk_7D == 2) {
        camera_follow_adopt_position(obj);
        obj->camera_obj2 = obj->camera_obj;
        if (((CameraFollowCameraUnk54 *)entry->unk_54)->unk_86 == 7 && hero->unk_120 == 0) {
            viewbase->unk_20 = 0;
        } else {
            view->unk_00 = 90;
            view->unk_24 = 0.0111111114f;
        }
    } else {
        camera_follow_reset(obj);
        func_L01_003E4F38_003E52D0(player, 1);
    }
    vec_sub_ba(springs, &obj->unk_30, &look->unk_50);
    springs->unk_10 = *(vu0_q *)springs;
    *(vu0_q *)control = *(vu0_q *)&obj->unk_30;
    steer->unk_20 = *(vu0_q *)&obj->unk_30;
    vec_scale_us((f32 *)&projection, (f32 *)&hero->unk_00[128], vec3_dot_us((f32 *)springs, (f32 *)&hero->unk_00[128]));
    vec_sub_ab(&delta, springs, &projection);
    steer->unk_30 = springs->unk_2C - vec_length_us((f32 *)&delta);
    if (steer->unk_30 < -0.1f) steer->unk_3A = 1;
    view->unk_08 = springs->unk_30;
    view->unk_04 = look->unk_D0;
    obj->unk_7E = 0;
    if (entry->unk_54 && ((CameraFollowCameraUnk54 *)entry->unk_54)->unk_86 == 32) {
        ((struct CameraTransform *)camera_transform_us)[obj->player].unk_2C8 = 0.075f;
        ((struct CameraTransform *)camera_transform_us)[obj->player].unk_2B8 = 0.075f;
    }
}
/* localdecomp:end func_L01_003E52D0 */
