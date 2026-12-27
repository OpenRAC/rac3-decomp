#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "structs/crash_site_records.h"
#include "structs/hero.h"
#include "structs/shared_particles_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_system.h"

typedef struct {
    u8 unk_00[0x20];
    s32 path;
    s32 route;
    s32 positions;
    s32 markers;
    s32 mode;
    s16 prepared;
    u8 unk_36[6];
    u8 alt_hero_path;
} E_3C6910;
typedef struct {
    u8 unk_00[0x10];
    struct PathTable *spline;
    u8 unk_14[0xC];
} RailCameraRoute;

extern struct CameraInstanceTable *camera_instance_table;
__asm__(".extern D_L17_001DE884, 16");
extern struct PathTable *path_table[];
extern RailCameraRoute *hero_route_table_crash_site;
__asm__(".extern D_L17_001DED10, 16");
extern f32 rail_camera_alt_look_height;
__asm__(".extern D_L17_001DE708, 4");
extern s32 spline_nearest(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} RailCameraUpdateS74;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 segment2;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 segment;
} RailCameraUpdateMarkers;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 segment2;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 segment;
} RailCameraUpdateRouteMarkers;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} RailCameraUpdatePath;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} RailCameraUpdateRoute;






/* localdecomp:start func_L17_003C6910 */
/* Sets up a rail camera from its settings: initializes its spring parameters and, once for mode
   2, converts both marker splines so that each point holds the nearest segment on its path and
   the length travelled from the previous marker. */
void rail_camera_setup(struct RailCameraRecord2 *camera) {
    E_3C6910 *params = (E_3C6910 *)camera_instance_table[camera->camera_instance_index].params;
    struct RailCameraSetupRecord4 *g80;
    struct RailCameraSetupRecord5 *gE0;
    struct RailCameraSetupRecord *g00;
    struct RailCameraSetupRecord3 *g30;
    struct RailCameraSetupG100 *g100;
    struct RailCameraSetupRecord2 *g150;
    RailCameraUpdateS74 *s74;
    struct PathTable *markers, *path, *route_markers, *route;
    s32 i, previous, segments, first_segment, j;
    vu0_v4 nearest;
    s32 segment;
    f32 t;

    g80 = (u8 *)camera->unk_70 + 0x80;
    g80->unk_40 = 0;
    if (params->alt_hero_path) g80->unk_4C = rail_camera_alt_look_height; else g80->unk_4C = 1.5f;
    if (params->mode == 3) g80->unk_4C = 0.5f;
    s74 = camera->unk_74;
    g80->unk_48 = 0.20943952f;
    gE0 = (u8 *)camera->unk_70 + 0xE0;
    gE0->unk_00 = 6.0f;
    gE0->unk_04 = 0.5f;
    gE0->unk_10 = 2.0f;
    g00 = camera->unk_70;
    qzero(g00);
    g00->unk_14 = 0.175f;
    g00->unk_20 = 0.0005f;
    g00->unk_18 = 0;
    g00->unk_1C = 0;
    g00->unk_24 = 0;
    g00->unk_10 = 0.01f;
    g30 = (u8 *)camera->unk_70 + 0x30;
    g30->unk_24 = 0.3f;
    g30->unk_20 = 0.01f;
    g30->unk_28 = 0.2f;
    g30->unk_2C = 0;
    qzero(g30);
    g100 = camera->unk_70;
    qzero((u8 *)g100 + 0x120);
    qzero((u8 *)g100 + 0x100);
    g100 = (struct RailCameraSetupG100 *)((u8 *)g100 + 0x100);
    g100->unk_40 = 3.0f;
    g100->unk_30 = 0.003f;
    g100->unk_34 = 0.1f;
    g100->unk_38 = 0.2f;
    g100->unk_3C = 0;
    g150 = (u8 *)camera->unk_70 + 0x150;
    g150->unk_00 = 0;
    g150->unk_04 = 0;
    g150->unk_08 = 0;
    g150->unk_0C = 0;
    g150->unk_10 = 1;
    if (params->mode == 2 && params->prepared == 0) {
        path = path_table[params->path];
        route = hero_route_table_crash_site[params->route].spline;
        markers = path_table[params->positions];
        route_markers = path_table[params->markers];
        params->prepared = 1;
        for (i = 0; i < markers->count; i++) {
            spline_nearest(path, &((struct Vec4f *)&markers->pts)[i], &nearest, &segment, &t, 0, 20.0f, 5.0f, 0.0f);
            ((RailCameraUpdateMarkers *)((u8 *)markers + (i << 4)))->segment2 = ((RailCameraUpdateMarkers *)((u8 *)markers + (i << 4)))->segment;
            ((RailCameraUpdateMarkers *)((u8 *)markers + (i << 4)))->segment = (f32)segment;
        }
        for (i = 0, previous = markers->count - 1; i < markers->count; previous = i, i++) {
            first_segment = (s32)*(f32 *)((u8 *)markers + (previous << 4) + 28);
            segments = (s32)*(f32 *)((u8 *)markers + (i << 4) + 28) - first_segment;
            if (segments < 0) segments += path->count;
            t = 0.0f;
            /* The index uses i rather than j1, so the same segment length is added n times. */
            for (j = 0; j < segments; j++) t += ((RailCameraUpdatePath *)((u8 *)path + (((first_segment + i) % path->count) << 4)))->unk_1C;
            ((RailCameraUpdateMarkers *)((u8 *)markers + (i << 4)))->unk_14 = t;
        }
        for (i = 0; i < route_markers->count; i++) {
            spline_nearest(route, &((struct Vec4f *)&route_markers->pts)[i], &nearest, &segment, &t, 0, 20.0f, 5.0f, 0.0f);
            ((RailCameraUpdateRouteMarkers *)((u8 *)route_markers + (i << 4)))->segment2 = ((RailCameraUpdateRouteMarkers *)((u8 *)route_markers + (i << 4)))->segment;
            ((RailCameraUpdateRouteMarkers *)((u8 *)route_markers + (i << 4)))->segment = (f32)segment;
        }
        for (i = 0, previous = route_markers->count - 1; i < route_markers->count; previous = i, i++) {
            first_segment = (s32)*(f32 *)((u8 *)route_markers + (previous << 4) + 28);
            segments = (s32)*(f32 *)((u8 *)route_markers + (i << 4) + 28) - first_segment;
            if (segments < 0) segments += route->count;
            t = 0.0f;
            for (j = 0; j < segments; j++) t += ((RailCameraUpdateRoute *)((u8 *)route + (((first_segment + i) % route->count) << 4)))->unk_1C;
            ((RailCameraUpdateRouteMarkers *)((u8 *)route_markers + (i << 4)))->unk_14 = t;
        }
    }
    s74->unk_0A = 0;
}
/* localdecomp:end func_L17_003C6910 */

/* localdecomp:start func_L17_003C6DA0 */
extern struct Hero hero;
extern s32 level_current;
extern u8 camera_view_blocks[];
extern s32 spline_advance(void *, void *, s32 *, f32 *, s32, f32);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
extern f32 camera_angle_spring(void *, f32, f32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);

typedef struct {
    f32 look_ahead;
    u8 unk_04[0x1C];
    s32 path;
    s32 route;
    s32 positions;
    s32 markers;
    s32 mode;
    s16 prepared;
    s16 camera_ahead;
    f32 sample_distance;
    u8 alt_hero_path;
} RailCameraParams;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
} RailCameraUpdateTurn;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ f32 unk_4C;
} RailCameraUpdateMotion;


typedef union {
    vu0_q quad;
    f32 f[4];
} RailCameraPoint;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 reserved[3];
    /* 0x10 */ RailCameraPoint point[0];
} RailCameraPath;

/* Returns the record of view i, 0x460 bytes each. */
static inline u8 *cam_view(s32 view) { return camera_view_blocks + view * 0x460; }

/* Per-frame update of a rail camera. Depending on its mode it follows the hero's progress along
   his spline proportionally, moves by timed markers, or tracks the nearest point on its path; it
   eases the position there with springs, then turns towards a point ahead of the hero and
   rebuilds the view axes. */
void rail_camera_update(u8 *camera_ptr) {
    vu0_v4 desired;
    vu0_v4 eye_offset;
    vu0_v4 direction;
    vu0_v4 sampled;
    vu0_v4 point;
    vu0_v4 tangent;
    vu0_v4 interpolated;
    s32 selection_index;
    f32 selection_distance;
    s32 cursor_index;
    f32 cursor_distance;
    s32 advance_index;
    f32 advance_distance;
    s32 final_advance_index;
    f32 final_advance_distance;
    RailCameraPath **path_slot;
    RailCameraPath *markers;
    f32 look_ahead;
    f32 angular_rate;
    f32 position_rate;
    f32 segment_length;
    f32 duration;
    f32 smoothed_angle;
    s32 path_index;
    s32 mode;
    s32 i;
    s32 previous;
    s32 begin;
    s32 end;
    s32 steps;
    f32 interpolation_distance;
    f32 fraction;
    RailCameraPath *path0;
    f32 path_distance;
    f32 speed;
    f32 travelled;
    f32 target_distance;
    s32 last;
    s32 start;
    f32 marker_look_ahead;
    f32 sample_distance;
    RailCameraPath *other_path;
    RailCameraPath *look_path;
    f32 direction_length;
    f32 angle;
    struct RailCameraRecord *camera = camera_ptr;
    struct CameraScriptedRecord2 *cam_data = camera->cam_data;
    u8 *turn = cam_data->unk_30;
    RailCameraUpdateMotion *motion = &cam_data->position;
    struct RailCameraFollow *follow = (u8 *)cam_data + 0x150;
    RailCameraParams *params;
    RailCameraPath *hero_path;
    s32 hero_index;
    f32 hero_distance;
    params = (RailCameraParams *)camera_instance_table[camera->camera_instance_index].params;
    look_ahead = params->look_ahead;
    angular_rate = 0.01f;
    position_rate = 0.01f;
    path_index = params->path;
    if (params->alt_hero_path) {
        struct Hero *ratchet = &hero;
        hero_path = ratchet->zip_spline;
        hero_index = ratchet->zip_segment;
        hero_distance = ratchet->zip_position;
    } else {
        struct Hero *ratchet = &hero;
        hero_path = ratchet->rail_spline;
        hero_index = ratchet->rail_segment;
        hero_distance = ratchet->rail_segment_distance;
    }
    mode = params->mode;
    if (mode == 0) {
        cursor_index = hero_index;
        cursor_distance = hero_distance;
        path_slot = (RailCameraPath **)&path_table[path_index];
        follow->hero_distance = hero_distance;
        follow->node = hero_index;
        spline_advance(*path_slot, &desired, (s32 *)follow, &follow->hero_distance, 0, 1.0f);
        *(vu0_q *)motion = *(vu0_q *)&desired;
        path0 = *path_slot;
        fraction = cursor_distance / hero_path->point[cursor_index].f[3];
        interpolation_distance = path0->point[cursor_index].f[3];
        interpolation_distance *= fraction;
        vec_sub_ab(&tangent, &path0->point[cursor_index + 1], &path0->point[cursor_index]);
        vec_set_length(&point, &tangent, interpolation_distance);
        vec_add_ba(&interpolated, &path0->point[cursor_index], &point);
        camera->unk_30.x = camera_spring((f32 *)cam_data, camera->unk_30.x, interpolated.x, 0.01f, 0.175f, 0.0f);
        camera->unk_30.y = camera_spring((f32 *)(cam_data->velocity), camera->unk_30.y, interpolated.y, 0.01f, 0.175f, 0.0f);
        camera->unk_30.z = camera_spring((f32 *)(cam_data->velocity2), camera->unk_30.z, interpolated.z, 0.01f, 0.175f, 0.0f);
    } else if (mode == 2) {
        RailCameraPath *path2;
        RailCameraPath *route;
        RailCameraPath *positions;
        path2 = (RailCameraPath *)path_table[params->path];
        route = (RailCameraPath *)hero_route_table_crash_site[params->route].spline;
        positions = (RailCameraPath *)path_table[params->positions];
        markers = (RailCameraPath *)path_table[params->markers];
        previous = markers->count - 1;
        for (i = 0; i < markers->count; i++) {
            begin = (s32)markers->point[previous].f[3];
            end = (s32)markers->point[i].f[3];
            if (end < begin) {
                if (hero_index >= begin || hero_index < end) break;
            } else if (hero_index >= begin && hero_index < end) break;
            previous = i;
        }
        follow->unk_10 = i;
        path_distance = 0.0f;
        last = markers->count - 1;
        previous = (i + last) % markers->count;
        duration = markers->point[i].f[1];
        segment_length = positions->point[i].f[1];
        marker_look_ahead = markers->point[previous].f[0];
        if (marker_look_ahead != 0.0f) look_ahead = marker_look_ahead;
        start = (s32)markers->point[previous].f[3];
        steps = hero_index - start;
        if (steps < 0) steps += route->count;
        for (i = 0; i < steps; i++)
            path_distance += route->point[(start + i) % route->count].f[3];
        path_distance += hero_distance;
        travelled = path_distance / duration;
        target_distance = segment_length * travelled;
        selection_index = (s32)positions->point[previous].f[3];
        selection_distance = 0.0f;
        spline_advance(path2, &point, &selection_index, &selection_distance, 1, target_distance);
        speed = positions->point[previous].f[0];
        if (speed <= 0.0f) speed = 0.01f;
        else {
            angular_rate *= speed;
            speed *= 0.01f;
        }
        if (fabs_asm(cam_data->accel - speed) < 0.00015f)
            cam_data->accel = speed;
        else if (cam_data->accel < speed)
            cam_data->accel += 0.00015f;
        else
            cam_data->accel -= 0.00015f;
        camera->unk_30.x = camera_spring((f32 *)cam_data, camera->unk_30.x, point.x, cam_data->accel, 0.175f, 0.0f);
        camera->unk_30.y = camera_spring((f32 *)(cam_data->velocity), camera->unk_30.y, point.y, cam_data->accel, 0.175f, 0.0f);
        camera->unk_30.z = camera_spring((f32 *)(cam_data->velocity2), camera->unk_30.z, point.z, cam_data->accel, 0.175f, 0.0f);
    } else {
        other_path = (RailCameraPath *)path_table[path_index];
        if (params->route < 0) {
            spline_nearest(other_path, &hero.pos, &sampled, &cursor_index, &cursor_distance, 0, 20.0f, 1.0f, 0.0f);
            sample_distance = params->camera_ahead == 1 ? -(params->sample_distance * 4.0f) : params->sample_distance;
            spline_advance(other_path, &sampled, &cursor_index, &cursor_distance, 1, sample_distance);
            desired = sampled;
        } else {
            sample_distance = params->sample_distance;
            advance_index = hero_index;
            advance_distance = hero_distance;
            spline_advance(hero_path, &sampled, &advance_index, &advance_distance, 1, sample_distance);
            spline_nearest(other_path, &sampled, &desired, &cursor_index, &cursor_distance, 0, 20.0f, 1.0f, 0.0f);
        }
        camera->unk_30.x = camera_spring((f32 *)cam_data, camera->unk_30.x, desired.x, position_rate, 0.175f, 0.0f);
        camera->unk_30.y = camera_spring((f32 *)(cam_data->velocity), camera->unk_30.y, desired.y, position_rate, 0.175f, 0.0f);
        camera->unk_30.z = camera_spring((f32 *)(cam_data->velocity2), camera->unk_30.z, desired.z, position_rate, 0.175f, 0.0f);
    }
    if (params->route < 0) {
        look_path = (RailCameraPath *)path_table[params->path];
        spline_nearest(look_path, &hero.pos, &point, &cursor_index, &cursor_distance, 0, 20.0f, 1.0f, 0.0f);
        if (level_current == 14 && params->mode == 0)
            spline_advance(look_path, &tangent, &cursor_index, &cursor_distance, 0, look_ahead);
        else
            spline_advance(look_path, &tangent, &cursor_index, &cursor_distance, 1, look_ahead);
        vec_sub_ba(&tangent, &tangent, &point);
        vec_add_ab(&point, &hero.pos, &tangent);
    } else {
        final_advance_index = hero_index;
        final_advance_distance = hero_distance;
        spline_advance(hero_path, &point, &final_advance_index, &final_advance_distance, 1, look_ahead);
    }
    vec_set_length(&eye_offset, cam_view(camera->view) + 0x20, motion->unk_4C);
    vec_add_ba(&sampled, &eye_offset, &point);
    vec_sub_ba(&direction, &sampled, &camera->unk_30);
    {
        direction_length = vec_length(&direction);
        angle = 0.0f;
        if (direction_length != 0.0f) {
            vec_scale(&direction, &direction, 1.0f / direction_length);
            angle = 1.5707964f - fast_asin(vec3_dot(&direction, camera));
        }
        if (fabs_asm(((RailCameraUpdateTurn *)turn)->unk_20 - angular_rate) < 0.00015f)
            ((RailCameraUpdateTurn *)turn)->unk_20 = angular_rate;
        else if (((RailCameraUpdateTurn *)turn)->unk_20 < angular_rate)
            ((RailCameraUpdateTurn *)turn)->unk_20 += 0.00015f;
        else
            ((RailCameraUpdateTurn *)turn)->unk_20 -= 0.00015f;
        smoothed_angle = camera_angle_spring(turn + 0x34, 0.0f, angle, ((RailCameraUpdateTurn *)turn)->unk_20, 0.175f, 0.0f);
    }
    vec3_cross(&tangent, &direction, &camera->unk_40);
    vec_rotate_axis(camera, &camera->unk_40, &tangent, smoothed_angle);
    vec_set_length(&camera->unk_40, camera, 1.0f);
    vec_set_length(camera, camera, 1.0f);
    vec3_cross(&camera->unk_10, camera, cam_view(camera->view) + 0x20);
    vec_set_length(&camera->unk_10, &camera->unk_10, 1.0f);
    vec3_cross(camera->unk_20, &camera->unk_10, camera);
}
/* localdecomp:end func_L17_003C6DA0 */
