#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_volume_reframe_update_mp.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/camera.h"
#include "structs/globals_camera.h"
#include "structs/pad.h"


/* declared by functions of L39_005718B8.c, which this file was cut from */
extern struct GameCamera mp_game_cameras[];
extern struct LevelCamerasMp *level_cameras_mp;

/* localdecomp:start func_L39_00571B00 */
typedef struct {
    u8 pad0[0x20];
    s32 frames;
    s16 unk_24;
    s16 unk_26;
    f32 tilt_degrees;
    f32 pitch;
    f32 yaw;
    u8 pad34[0x38 - 0x34];
    f32 distance;
    f32 height;
    f32 look_height;
    f32 turn_yaw;
} CameraReframeVarsMp;

__asm__(".extern D_L39_00241164, 16");
extern struct Pad *mp_active_pad;
extern s32 mp_menu_frame_count_l39;
extern struct LevelCamerasMp *level_cameras_mp_00571B00 __attribute__((section(".sdata")));
extern s32 camera_volume_hero_inside_mp(struct Moby *);
extern s32 camera_follow_claim(struct Moby *);
extern s32 camera_follow_release(struct Moby *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_no_push_back(s32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_set_extra_yaw(s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 look_height;
} CameraVolumeReframeUpdateMpS60;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
} CameraVolumeReframeUpdateMpCamera;



/* Update of a volume camera that reframes the follow camera from its own record: on entry it
   derives distance, height and look height from the record's position and angles, then each
   frame sets those targets on the follow camera. It drops out when the volume test fails or,
   after a few frames, the player presses a certain button. */
void camera_volume_reframe_update_mp(struct Moby *camera_object)
{
    u8 *camera = (u8 *)((s32)mp_game_cameras + *(s32 *)&camera_object->prev_state * 0x460);
    CameraReframeVarsMp *pvars = (CameraReframeVarsMp *)level_cameras_mp[*(s16 *)&camera_object->bsphere_class.y].info;
    struct CameraVolumeReframeHeroCopy *hero_copy = camera + 0x150;
    s32 frames;

    if (camera_volume_hero_inside_mp(camera_object)) {
        if (camera_follow_claim(camera_object) <= 0) {
            if (pvars->frames != 0) {
                pvars->unk_26 = 1;
            }
            pvars->frames = 0;
            return;
        }
        if (!((mp_active_pad->held & hero_pad_button_for_mp(4, 0)) && mp_menu_frame_count_l39 >= 11)) {
            goto on;
        }
    }
    if (pvars->frames != 0) {
        pvars->unk_26 = 1;
    }
    pvars->frames = 0;
    camera_follow_release(camera_object);
    return;

on:
    if (pvars->frames < 2) {
        vu0_v4 record_pos;
        vu0_v4 to_record;
        vu0_v4 along_up;
        vu0_v4 flat_offset;
        vu0_q q1, q2, q3;
        f32 yaw_to_hero;
        f32 up_dot;
        f32 t;
        struct CameraVolumeReframeCurrent *current;
        struct CameraVolumeReframeFollowData *follow_data;
        struct CameraVolumeReframeS180 *s180;
        struct CameraVolumeReframeRecord *s20;
        CameraVolumeReframeUpdateMpS60 *s60;
        struct CameraVolumeReframeS180 *s210;

        if (pvars->pitch == 0.0f && pvars->yaw == 0.0f) {
            struct LevelCamerasMp *tbl = level_cameras_mp_00571B00;
            pvars->pitch = tbl[*(s16 *)&camera_object->bsphere_class.y].pitch;
            pvars->yaw = tbl[*(s16 *)&camera_object->bsphere_class.y].yaw;
        }
        yaw_to_hero = fast_atan2(hero_copy->unk_40.x - ((struct LevelCamerasMp *)level_cameras_mp)[*(s16 *)&camera_object->bsphere_class.y].x,
                            hero_copy->unk_40.y - ((struct LevelCamerasMp *)level_cameras_mp)[*(s16 *)&camera_object->bsphere_class.y].y);
        if (angle_between(pvars->yaw, yaw_to_hero) > 0.034906585f) {
            pvars->turn_yaw = angle_sub(pvars->yaw, yaw_to_hero);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&hero_copy->unk_40));
        record_pos.x = ((struct LevelCamerasMp *)level_cameras_mp)[*(s16 *)&camera_object->bsphere_class.y].x;
        record_pos.y = ((struct LevelCamerasMp *)level_cameras_mp)[*(s16 *)&camera_object->bsphere_class.y].y;
        record_pos.z = ((struct LevelCamerasMp *)level_cameras_mp)[*(s16 *)&camera_object->bsphere_class.y].z;
        record_pos.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(record_pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(to_record) : "j"(q3));
        up_dot = vec3_dot(&to_record, (&hero_copy->unk_80));
        vec_scale(&along_up, (&hero_copy->unk_80), up_dot);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(to_record));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(flat_offset) : "j"(q3));
        pvars->distance = vec_length(&flat_offset);
        pvars->height = -up_dot;
        t = pvars->pitch;
        if (__builtin_fabsf(t) == 1.5707964f) {
            pvars->look_height = 0.0f;
        } else {
            f32 tn = fast_sin(t) / fast_cos(t);
            pvars->look_height = pvars->height - pvars->distance * tn;
        }

        current = ((CameraVolumeReframeUpdateMpCamera *)camera)->unk_50;
        current->record_pos = record_pos;
        follow_data = current->follow_data;
        s180 = &follow_data->unk_180;
        s20 = &follow_data->unk_10[16];
        s60 = &follow_data->unk_60;
        s210 = &follow_data->unk_1A0[112];
        s180->distance = pvars->distance;
        s180->height = pvars->height;
        s20->turn_yaw = pvars->turn_yaw;
        s60->look_height = pvars->look_height;
        vec_scale(&along_up, (&hero_copy->unk_80), -s180->height);
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&hero_copy->unk_40));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&follow_data->unk_B0) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&follow_data->unk_B0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(record_pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&follow_data->unk_180) : "j"(q3));
        *(vu0_v4 *)&follow_data->unk_190 = *(vu0_v4 *)&follow_data->unk_180;
        vec_scale(&along_up, (&hero_copy->unk_80), -s60->look_height);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&hero_copy->unk_40));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&follow_data->unk_A0) : "j"(q3));
        *(vu0_v4 *)&follow_data->unk_110 = *(vu0_v4 *)&follow_data->unk_A0;
        *(vu0_v4 *)&follow_data->unk_C0 = *(vu0_v4 *)&follow_data->unk_60 = *(vu0_v4 *)&hero_copy->unk_40;
        *(vu0_v4 *)&follow_data->unk_00 = current->record_pos;
        *(vu0_v4 *)&follow_data->unk_230 = current->record_pos;
        s210->height = 0.0f;
        s20->unk_14 = 0.0f;
        s20->look_height = s60->look_height;
        s20->height = s180->height;
        s20->unk_02 = 0;
        s20->unk_18 = s20->unk_14;
        s20->unk_10 = s20->unk_14;
        s20->unk_0C = s20->unk_14;
    }

    frames = pvars->frames + 1;
    pvars->frames = frames;
    if (frames >= 0xA8) {
        pvars->frames = 0xA7;
    }
    if (pvars->distance != 0.0f) {
        camera_set_distance(*(s32 *)&camera_object->prev_state, 0, pvars->distance, 0.003f);
        camera_no_push_back(*(s32 *)&camera_object->prev_state);
    }
    if (pvars->height != 0.0f) {
        camera_set_height(*(s32 *)&camera_object->prev_state, pvars->height, 0.003f);
    }
    if (pvars->look_height != 0.0f) {
        camera_set_look_height(*(s32 *)&camera_object->prev_state, 0, pvars->look_height, 0.005f);
    }
    if (pvars->tilt_degrees != 0.0f) {
        camera_set_tilt(*(s32 *)&camera_object->prev_state, pvars->tilt_degrees * 0.017453292f);
    }
    if (pvars->unk_24 == 0) {
        camera_set_arm_drag(*(s32 *)&camera_object->prev_state, 0);
    }
    if (pvars->turn_yaw != 0.0f) {
        camera_set_extra_yaw(*(s32 *)&camera_object->prev_state, pvars->turn_yaw, 60.0f, 60.0f);
    }
}
/* localdecomp:end func_L39_00571B00 */
