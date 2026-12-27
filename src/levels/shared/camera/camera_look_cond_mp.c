#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/* declared by functions of L39_0056F820.c, which this file was cut from */
extern struct GameCamera mp_game_cameras[];

/* localdecomp:start func_L39_0056FA38 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;
    u8 unk_10[0x7C - 0x10];
    u8 priority;
    u8 unk_7D[0x84 - 0x7D];
    s16 record_index;
    s16 cam_class;
    u8 unk_88[0x94 - 0x88];
    s32 player;
} CameraLookCondMpCameraObject;
typedef struct {
    u8 unk_00[0x50];
    CameraLookCondMpCameraObject *current_camera;
    CameraLookCondMpCameraObject *unk_54;
    u8 unk_58[0x90 - 0x58];
    vu0_v4 unk_90;
    u8 unk_A0[0x150 - 0xA0];
    MpCameraHeroCopy hero_copy;
    u8 unk_250[0x460 - 0x250];
} MpGameCamera;
typedef struct {
    u8 unk_00[0x20];
    s16 frames_asked[4];
    s16 was_asked[4];
    s16 steer_frames[4];
    u8 unk_38[4];
    u8 unk_3C[4];
} CameraLookCondLookCameraVars;


extern struct LevelCamerasMp *level_cameras_mp;
extern s32 camera_look_blocked_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B740, 4");
extern UsageRecordBlock usage_records_mp;
extern s32 level_frame_counter_mp;
extern s32 current_level_mp;
extern LevelVolumeRecord *camera_collider_at(void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_asin(f32);
extern s32 timer_tick_short(void *);
extern void camera_steer_at(s32, f32 *, f32, f32);
extern void camera_reset_follow_mp(s32, s32);

/* Condition of the look camera (mode 4): returns 1 when it should take over. From the follow
   camera it first counts the frames the request is held, steering the follow camera behind the
   hero meanwhile; after a look it resets a follow camera that ended up far off the hero's
   facing. */
s32 camera_look_cond_mp(CameraLookCondMpCameraObject *camera_object, CameraLookCondMpCameraObject *current) {
    vu0_v4 v;
    vu0_v4 d1;
    vu0_v4 d2;
    MpGameCamera *camera;
    MpCameraHeroCopy *hero_copy;
    CameraLookCondLookCameraVars *pvars;
    CameraLookCondMpCameraObject *current_camera;
    s32 *look_blocked;
    f32 length_product;
    s32 game_time;

    camera = (MpGameCamera *)&mp_game_cameras[camera_object->player];
    look_blocked = &camera_look_blocked_mp[camera_object->player];
    pvars = (CameraLookCondLookCameraVars *)level_cameras_mp[camera_object->record_index].info;
    hero_copy = &camera->hero_copy;
    if (*look_blocked != 0) {
        *look_blocked = 0;
        return 0;
    }
    *look_blocked = 0;
    if (hero_copy->unk_FC == camera_object->cam_class || hero_copy->unk_FC == 0x51) {
        current_camera = camera->current_camera;
        if ((current->cam_class == 0x20 || current->cam_class == 0 || current->cam_class == 10 || current->cam_class == 14 || current->cam_class == 2) &&
            (current->cam_class == 0x20 || current_camera->cam_class == 0 || current_camera->cam_class == 10 || current_camera->cam_class == 14 || current_camera->cam_class == 2)) {
            LevelVolumeRecord *h;
            *(vu0_q *)&v = hero_copy->unk_40;
            h = camera_collider_at(&v, 0.25f);
            if (h != 0 && (h->unk_18 & 1)) {
                return 0;
            }
            pvars->was_asked[camera_object->player] = 1;
            pvars->steer_frames[camera_object->player] = 0;
            pvars->frames_asked[camera_object->player]++;
            if (pvars->frames_asked[camera_object->player] >= 6) {
                if ((camera->unk_54 != 0 && camera->unk_54->cam_class == 0x20) || current_camera->cam_class == 0x20) {
                    pvars->unk_3C[camera_object->player] = 1;
                    return 1;
                }
                if (current_camera->cam_class == 0) {
                    camera_object->priority = 5;
                }
                return 1;
            }
            if ((camera->unk_54 != 0 && camera->unk_54->cam_class == 0x20) || current_camera->cam_class == 0x20) {
                pvars->unk_3C[camera_object->player] = 1;
                return 1;
            }
            v.x = fast_cos(hero_copy->angle);
            v.y = fast_sin(hero_copy->angle);
            v.z = 0.0f;
            camera_steer_at(camera_object->player, &v.x, 0.06981317f, v.z);
        } else {
            pvars->frames_asked[camera_object->player] = 0;
            pvars->was_asked[camera_object->player] = 0;
        }
    } else {
        pvars->frames_asked[camera_object->player] = 0;
        if (pvars->was_asked[camera_object->player] != 0) {
            pvars->was_asked[camera_object->player] = 0;
            if (camera->current_camera->cam_class == 0) {
                if (usage_records_mp.counter < 0xFFFF) {
                    usage_records_mp.counter++;
                }
                game_time = (level_frame_counter_mp * 5 + 2) / 6;
                if (usage_records_mp.game_time < game_time) {
                    usage_records_mp.game_time = game_time;
                }
                usage_records_mp.unk_1A0 = usage_records_mp.unk_1A0 | (1 << current_level_mp) | 0x80000000;
                vec_scale(&v, &camera->unk_90, vec3_dot(&camera->unk_90, camera->current_camera));
                vec_sub_ba(&d1, &camera->current_camera->pos, &v);
                vec_scale(&v, &camera->unk_90, vec3_dot(&camera->unk_90, &hero_copy->unk_F0->matrix[0]));
                vec_sub_ba(&d2, &hero_copy->unk_F0->matrix[0], &v);
                length_product = vec_length(&d2);
                if (length_product != 0.0f) {
                    length_product *= vec_length(&d1);
                }
                if (length_product != 0.0f) {
                    /* 80 degrees or more between the two flattened directions: reset the camera. */
                    if (1.5707964f - fast_asin(vec3_dot(&d2, &d1) / length_product) >= 1.3962634f) {
                        camera_reset_follow_mp(camera_object->player, 1);
                        return 0;
                    }
                }
                pvars->steer_frames[camera_object->player] = 0x19;
            }
        }
    }
    if (pvars->steer_frames[camera_object->player] != 0 && camera->current_camera->cam_class != 0x20 && (camera->unk_54 == 0 || camera->unk_54->cam_class == 0x20)) {
        timer_tick_short(&pvars->steer_frames[camera_object->player]);
        v.x = fast_cos(hero_copy->angle);
        v.y = fast_sin(hero_copy->angle);
        v.z = 0.0f;
        camera_steer_at(camera_object->player, &v.x, 0.13962634f, v.z);
    }
    return 0;
}
/* localdecomp:end func_L39_0056FA38 */
