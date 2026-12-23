#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_volume_reframe_update_mp.h"

typedef struct {
    u8 pad0[0x460];
} CameraVolumeViewSlotMp;
typedef struct {
    u8 pad0[0x30];
    u8 pos[0x50];
} CameraVolumeCuboidMp;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0x26 - 0x14];
    s16 x26;
    u8 pad28[0x34 - 0x28];
    s32 x34;
    u8 pad38[0x4A - 0x38];
    s16 x4A;
} CameraVolumeSettingsMp;
typedef struct {
    u8 pad0[0x1C];
    CameraVolumeSettingsMp *info;
} CameraVolumeRecordMp;

/* declared by functions of L39_005718B8.c, which this file was cut from */
extern CameraVolumeViewSlotMp mp_game_cameras[];
extern CameraVolumeRecordMp *level_cameras_mp;

/* localdecomp:start func_L39_00571B00 */
typedef int Q_00571B00 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00571B00;
typedef struct {
    u8 pad0[0x20];
    s32 frames;
    s16 x24;
    s16 x26;
    f32 tilt_degrees;
    f32 pitch;
    f32 yaw;
    u8 pad34[0x38 - 0x34];
    f32 distance;
    f32 height;
    f32 look_height;
    f32 turn_yaw;
} CameraReframeVarsMp;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x14 - 0xC];
    f32 pitch;
    f32 yaw;
    u8 pad1C[0x20 - 0x1C];
} CameraReframePlacementMp;

__asm__(".extern D_L39_00241164, 16");
extern u8 *mp_active_pad;
extern s32 mp_menu_frame_count_l39;
extern CameraReframePlacementMp *level_cameras_mp_00571B00 __attribute__((section(".sdata")));
extern s32 camera_volume_hero_inside_mp(u8 *);
extern s32 camera_follow_claim(u8 *);
extern s32 camera_follow_release(u8 *);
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

/* Update of a volume camera that reframes the follow camera from its own record: on entry it
   derives distance, height and look height from the record's position and angles, then each
   frame sets those targets on the follow camera. It drops out when the volume test fails or,
   after a few frames, the player presses a certain button. */
void camera_volume_reframe_update_mp(u8 *camera_object)
{
    u8 *camera = (u8 *)((s32)mp_game_cameras + *(s32 *)(camera_object + 0x94) * 0x460);
    CameraReframeVarsMp *pvars = (CameraReframeVarsMp *)level_cameras_mp[*(s16 *)(camera_object + 0x84)].info;
    u8 *hero_copy = camera + 0x150;
    s32 frames;

    if (camera_volume_hero_inside_mp(camera_object)) {
        if (camera_follow_claim(camera_object) <= 0) {
            if (pvars->frames != 0) {
                pvars->x26 = 1;
            }
            pvars->frames = 0;
            return;
        }
        if (!((*(u32 *)(mp_active_pad + 0x1A0) & hero_pad_button_for_mp(4, 0)) && mp_menu_frame_count_l39 >= 11)) {
            goto on;
        }
    }
    if (pvars->frames != 0) {
        pvars->x26 = 1;
    }
    pvars->frames = 0;
    camera_follow_release(camera_object);
    return;

on:
    if (pvars->frames < 2) {
        V4_00571B00 record_pos;
        V4_00571B00 to_record;
        V4_00571B00 along_up;
        V4_00571B00 flat_offset;
        Q_00571B00 q1, q2, q3;
        f32 yaw_to_hero;
        f32 up_dot;
        f32 t;
        u8 *current;
        u8 *follow_data;
        u8 *s180;
        u8 *s20;
        u8 *s60;
        u8 *s210;

        if (pvars->pitch == 0.0f && pvars->yaw == 0.0f) {
            CameraReframePlacementMp *tbl = level_cameras_mp_00571B00;
            pvars->pitch = tbl[*(s16 *)(camera_object + 0x84)].pitch;
            pvars->yaw = tbl[*(s16 *)(camera_object + 0x84)].yaw;
        }
        yaw_to_hero = fast_atan2(*(f32 *)(hero_copy + 0x40) - ((CameraReframePlacementMp *)level_cameras_mp)[*(s16 *)(camera_object + 0x84)].x,
                            *(f32 *)(hero_copy + 0x44) - ((CameraReframePlacementMp *)level_cameras_mp)[*(s16 *)(camera_object + 0x84)].y);
        if (angle_between(pvars->yaw, yaw_to_hero) > 0.034906585f) {
            pvars->turn_yaw = angle_sub(pvars->yaw, yaw_to_hero);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_00571B00 *)(hero_copy + 0x40)));
        record_pos.x = ((CameraReframePlacementMp *)level_cameras_mp)[*(s16 *)(camera_object + 0x84)].x;
        record_pos.y = ((CameraReframePlacementMp *)level_cameras_mp)[*(s16 *)(camera_object + 0x84)].y;
        record_pos.z = ((CameraReframePlacementMp *)level_cameras_mp)[*(s16 *)(camera_object + 0x84)].z;
        record_pos.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(record_pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(to_record) : "j"(q3));
        up_dot = vec3_dot(&to_record, (hero_copy + 0x80));
        vec_scale(&along_up, (hero_copy + 0x80), up_dot);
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

        current = *(u8 **)(camera + 0x50);
        *(V4_00571B00 *)(current + 0x30) = record_pos;
        follow_data = *(u8 **)(current + 0x70);
        s180 = follow_data + 0x180;
        s20 = follow_data + 0x20;
        s60 = follow_data + 0x60;
        s210 = follow_data + 0x210;
        *(f32 *)(s180 + 0x2C) = pvars->distance;
        *(f32 *)(s180 + 0x30) = pvars->height;
        *(f32 *)(s20 + 0x28) = pvars->turn_yaw;
        *(f32 *)(s60 + 0xD0) = pvars->look_height;
        vec_scale(&along_up, (hero_copy + 0x80), -*(f32 *)(s180 + 0x30));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_00571B00 *)(hero_copy + 0x40)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_00571B00 *)(follow_data + 0xB0)) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_00571B00 *)(follow_data + 0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(record_pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_00571B00 *)(follow_data + 0x180)) : "j"(q3));
        *(V4_00571B00 *)(follow_data + 0x190) = *(V4_00571B00 *)(follow_data + 0x180);
        vec_scale(&along_up, (hero_copy + 0x80), -*(f32 *)(s60 + 0xD0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_00571B00 *)(hero_copy + 0x40)));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_00571B00 *)(follow_data + 0xA0)) : "j"(q3));
        *(V4_00571B00 *)(follow_data + 0x110) = *(V4_00571B00 *)(follow_data + 0xA0);
        *(V4_00571B00 *)(follow_data + 0xC0) = *(V4_00571B00 *)(follow_data + 0x60) = *(V4_00571B00 *)(hero_copy + 0x40);
        *(V4_00571B00 *)(follow_data + 0x0) = *(V4_00571B00 *)(current + 0x30);
        *(V4_00571B00 *)(follow_data + 0x230) = *(V4_00571B00 *)(current + 0x30);
        *(f32 *)(s210 + 0x30) = 0.0f;
        *(f32 *)(s20 + 0x14) = 0.0f;
        *(f32 *)(s20 + 0x4) = *(f32 *)(s60 + 0xD0);
        *(f32 *)(s20 + 0x8) = *(f32 *)(s180 + 0x30);
        *(s16 *)(s20 + 0x2) = 0;
        *(f32 *)(s20 + 0x18) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0x10) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0xC) = *(f32 *)(s20 + 0x14);
    }

    frames = pvars->frames + 1;
    pvars->frames = frames;
    if (frames >= 0xA8) {
        pvars->frames = 0xA7;
    }
    if (pvars->distance != 0.0f) {
        camera_set_distance(*(s32 *)(camera_object + 0x94), 0, pvars->distance, 0.003f);
        camera_no_push_back(*(s32 *)(camera_object + 0x94));
    }
    if (pvars->height != 0.0f) {
        camera_set_height(*(s32 *)(camera_object + 0x94), pvars->height, 0.003f);
    }
    if (pvars->look_height != 0.0f) {
        camera_set_look_height(*(s32 *)(camera_object + 0x94), 0, pvars->look_height, 0.005f);
    }
    if (pvars->tilt_degrees != 0.0f) {
        camera_set_tilt(*(s32 *)(camera_object + 0x94), pvars->tilt_degrees * 0.017453292f);
    }
    if (pvars->x24 == 0) {
        camera_set_arm_drag(*(s32 *)(camera_object + 0x94), 0);
    }
    if (pvars->turn_yaw != 0.0f) {
        camera_set_extra_yaw(*(s32 *)(camera_object + 0x94), pvars->turn_yaw, 60.0f, 60.0f);
    }
}
/* localdecomp:end func_L39_00571B00 */
