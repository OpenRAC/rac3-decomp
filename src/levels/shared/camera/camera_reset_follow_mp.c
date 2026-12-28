#include "common.h"
#include "version.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_reset_follow_mp.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L39_0057B4C0 */
/* from this repository's `camera_reset_follow` (the same camera reset) */
extern u8 mp_game_cameras[];
extern u8 camera_follow_vars_mp[];
extern s32 mp_active_pad;
extern s32 mp_moby_instances;
extern struct MpHero *hero_local_get(s32);
extern void hero_camera_publish_mp(struct MpHero *);
extern u8 *camera_find_by_class(s32, s32);
extern void camera_track_hero_update(s32, s32);
extern void camera_class_init(u8 *);
extern void snapshot_camera(s32);
extern void camera_fov_reset(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} CameraResetFollowMpCameraObject;


/* Makes a player's follow camera current again: clears the old camera object, looks up the class
   0 one, runs its class initializer, snaps the camera to it and resets the field of view.
   reset_timer also clears the word at camera +0x454. */
void camera_reset_follow_mp(s32 player, s32 reset_timer) {
    struct CameraResetFollowRecord *camera = mp_game_cameras + player * 0x460;
    u8 *camera_object;
    struct MpHero *ratchet;
    f32 *object_pos;
    f32 *hero_pos;
    f32 *follow_pos;

    ratchet = hero_local_get(player);
    if (ratchet->own_camera != 0) {
        hero_camera_publish_mp(ratchet);
    } else {
        camera->unk_240 = mp_moby_instances;
        camera->unk_284 = mp_active_pad;
    }
    if (camera->camera_object != 0) {
        ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_8E = 0;
        ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_7D = 0;
        ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_7E = 0;
    }
    camera->camera_object = camera_find_by_class(player, 0);
    ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_8E = 1;
    ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_70 = camera_follow_vars_mp + player * 0x780;
    ((struct CameraResetFollowCameraObject *)camera->camera_object)->unk_7D = 0;
    camera->unk_2A0 = 0;
    camera_track_hero_update(player, 1);
    if (reset_timer) {
        camera->unk_454 = 0;
    }
    camera_class_init(camera->camera_object);
    snapshot_camera(player);
    camera_object = camera->camera_object;
    *(vu0_q *)&camera->unk_00 = ((CameraResetFollowMpCameraObject *)camera_object)->unk_30;
    object_pos = (f32 *)(camera_object + 0x64);
    object_pos[0] = camera->unk_00.x;
    object_pos[1] = camera->unk_00.y;
    object_pos[2] = camera->unk_00.z;
    hero_pos = (f32 *)&camera->unk_54[316];
    follow_pos = (f32 *)&camera->unk_54[12];
    follow_pos[0] = hero_pos[0];
    follow_pos[1] = hero_pos[1];
    follow_pos[2] = hero_pos[2];
    camera_fov_reset(player);
}
/* localdecomp:end func_L39_0057B4C0 */

/* localdecomp:start func_L39_0057B610 */
#include "vu0.h"
typedef struct Obj_fwd_0057B610 {
    u8 pad0[0x74];
    s32 unk_74;
    f32 unk_78;
    u8 unk_7C;
    u8 unk_7D;
    s16 unk_7E;
    s16 unk_80;
    s16 unk_82;
    s16 placement_index;
    s16 class_id;
    u8 pad88;
    u8 unk_89;
    s16 unk_8A;
    s16 mode_index;
    s16 unk_8E;
    u8 pad90[4];
    s32 player;
    u8 pad98[0xB0 - 0x98];
} CameraObjectMp;
struct Obj_fwd_0057B610;
typedef struct {
    u8 pad0[4];
    struct Obj_fwd_0057B610 *obj;
    u8 pad8[0x1C - 8];
    u8 unk_1C;
    u8 pad1D[2];
    u8 unk_1F;
} LevelCameraSettings;
typedef struct {
    u8 pad0[0x20];
    s32 unk_20;
    s32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u8 pad30[0xAC - 0x30];
    f32 unk_AC;
    f32 unk_B0;
    f32 unk_B4;
    f32 unk_B8;
    f32 unk_BC;
    s32 unk_C0;
    s32 unk_C4;
    u8 padC8[4];
    s32 unk_CC;
    u8 padD0[0xE4 - 0xD0];
    s32 unk_E4;
    s32 unk_E8;
} Sub_0057B610;
typedef struct {
    /* 0x00 */ u8 pad0[0x54];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[0x8];
    /* 0x60 */ u8 unk_60[0x20];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ vu0_q unk_90;
    /* 0xA0 */ vu0_q unk_A0;
    /* 0xB0 */ vu0_q unk_B0;
    /* 0xC0 */ vu0_q unk_C0;
    /* 0xD0 */ u8 padD0[0x10C - 0xD0];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 pad128[4];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 pad130[0x144 - 0x130];
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 pad14C[0x190 - 0x14C];
    /* 0x190 */ vu0_q unk_190;
    /* 0x1A0 */ u8 pad1A0[0x1A8 - 0x1A0];
    /* 0x1A8 */ f32 initial;
    /* 0x1AC */ u8 pad1AC[0x2A0 - 0x1AC];
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 pad2A2[0x3F0 - 0x2A2];
    /* 0x3F0 */ s32 unk_3F0;
    /* 0x3F4 */ s32 unk_3F4;
    /* 0x3F8 */ u8 pad3F8[4];
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ s32 unk_400;
    /* 0x404 */ u8 pad404[0x410 - 0x404];
    /* 0x410 */ vu0_q unk_410;
    /* 0x420 */ u8 pad420[0x450 - 0x420];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ u8 pad458[0x460 - 0x458];
} PlayerCameraMp;

extern s32 camera_ignore_mobys_mp[1];
__asm__(".extern D_L39_0024B940, 64");
extern CameraObjectMp camera_objects[];
extern u8 camera_object_used[];

extern s32 level_camera_count_mp;
__asm__(".extern D_L39_0024B854, 16");
extern struct LevelCamerasMp *level_cameras_mp;
__asm__(".extern D_L39_0024B850, 16");
extern s32 view_callback_counts[1];
__asm__(".extern D_L39_0024B840, 64");
extern f32 mp_settings_bindings[1];
__asm__(".extern D_001D6C78_sda, 4");

extern void camera_volumes_clear(s32);
extern s32 camera_mode_index(s32);
extern void camera_reset_follow_mp(s32, s32);

/* Sets up the cameras of all four players: resets each view's state and field of view, clears
   its camera volumes, creates a camera object for every camera placed in the level and then
   makes the follow camera current. */
void cameras_level_init_mp(void) {
    s32 i;
    s32 player;
    s32 j;
    u16 class_id;
    f32 initial_value;
    PlayerCameraMp *cam;
    CameraObjectMp *camera_object;
    CameraObjectMp *slot;
    u8 *slot_used;
    u8 *used_flag;
    struct LevelCamerasMp *placement;
    LevelCameraSettings *info;
    struct CamerasLevelRecord *q;
    Sub_0057B610 *sub;

    for (i = 15; i >= 0; i--) {
        camera_ignore_mobys_mp[i] = 0;
    }
    for (player = 0; player < 4; player++) {
        cam = (PlayerCameraMp *)mp_game_cameras + player;
        cam->unk_450 = 0;
        cam->unk_454 = 0;
        camera_fov_reset(player);
        cam->unk_54 = 0;
        qzero(&cam->unk_410);
        cam->unk_2A0 = 0;
        sub = (Sub_0057B610 *)(cam->unk_60);
        sub->unk_20 = 0;
        sub->unk_24 = 0;
        sub->unk_28 = 1.0f;
        sub->unk_2C = 1.0f;
        qzero(&cam->unk_B0);
        cam->unk_90 = *(vu0_q *)&cam->unk_80;
        cam->unk_A0 = *(vu0_q *)&cam->unk_80;
        cam->unk_C0 = cam->unk_190;
        mp_settings_bindings[player] = BY_VERSION(0.85f, 0.7f, 0.85f);
        sub->unk_C4 = 0;
        sub->unk_E4 = 0;
        sub->unk_C0 = 0;
        sub->unk_CC = 0;
        sub->unk_E8 = 0;
        initial_value = cam->initial;
        sub->unk_BC = initial_value;
        sub->unk_B8 = initial_value;
        sub->unk_B4 = initial_value;
        sub->unk_B0 = initial_value;
        sub->unk_AC = initial_value;
        used_flag = &camera_object_used[player * 48];
        slot = &camera_objects[player * 48];
        for (j = 47; j >= 0; j--) {
            slot->unk_8E = 0;
            slot->player = player;
            *used_flag = 0;
            slot++;
            used_flag++;
        }
        camera_volumes_clear(player);
        j = 0;
        q = &cam->unk_3F0;
        if (level_camera_count_mp > 0) {
            slot_used = &camera_object_used[player * 48];
            camera_object = &camera_objects[player * 48];
            do {
                placement = (struct LevelCamerasMp *)(j * 32 + (s32)level_cameras_mp);
                info = (LevelCameraSettings *)placement->info;
                camera_object->placement_index = j;
                info->obj = camera_object;
                j++;
                camera_object->unk_8E = 0;
                camera_object->unk_89 = 0;
                camera_object->unk_8A = 0;
                camera_object->unk_82 = -1;
                camera_object->unk_80 = -1;
                camera_object->unk_7D = 0;
                camera_object->unk_7E = 0;
                camera_object->unk_78 = -1.0f;
                camera_object->unk_7C = info->unk_1C;
                camera_object->unk_74 = info->unk_1F;
                class_id = *(u16 *)&placement->unk_0C;
                *slot_used = 1;
                camera_object->class_id = class_id;
                camera_object->mode_index = camera_mode_index((s16)class_id);
                slot_used++;
                camera_object++;
            } while (j < level_camera_count_mp);
        }
        camera_reset_follow_mp(player, 1);
        cam->unk_2A0 = 0;
        q->unk_0C = 0;
        q->unk_04 = 0;
        cam->unk_3F0 = 0;
        q->unk_10 = 0;
        view_callback_counts[player] = 0;
    }
}
/* localdecomp:end func_L39_0057B610 */
