#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0056F820.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x200];
    u8 b200[0x30];
    u128_t q230;
    u8 p240[0x2A0 - 0x240];
    s16 h2A0;
    u8 p2A2[0x2C0 - 0x2A2];
    f32 f2C0;
    u8 p2C4[0x460 - 0x2C4];
} E_0056F820;
extern E_0056F820 mp_game_cameras[];

/* localdecomp:start func_L39_0056FA38 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0056FA38;
typedef struct {
    V_0056FA38 pos;
    u8 p10[0x7C - 0x10];
    u8 priority;
    u8 p7D[0x84 - 0x7D];
    s16 record_index;
    s16 cam_class;
    u8 p88[0x94 - 0x88];
    s32 player;
} MpCameraObject;
typedef struct {
    u8 p0[0xC0];
    V_0056FA38 vC0;
} CameraHeroMoby;
typedef struct {
    u8 p0[0x40];
    u128_t q40;
    u8 p50[0x58 - 0x50];
    f32 f58;
    u8 p5C[0xF0 - 0x5C];
    CameraHeroMoby *pF0;
    u8 pF4[0xFC - 0xF4];
    s32 wFC;
} MpCameraHeroCopy;
typedef struct {
    u8 p0[0x50];
    MpCameraObject *p50;
    MpCameraObject *p54;
    u8 p58[0x90 - 0x58];
    V_0056FA38 v90;
    u8 pA0[0x150 - 0xA0];
    MpCameraHeroCopy f150;
    u8 p250[0x460 - 0x250];
} MpGameCamera;
typedef struct {
    u8 p0[0x20];
    s16 frames_asked[4];
    s16 was_asked[4];
    s16 steer_frames[4];
    u8 p38[4];
    u8 b3C[4];
} LookCameraVars;
typedef struct {
    u8 p0[0x1C];
    LookCameraVars *r;
} LevelCameraRowMp;
typedef struct {
    u8 p0[0x198];
    u16 h198;
    u16 p19A;
    u32 w19C;
    u32 w1A0;
} UsageRecordBlock;
typedef struct {
    u8 p0[0x18];
    s32 w18;
} LevelVolumeRecord;


extern LevelCameraRowMp *level_cameras_mp;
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
s32 camera_look_cond_mp(MpCameraObject *camera_object, MpCameraObject *current) {
    V_0056FA38 v;
    V_0056FA38 d1;
    V_0056FA38 d2;
    MpGameCamera *camera;
    MpCameraHeroCopy *hero_copy;
    LookCameraVars *pvars;
    MpCameraObject *current_camera;
    s32 *look_blocked;
    f32 length_product;
    s32 game_time;

    camera = (MpGameCamera *)&mp_game_cameras[camera_object->player];
    look_blocked = &camera_look_blocked_mp[camera_object->player];
    pvars = level_cameras_mp[camera_object->record_index].r;
    hero_copy = &camera->f150;
    if (*look_blocked != 0) {
        *look_blocked = 0;
        return 0;
    }
    *look_blocked = 0;
    if (hero_copy->wFC == camera_object->cam_class || hero_copy->wFC == 0x51) {
        current_camera = camera->p50;
        if ((current->cam_class == 0x20 || current->cam_class == 0 || current->cam_class == 10 || current->cam_class == 14 || current->cam_class == 2) &&
            (current->cam_class == 0x20 || current_camera->cam_class == 0 || current_camera->cam_class == 10 || current_camera->cam_class == 14 || current_camera->cam_class == 2)) {
            LevelVolumeRecord *h;
            *(u128_t *)&v = hero_copy->q40;
            h = camera_collider_at(&v, 0.25f);
            if (h != 0 && (h->w18 & 1)) {
                return 0;
            }
            pvars->was_asked[camera_object->player] = 1;
            pvars->steer_frames[camera_object->player] = 0;
            pvars->frames_asked[camera_object->player]++;
            if (pvars->frames_asked[camera_object->player] >= 6) {
                if ((camera->p54 != 0 && camera->p54->cam_class == 0x20) || current_camera->cam_class == 0x20) {
                    pvars->b3C[camera_object->player] = 1;
                    return 1;
                }
                if (current_camera->cam_class == 0) {
                    camera_object->priority = 5;
                }
                return 1;
            }
            if ((camera->p54 != 0 && camera->p54->cam_class == 0x20) || current_camera->cam_class == 0x20) {
                pvars->b3C[camera_object->player] = 1;
                return 1;
            }
            v.x = fast_cos(hero_copy->f58);
            v.y = fast_sin(hero_copy->f58);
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
            if (camera->p50->cam_class == 0) {
                if (usage_records_mp.h198 < 0xFFFF) {
                    usage_records_mp.h198++;
                }
                game_time = (level_frame_counter_mp * 5 + 2) / 6;
                if (usage_records_mp.w19C < game_time) {
                    usage_records_mp.w19C = game_time;
                }
                usage_records_mp.w1A0 = usage_records_mp.w1A0 | (1 << current_level_mp) | 0x80000000;
                vec_scale(&v, &camera->v90, vec3_dot(&camera->v90, camera->p50));
                vec_sub_ba(&d1, &camera->p50->pos, &v);
                vec_scale(&v, &camera->v90, vec3_dot(&camera->v90, &hero_copy->pF0->vC0));
                vec_sub_ba(&d2, &hero_copy->pF0->vC0, &v);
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
    if (pvars->steer_frames[camera_object->player] != 0 && camera->p50->cam_class != 0x20 && (camera->p54 == 0 || camera->p54->cam_class == 0x20)) {
        timer_tick_short(&pvars->steer_frames[camera_object->player]);
        v.x = fast_cos(hero_copy->f58);
        v.y = fast_sin(hero_copy->f58);
        v.z = 0.0f;
        camera_steer_at(camera_object->player, &v.x, 0.13962634f, v.z);
    }
    return 0;
}
/* localdecomp:end func_L39_0056FA38 */
