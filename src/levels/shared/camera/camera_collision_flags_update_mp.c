#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/camera.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L39_0057AC28 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ u8 unk_48[0x100 - 0x48];
    /* 0x100 */ s32 state;
    /* 0x104 */ s32 state_type;
    /* 0x108 */ u8 unk_108[0x118 - 0x108];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x12E - 0x11C];
    /* 0x12E */ u8 unk_12E;
    /* 0x12F */ u8 unk_12F;
    /* 0x130 */ u8 unk_130;
    /* 0x131 */ u8 unk_131;
    /* 0x132 */ u8 unk_132;
} CameraCollisionFlagsUpdateCameraCollisionHeroState;
extern struct GameCamera mp_game_cameras[];
extern s32 current_level_mp;
extern s32 camera_line_coll_flags_mp[2];
extern s32 camera_sphere_coll_flags_mp[2];
extern s32 camera_base_coll_flags_mp[2];
/* Builds the player camera's collision flag words for this frame (probably masks for the
   collision queries), adding bits for certain hero states, a region in level 6 and five hero
   flags. */
void camera_collision_flags_update_mp(s32 player) {
    struct GameCamera *camera = (struct GameCamera *)(player * 0x460 + (s32)mp_game_cameras);
    CameraCollisionFlagsUpdateCameraCollisionHeroState *hero_copy = (CameraCollisionFlagsUpdateCameraCollisionHeroState *)(camera->hero_data);
    CameraCollisionTrack *q = (CameraCollisionTrack *)(camera->unk_60);
    s32 mask;
    s32 *mask_ptr = &camera_sphere_coll_flags_mp[player];

    *mask_ptr = 0x14;
    if ((u32)(hero_copy->state_type - 0x11) < 2 || hero_copy->state == 0x72) {
        *mask_ptr = 0x34;
    }
    if (hero_copy->state_type != 0x11 && hero_copy->unk_118 < camera->position.z) {
        camera_sphere_coll_flags_mp[player] = 0x14;
    }
    if (current_level_mp == 6) {
        if (hero_copy->unk_40 > 485.7f && hero_copy->unk_40 < 570.7f) {
            if (hero_copy->unk_44 > 250.0f && hero_copy->unk_44 < 334.5f) {
                camera_sphere_coll_flags_mp[player] = 0x34;
            }
        }
    }
    mask = camera_sphere_coll_flags_mp[player];
    camera_sphere_coll_flags_mp[player] = mask | 0x80;
    camera_base_coll_flags_mp[player] = mask;
    camera_line_coll_flags_mp[player] = 0xB4;
    if (hero_copy->unk_12E != 0) {
        q->unk_C0 = 0x100;
        camera_line_coll_flags_mp[player] = 0x100 | 0xB4;
    } else if (hero_copy->unk_12F != 0) {
        q->unk_C0 = 0xB00;
        camera_line_coll_flags_mp[player] = 0xB00 | 0xB4;
    } else if (hero_copy->unk_130 != 0) {
        q->unk_C0 = 0x300;
        camera_line_coll_flags_mp[player] = 0x300 | 0xB4;
    } else if (hero_copy->unk_131 != 0) {
        q->unk_C0 = 0xD00;
        camera_line_coll_flags_mp[player] = 0xD00 | 0xB4;
    } else if (hero_copy->unk_132 != 0) {
        camera_line_coll_flags_mp[player] = 0xB4;
        q->unk_C0 = 0;
    } else {
        camera_line_coll_flags_mp[player] = q->unk_C0 | 0xB4;
    }
}
/* localdecomp:end func_L39_0057AC28 */
