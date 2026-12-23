#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x50];
    u8 *p50;
    u8 pad54[0x460 - 0x54];
} Ent_003C5150;
typedef struct {
    u8 pad0[0x1C];
    u8 *st;
} LevelCameraVolumeEntry;

/* localdecomp:start func_L02_003C5150 */
extern Ent_003C5150 camera_transform_florana[];

extern LevelCameraVolumeEntry *level_cameras_florana;
extern u8 *map_path_table[];
extern u8 hero_position[];
extern s32 hero_state_type[];
extern s32 hero_camera_request[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);
extern s32 point_in_polygon_xy(void *, void *, s32);

/* Returns 1 when the camera volume's conditions hold: the hero is in one of its cuboids, its
   cylinder, sphere or polygon, or a mission condition forces it. Returns 0 while the current
   camera object's +0x86 is set. */
s32 camera_volume_triggered(u8 *moby) {
    s32 force = 0;
    u8 *camera_object = ((Ent_003C5150 *)((u8 *)camera_transform_florana + *(s32 *)(moby + 0x94) * 0x460))->p50;
    u8 *vars = level_cameras_florana[*(s16 *)(moby + 0x84)].st;
    if (*(s16 *)(camera_object + 0x86)) return 0;
    if (*(s16 *)(vars + 0x2C) == 2 && hero_state_type[0] == 0x1A && *(s16 *)(vars + 0x2E) > 0) force = 1;
    else if (*(s16 *)(vars + 0x2C) == 4 && hero_camera_request[0] == 3) force = *(s16 *)(vars + 0x2E) > 0;
    if (*(s32 *)(vars + 0xC) >= 0 && (force || point_in_cuboid(hero_position, *(s32 *)(vars + 0xC), 0))) return 1;
    if (*(s32 *)(vars + 0x4C) >= 0 && (force || point_in_cuboid(hero_position, *(s32 *)(vars + 0x4C), 0))) return 1;
    if (*(s32 *)(vars + 0x10) >= 0 && (force || point_in_cylinder(hero_position, *(s32 *)(vars + 0x10)))) return 1;
    if (*(s32 *)(vars + 8) >= 0 && (force || point_in_sphere(hero_position, *(s32 *)(vars + 8)))) return 1;
    if (*(s32 *)(vars + 0x14) >= 0) {
        if (force || point_in_polygon_xy(hero_position, map_path_table[*(s32 *)(vars + 0x14)] + 16,
                                       *(s32 *)map_path_table[*(s32 *)(vars + 0x14)])) return 1;
    }
    return 0;
}
/* localdecomp:end func_L02_003C5150 */
