#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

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
    s32 sphere;
    s32 cuboid;
    s32 cylinder;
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

/* localdecomp:start func_L39_005718B8 */
extern CameraVolumeViewSlotMp mp_game_cameras[];
extern CameraVolumeRecordMp *level_cameras_mp;
extern CameraVolumeCuboidMp *mp_level_cuboids;
extern f32 vec_distance_xy(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);

/* Tests whether a volume camera should be active: returns 1 when the current camera is the
   follow camera and the hero is inside the cuboid, cylinder or sphere named in the camera's
   settings. In state 0x64 the hero also counts when within 3 units horizontally of it. */
s32 camera_volume_hero_inside_mp(u8 *camera_object)
{
    CameraVolumeSettingsMp *pvars = level_cameras_mp[*(s16 *)(camera_object + 0x84)].info;
    u8 *camera = (u8 *)((s32)mp_game_cameras + *(s32 *)(camera_object + 0x94) * 0x460);
    u8 *current = *(u8 **)(camera + 0x50);
    u8 *follow_data = *(u8 **)(current + 0x70);
    u8 *follow_move = follow_data + 0x180;
    u8 *follow_turn = follow_data + 0x1E0;
    u8 *hero_copy = camera + 0x150;
    s32 ratchet_state;

    if (*(s16 *)(current + 0x86) != 0) return 0;
    if (pvars->x4A != 0) return 0;
    if (pvars->x34 != 0) {
        if (__builtin_fabsf(*(f32 *)(follow_move + 0x34)) > 0.01f) return 0;
        if (__builtin_fabsf(*(f32 *)(follow_turn + 8)) > 0.01f) return 0;
    }
    ratchet_state = *(s32 *)(hero_copy + 0x100);
    if ((u32)(ratchet_state - 0x64) >= 2 && *(f32 *)(hero_copy + 0x110) > 0.020000001f) return 0;
    if (pvars->cuboid >= 0) {
        if (*(s32 *)(hero_copy + 0x100) == 0x64 && vec_distance_xy(hero_copy + 0x40, &mp_level_cuboids[pvars->cuboid].pos) < 3.0f) return 1;
        if (point_in_cuboid(hero_copy + 0x40, pvars->cuboid, 0)) return 1;
    }
    if (pvars->cylinder >= 0) {
        if (*(s32 *)(hero_copy + 0x100) == 0x64 && vec_distance_xy(hero_copy + 0x40, &mp_level_cuboids[pvars->cylinder].pos) < 3.0f) return 1;
        if (point_in_cylinder(hero_copy + 0x40, pvars->cylinder)) return 1;
    }
    if (pvars->sphere >= 0) {
        if (*(s32 *)(hero_copy + 0x100) == 0x64 && vec_distance_xy(hero_copy + 0x40, &mp_level_cuboids[pvars->sphere].pos) < 3.0f) return 1;
        if (point_in_sphere(hero_copy + 0x40, pvars->sphere)) return 1;
    }
    pvars->x26 = 1;
    return 0;
}
/* localdecomp:end func_L39_005718B8 */
