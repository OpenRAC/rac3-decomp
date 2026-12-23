#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0057AC28 */
typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } CameraCollisionView;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 state, state_type; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } CameraCollisionHeroState;
typedef struct { u8 p0[0xC0]; s32 fC0; } CameraCollisionTrack;
extern CameraCollisionView mp_game_cameras[];
extern s32 current_level_mp;
extern s32 camera_line_coll_flags_mp[2];
extern s32 camera_sphere_coll_flags_mp[2];
extern s32 camera_base_coll_flags_mp[2];
/* Builds the player camera's collision flag words for this frame (probably masks for the
   collision queries), adding bits for certain hero states, a region in level 6 and five hero
   flags. */
void camera_collision_flags_update_mp(s32 player) {
    CameraCollisionView *camera = (CameraCollisionView *)(player * 0x460 + (s32)mp_game_cameras);
    CameraCollisionHeroState *hero_copy = (CameraCollisionHeroState *)((u8 *)camera + 0x150);
    CameraCollisionTrack *q = (CameraCollisionTrack *)((u8 *)camera + 0x60);
    s32 mask;
    s32 *mask_ptr = &camera_sphere_coll_flags_mp[player];

    *mask_ptr = 0x14;
    if ((u32)(hero_copy->state_type - 0x11) < 2 || hero_copy->state == 0x72) {
        *mask_ptr = 0x34;
    }
    if (hero_copy->state_type != 0x11 && hero_copy->f118 < camera->f8) {
        camera_sphere_coll_flags_mp[player] = 0x14;
    }
    if (current_level_mp == 6) {
        if (hero_copy->f40 > 485.7f && hero_copy->f40 < 570.7f) {
            if (hero_copy->f44 > 250.0f && hero_copy->f44 < 334.5f) {
                camera_sphere_coll_flags_mp[player] = 0x34;
            }
        }
    }
    mask = camera_sphere_coll_flags_mp[player];
    camera_sphere_coll_flags_mp[player] = mask | 0x80;
    camera_base_coll_flags_mp[player] = mask;
    camera_line_coll_flags_mp[player] = 0xB4;
    if (hero_copy->b12E != 0) {
        q->fC0 = 0x100;
        camera_line_coll_flags_mp[player] = 0x100 | 0xB4;
    } else if (hero_copy->b12F != 0) {
        q->fC0 = 0xB00;
        camera_line_coll_flags_mp[player] = 0xB00 | 0xB4;
    } else if (hero_copy->b130 != 0) {
        q->fC0 = 0x300;
        camera_line_coll_flags_mp[player] = 0x300 | 0xB4;
    } else if (hero_copy->b131 != 0) {
        q->fC0 = 0xD00;
        camera_line_coll_flags_mp[player] = 0xD00 | 0xB4;
    } else if (hero_copy->b132 != 0) {
        camera_line_coll_flags_mp[player] = 0xB4;
        q->fC0 = 0;
    } else {
        camera_line_coll_flags_mp[player] = q->fC0 | 0xB4;
    }
}
/* localdecomp:end func_L39_0057AC28 */
