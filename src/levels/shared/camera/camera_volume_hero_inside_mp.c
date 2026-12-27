#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/camera.h"
#include "structs/camera_types.h"

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 sphere;
    s32 cuboid;
    s32 cylinder;
    u8 pad14[0x26 - 0x14];
    s16 unk_26;
    u8 pad28[0x34 - 0x28];
    s32 unk_34;
    u8 pad38[0x4A - 0x38];
    s16 unk_4A;
} CameraVolumeHeroInsideCameraVolumeSettingsMp;

/* localdecomp:start func_L39_005718B8 */
extern struct GameCamera mp_game_cameras[];
extern struct LevelCamerasMp *level_cameras_mp;
extern CameraVolumeCuboidMp *mp_level_cuboids;
extern f32 vec_distance_xy(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);


/* Tests whether a volume camera should be active: returns 1 when the current camera is the
   follow camera and the hero is inside the cuboid, cylinder or sphere named in the camera's
   settings. In state 0x64 the hero also counts when within 3 units horizontally of it. */
s32 camera_volume_hero_inside_mp(struct Moby *camera_object)
{
    CameraVolumeHeroInsideCameraVolumeSettingsMp *pvars = (CameraVolumeHeroInsideCameraVolumeSettingsMp *)level_cameras_mp[*(s16 *)&camera_object->bsphere_class.y].info;
    u8 *camera = (u8 *)((s32)mp_game_cameras + *(s32 *)&camera_object->prev_state * 0x460);
    struct CameraVolumeHeroInsideCurrent *current = ((CameraVolumeHeroInsideMpCamera *)camera)->owner;
    u8 *follow_data = current->follow_data;
    CameraVolumeHeroInsideMpFollowMove *follow_move = follow_data + 0x180;
    CameraVolumeHeroInsideMpFollowTurn *follow_turn = follow_data + 0x1E0;
    struct CameraVolumeHeroHeroCopy *hero_copy = camera + 0x150;
    s32 ratchet_state;

    if (current->unk_86 != 0) return 0;
    if (pvars->unk_4A != 0) return 0;
    if (pvars->unk_34 != 0) {
        if (__builtin_fabsf(follow_move->unk_34) > 0.01f) return 0;
        if (__builtin_fabsf(follow_turn->unk_08) > 0.01f) return 0;
    }
    ratchet_state = hero_copy->ratchet_state;
    if ((u32)(ratchet_state - 0x64) >= 2 && hero_copy->unk_110 > 0.020000001f) return 0;
    if (pvars->cuboid >= 0) {
        if (hero_copy->ratchet_state == 0x64 && vec_distance_xy(&hero_copy->point, &mp_level_cuboids[pvars->cuboid].pos) < 3.0f) return 1;
        if (point_in_cuboid(&hero_copy->point, pvars->cuboid, 0)) return 1;
    }
    if (pvars->cylinder >= 0) {
        if (hero_copy->ratchet_state == 0x64 && vec_distance_xy(&hero_copy->point, &mp_level_cuboids[pvars->cylinder].pos) < 3.0f) return 1;
        if (point_in_cylinder(&hero_copy->point, pvars->cylinder)) return 1;
    }
    if (pvars->sphere >= 0) {
        if (hero_copy->ratchet_state == 0x64 && vec_distance_xy(&hero_copy->point, &mp_level_cuboids[pvars->sphere].pos) < 3.0f) return 1;
        if (point_in_sphere(&hero_copy->point, pvars->sphere)) return 1;
    }
    pvars->unk_26 = 1;
    return 0;
}
/* localdecomp:end func_L39_005718B8 */
