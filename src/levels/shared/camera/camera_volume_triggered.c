#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L02_003C5150 */
extern struct CameraTransform camera_transform_florana[];

extern struct LevelCameras *level_cameras_florana;
extern u8 *map_path_table[];
extern u8 hero_position[];
extern s32 hero_state_type[];
extern s32 hero_camera_request[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);
extern s32 point_in_polygon_xy(void *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraVolumeTriggeredCameraObject;


/* Returns 1 when the camera volume's conditions hold: the hero is in one of its cuboids, its
   cylinder, sphere or polygon, or a mission condition forces it. Returns 0 while the current
   camera object's +0x86 is set. */
s32 camera_volume_triggered(struct Moby *moby) {
    s32 force = 0;
    CameraVolumeTriggeredCameraObject *camera_object = ((struct CameraTransform *)((u8 *)camera_transform_florana + *(s32 *)&moby->prev_state * 0x460))->object;
    struct CameraVolumeTriggeredRecord *vars = level_cameras_florana[*(s16 *)&moby->bsphere_class.y].unk_1C;
    if (camera_object->unk_86) return 0;
    if (vars->unk_2C == 2 && hero_state_type[0] == 0x1A && vars->unk_2E > 0) force = 1;
    else if (vars->unk_2C == 4 && hero_camera_request[0] == 3) force = vars->unk_2E > 0;
    if (vars->cuboid_index >= 0 && (force || point_in_cuboid(hero_position, vars->cuboid_index, 0))) return 1;
    if (vars->cuboid_index2 >= 0 && (force || point_in_cuboid(hero_position, vars->cuboid_index2, 0))) return 1;
    if (vars->unk_10 >= 0 && (force || point_in_cylinder(hero_position, vars->unk_10))) return 1;
    if (vars->unk_08 >= 0 && (force || point_in_sphere(hero_position, vars->unk_08))) return 1;
    if (vars->map_path_index >= 0) {
        if (force || point_in_polygon_xy(hero_position, map_path_table[vars->map_path_index] + 16,
                                       *(s32 *)map_path_table[vars->map_path_index])) return 1;
    }
    return 0;
}
/* localdecomp:end func_L02_003C5150 */
