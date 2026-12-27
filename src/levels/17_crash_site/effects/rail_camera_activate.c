#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "names/variants/levels/17_crash_site/effects/rail_camera_activate.h"
#include "structs/crash_site_records.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L17_003C77C0 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x54];
    /* 0x054 */ vu0_v4 *matrix;
    /* 0x058 */ u8 unk_58[0x408];
} CrashSiteCameraRecord;
extern struct CameraInstanceTable *camera_instance_table;
__asm__(".extern D_L17_001DE884, 16");
extern CrashSiteCameraRecord camera_records_crash_site[];
extern s32 hero_state_type[];
extern struct PathTable *path_table[];
extern u8 hero_position[];
extern f32 vec_distance(void *, void *);
extern s32 spline_nearest(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void rail_camera_setup(struct RailCameraRecord2 *);

/* Activates a rail camera: takes over the current view's position and axes, picks which of the
   hero's splines to follow, stores segment lengths in its path, notes in mode 3 whether the
   camera is ahead of the hero along the path, and runs the setup. */
void rail_camera_activate(struct RailCameraRecord2 *camera) {
    struct CameraInstanceTableParams *params = camera_instance_table[camera->camera_instance_index].params;
    CrashSiteCameraRecord *view = &camera_records_crash_site[camera->unk_94];
    struct PathTable *path;
    struct PathTable *mode3_path;
    s32 i, next;
    vu0_v4 nearest, direction, to_camera;
    s32 segment;
    f32 offset;

    camera->unk_30 = view->matrix[3];
    camera->camera = view->matrix[0];
    camera->unk_10 = view->matrix[1];
    camera->unk_20 = view->matrix[2];
    camera->camera2 = camera->camera;
    if (hero_state_type[0] == 0x1A) params->alt_hero_path = 1;
    else params->alt_hero_path = 0;
    if (params->path >= 0) {
        path = path_table[params->path];
        for (i = 0; i < path->count; i++) {
            path->pts[i].w = vec_distance(&path->pts[i], &path->pts[(i + 1) % path->count]);
        }
    }
    params->camera_ahead = 0;
    if (params->unk_30 == 3) {
        mode3_path = path_table[params->path];
        segment = 0;
        offset = 0.0f;
        if (spline_nearest(mode3_path, hero_position, &nearest, &segment, &offset, 0, 20.0f, 1.0f, 0.0f) != 0) {
            next = segment + 1;
            if (next >= mode3_path->count) next = mode3_path->count - 1;
            vec_sub_ba(&direction, &mode3_path->pts[next], &mode3_path->pts[segment]);
            if (vec_length(&direction) != 0.0f && next != segment) {
                vec_set_length(&direction, &direction, 1.0f);
                vec_sub_ab(&to_camera, &camera->unk_30, hero_position);
                if (0.0f < vec3_dot(&to_camera, &direction)) params->camera_ahead = 1;
            }
        }
    }
    rail_camera_setup(camera);
}
/* localdecomp:end func_L17_003C77C0 */

/* localdecomp:start func_L17_003C7A18 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0xC];
} S_7A18_T;
typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ struct S_7A18_E *params;
} S_7A18_R;
typedef struct S_7A18_E {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 route;
    /* 0x28 */ u8 unk_28[0x14];
    /* 0x3C */ u8 alt_hero_path;
} S_7A18_E;
typedef struct {
    /* 0x00 */ u8 unk_00[0x7E];
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 unk_80[4];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 unk_86;
} S_7A18_O;
extern S_7A18_R *camera_instance_table_a;
__asm__(".extern D_L17_001DE884_a, 16");
extern struct Hero hero;
extern S_7A18_T *hero_route_table_crash_site;
/*
 * Checks whether a rail camera still applies: it stays while the hero's camera id matches and,
 * when it has a route, he is on that route's spline with no flag set. Otherwise its state is set
 * to 3 (probably to leave it).
 */
void rail_camera_check_exit(S_7A18_O *camera) {
    S_7A18_E *params = camera_instance_table_a[camera->unk_84].params;
    s32 hero_flag, hero_path;
    if (params->alt_hero_path) {
        hero_path = (s32)hero.zip_spline;
        hero_flag = hero.zipline_end_frames;
    } else {
        hero_path = (s32)hero.rail_spline;
        hero_flag = hero.rail_off_frames;
    }
    if (hero.camera_request == camera->unk_86) {
        if (params->route < 0) return;
        if (hero_path == hero_route_table_crash_site[params->route].unk_10 && hero_flag == 0) return;
    }
    camera->unk_7E = 3;
}
/* localdecomp:end func_L17_003C7A18 */
