#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/camera.h"
#include "structs/camera_types.h"


/* localdecomp:start func_L39_00570BA8 */
extern struct GameCamera mp_game_cameras_us[];
extern struct LevelCamerasMp *level_cameras_mp_us;
extern CameraVolumeCuboidMp *level_cuboids_mp_us;
extern f32 vec_distance_xy_us(void *, void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);


/* Returns 1 when the entity's owner is idle and the entity is at one of up to three listed points
 * (by cuboid, sphere or cylinder test), else 0 and sets a mark byte. */
s32 camera_volume_hero_inside_mp_us(struct CameraVolumeHeroInsideRecord *a)
{
    CameraVolumeSettingsMp *p = (CameraVolumeSettingsMp *)level_cameras_mp_us[a->level_cameras_index].info;
    u8 *ent = (u8 *)((s32)mp_game_cameras_us + a->unk_94 * 0x460);
    struct CameraVolumeHeroInsideCurrent *owner = ((CameraVolumeHeroInsideMpCamera *)ent)->owner;
    u8 *sub = owner->follow_data;
    CameraVolumeHeroInsideMpFollowMove *move = sub + 0x180;
    CameraVolumeHeroInsideMpFollowTurn *rot = sub + 0x1E0;
    struct CameraVolumeHeroInsideVars *st = ent + 0x150;
    s32 mode;

    if (owner->unk_86 != 0) return 0;
    if (p->unk_4A != 0) return 0;
    if (p->unk_34 != 0) {
        if (__builtin_fabsf(move->unk_34) > 0.01f) return 0;
        if (__builtin_fabsf(rot->unk_08) > 0.01f) return 0;
    }
    mode = st->mode;
    if ((u32)(mode - 0x64) >= 2 && st->unk_110 > 0.0166666675f) return 0;
    if (p->level_cuboids_index2 >= 0) {
        if (st->mode == 0x64 && vec_distance_xy_us(&st->unk_00[64], &level_cuboids_mp_us[p->level_cuboids_index2].pos) < 3.0f) return 1;
        if (point_in_cuboid_us(&st->unk_00[64], p->level_cuboids_index2, 0)) return 1;
    }
    if (p->level_cuboids_index3 >= 0) {
        if (st->mode == 0x64 && vec_distance_xy_us(&st->unk_00[64], &level_cuboids_mp_us[p->level_cuboids_index3].pos) < 3.0f) return 1;
        if (point_in_cylinder(&st->unk_00[64], p->level_cuboids_index3)) return 1;
    }
    if (p->level_cuboids_index >= 0) {
        if (st->mode == 0x64 && vec_distance_xy_us(&st->unk_00[64], &level_cuboids_mp_us[p->level_cuboids_index].pos) < 3.0f) return 1;
        if (point_in_sphere(&st->unk_00[64], p->level_cuboids_index)) return 1;
    }
    p->unk_26 = 1;
    return 0;
}
/* localdecomp:end func_L39_00570BA8 */
