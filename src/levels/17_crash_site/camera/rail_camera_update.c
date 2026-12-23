#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x20];
    s32 path;
    s32 route;
    s32 positions;
    s32 markers;
    s32 mode;
    s16 prepared;
    u8 p36[6];
    u8 alt_hero_path;
} E_3C6910;
typedef struct {
    u8 p0[0x1C];
    E_3C6910 *params;
} R_3C6910;
typedef struct {
    f32 x, y, z, w;
} PT_3C6910;
typedef struct {
    s32 count;
    u8 p4[0xC];
    PT_3C6910 pts[1];
} P_3C6910;
typedef struct {
    u8 p0[0x10];
    P_3C6910 *spline;
    u8 p14[0xC];
} T_3C6910;

extern R_3C6910 *D_L17_001DE884;
__asm__(".extern D_L17_001DE884, 16");
extern P_3C6910 *D_L17_0021CD80[];
extern T_3C6910 *D_L17_001DED10;
__asm__(".extern D_L17_001DED10, 16");
extern f32 D_L17_001DE708;
__asm__(".extern D_L17_001DE708, 4");
extern s32 func_L01_00476B98(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);

/* localdecomp:start func_L17_003C6910 */
/* Sets up a rail camera from its settings: initializes its spring parameters and, once for mode
   2, converts both marker splines so that each point holds the nearest segment on its path and
   the length travelled from the previous marker. */
void func_L17_003C6910(u8 *camera) {
    E_3C6910 *params = D_L17_001DE884[*(s16 *)(camera + 0x84)].params;
    u8 *g80, *gE0, *g00, *g30, *g100, *g150;
    u8 *s74;
    P_3C6910 *markers, *path, *route_markers, *route;
    s32 i, previous, segments, first_segment, j;
    vu0_v4 nearest;
    s32 segment;
    f32 t;

    g80 = *(u8 **)(camera + 0x70) + 0x80;
    *(s32 *)(g80 + 0x40) = 0;
    if (params->alt_hero_path) *(f32 *)(g80 + 0x4C) = D_L17_001DE708; else *(f32 *)(g80 + 0x4C) = 1.5f;
    if (params->mode == 3) *(f32 *)(g80 + 0x4C) = 0.5f;
    s74 = camera + 0x74;
    *(f32 *)(g80 + 0x48) = 0.20943952f;
    gE0 = *(u8 **)(camera + 0x70) + 0xE0;
    *(f32 *)(gE0 + 0x00) = 6.0f;
    *(f32 *)(gE0 + 0x04) = 0.5f;
    *(f32 *)(gE0 + 0x10) = 2.0f;
    g00 = *(u8 **)(camera + 0x70);
    qzero(g00);
    *(f32 *)(g00 + 0x14) = 0.175f;
    *(f32 *)(g00 + 0x20) = 0.0005f;
    *(s32 *)(g00 + 0x18) = 0;
    *(s16 *)(g00 + 0x1C) = 0;
    *(s32 *)(g00 + 0x24) = 0;
    *(f32 *)(g00 + 0x10) = 0.01f;
    g30 = *(u8 **)(camera + 0x70) + 0x30;
    *(f32 *)(g30 + 0x24) = 0.3f;
    *(f32 *)(g30 + 0x20) = 0.01f;
    *(f32 *)(g30 + 0x28) = 0.2f;
    *(s16 *)(g30 + 0x2C) = 0;
    qzero(g30);
    g100 = *(u8 **)(camera + 0x70);
    qzero(g100 + 0x120);
    qzero(g100 + 0x100);
    g100 += 0x100;
    *(f32 *)(g100 + 0x40) = 3.0f;
    *(f32 *)(g100 + 0x30) = 0.003f;
    *(f32 *)(g100 + 0x34) = 0.1f;
    *(f32 *)(g100 + 0x38) = 0.2f;
    *(s32 *)(g100 + 0x3C) = 0;
    g150 = *(u8 **)(camera + 0x70) + 0x150;
    *(s32 *)(g150 + 0x00) = 0;
    *(s32 *)(g150 + 0x04) = 0;
    *(s32 *)(g150 + 0x08) = 0;
    *(s32 *)(g150 + 0x0C) = 0;
    *(s32 *)(g150 + 0x10) = 1;
    if (params->mode == 2 && params->prepared == 0) {
        path = D_L17_0021CD80[params->path];
        route = D_L17_001DED10[params->route].spline;
        markers = D_L17_0021CD80[params->positions];
        route_markers = D_L17_0021CD80[params->markers];
        params->prepared = 1;
        for (i = 0; i < markers->count; i++) {
            func_L01_00476B98(path, &markers->pts[i], &nearest, &segment, &t, 0, 20.0f, 5.0f, 0.0f);
            *(f32 *)((u8 *)markers + (i << 4) + 16) = *(f32 *)((u8 *)markers + (i << 4) + 28);
            *(f32 *)((u8 *)markers + (i << 4) + 28) = (f32)segment;
        }
        for (i = 0, previous = markers->count - 1; i < markers->count; previous = i, i++) {
            first_segment = (s32)*(f32 *)((u8 *)markers + (previous << 4) + 28);
            segments = (s32)*(f32 *)((u8 *)markers + (i << 4) + 28) - first_segment;
            if (segments < 0) segments += path->count;
            t = 0.0f;
            /* The index uses i rather than j1, so the same segment length is added n times. */
            for (j = 0; j < segments; j++) t += *(f32 *)((u8 *)path + (((first_segment + i) % path->count) << 4) + 28);
            *(f32 *)((u8 *)markers + (i << 4) + 20) = t;
        }
        for (i = 0; i < route_markers->count; i++) {
            func_L01_00476B98(route, &route_markers->pts[i], &nearest, &segment, &t, 0, 20.0f, 5.0f, 0.0f);
            *(f32 *)((u8 *)route_markers + (i << 4) + 16) = *(f32 *)((u8 *)route_markers + (i << 4) + 28);
            *(f32 *)((u8 *)route_markers + (i << 4) + 28) = (f32)segment;
        }
        for (i = 0, previous = route_markers->count - 1; i < route_markers->count; previous = i, i++) {
            first_segment = (s32)*(f32 *)((u8 *)route_markers + (previous << 4) + 28);
            segments = (s32)*(f32 *)((u8 *)route_markers + (i << 4) + 28) - first_segment;
            if (segments < 0) segments += route->count;
            t = 0.0f;
            for (j = 0; j < segments; j++) t += *(f32 *)((u8 *)route + (((first_segment + i) % route->count) << 4) + 28);
            *(f32 *)((u8 *)route_markers + (i << 4) + 20) = t;
        }
    }
    *(s16 *)(s74 + 0xA) = 0;
}
/* localdecomp:end func_L17_003C6910 */

/* localdecomp:start func_L17_003C6DA0 */
extern u8 D_001A4BE0[];
extern s32 D_001D545C;
extern u8 D_L17_001E19E0[];
extern s32 func_L01_00476498(void *, void *, s32 *, f32 *, s32, f32);
extern f32 func_00382BC8(f32 *, f32, f32, f32, f32, f32);
extern f32 func_00382C58(void *, f32, f32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);

typedef struct {
    f32 look_ahead;
    u8 p4[0x1C];
    s32 path;
    s32 route;
    s32 positions;
    s32 markers;
    s32 mode;
    s16 prepared;
    s16 camera_ahead;
    f32 sample_distance;
    u8 alt_hero_path;
} CS_3C6DA0;
typedef union { vu0_q quad; f32 f[4]; } V_3C6DA0;
typedef struct { s32 count; s32 reserved[3]; V_3C6DA0 point[0]; } CP_3C6DA0;

/* Returns the record of view i, 0x460 bytes each. */
static inline u8 *cam_view(s32 view) { return D_L17_001E19E0 + view * 0x460; }

/* Per-frame update of a rail camera. Depending on its mode it follows the hero's progress along
   his spline proportionally, moves by timed markers, or tracks the nearest point on its path; it
   eases the position there with springs, then turns towards a point ahead of the hero and
   rebuilds the view axes. */
void func_L17_003C6DA0(u8 *camera_ptr) {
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
    CP_3C6DA0 **path_slot;
    CP_3C6DA0 *markers;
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
    CP_3C6DA0 *path0;
    f32 path_distance;
    f32 speed;
    f32 travelled;
    f32 target_distance;
    s32 last;
    s32 start;
    f32 marker_look_ahead;
    f32 sample_distance;
    CP_3C6DA0 *other_path;
    CP_3C6DA0 *look_path;
    f32 direction_length;
    f32 angle;
    u8 *camera = camera_ptr;
    u8 *cam_data = *(u8 **)(camera + 0x70);
    u8 *turn = cam_data + 0x30;
    u8 *motion = cam_data + 0x80;
    u8 *follow = cam_data + 0x150;
    CS_3C6DA0 *params;
    CP_3C6DA0 *hero_path;
    s32 hero_index;
    f32 hero_distance;
    params = (CS_3C6DA0 *)D_L17_001DE884[*(s16 *)(camera + 0x84)].params;
    look_ahead = params->look_ahead;
    angular_rate = 0.01f;
    position_rate = 0.01f;
    path_index = params->path;
    if (params->alt_hero_path) {
        u8 *hero = D_001A4BE0;
        hero_path = *(CP_3C6DA0 **)(hero + 0x690);
        hero_index = *(s32 *)(hero + 0x694);
        hero_distance = *(f32 *)(hero + 0x698);
    } else {
        u8 *hero = D_001A4BE0;
        hero_path = *(CP_3C6DA0 **)(hero + 0x5D0);
        hero_index = *(s32 *)(hero + 0x5D4);
        hero_distance = *(f32 *)(hero + 0x5D8);
    }
    mode = params->mode;
    if (mode == 0) {
        cursor_index = hero_index;
        cursor_distance = hero_distance;
        path_slot = (CP_3C6DA0 **)&D_L17_0021CD80[path_index];
        *(f32 *)(follow + 4) = hero_distance;
        *(s32 *)(follow + 0) = hero_index;
        func_L01_00476498(*path_slot, &desired, (s32 *)follow, (f32 *)(follow + 4), 0, 1.0f);
        *(vu0_q *)motion = *(vu0_q *)&desired;
        path0 = *path_slot;
        fraction = cursor_distance / hero_path->point[cursor_index].f[3];
        interpolation_distance = path0->point[cursor_index].f[3];
        interpolation_distance *= fraction;
        vec_sub_ab(&tangent, &path0->point[cursor_index + 1], &path0->point[cursor_index]);
        func_0038CF68(&point, &tangent, interpolation_distance);
        vec_add_ba(&interpolated, &path0->point[cursor_index], &point);
        *(f32 *)(camera + 0x30) = func_00382BC8((f32 *)cam_data, *(f32 *)(camera + 0x30), interpolated.x, 0.01f, 0.175f, 0.0f);
        *(f32 *)(camera + 0x34) = func_00382BC8((f32 *)(cam_data + 4), *(f32 *)(camera + 0x34), interpolated.y, 0.01f, 0.175f, 0.0f);
        *(f32 *)(camera + 0x38) = func_00382BC8((f32 *)(cam_data + 8), *(f32 *)(camera + 0x38), interpolated.z, 0.01f, 0.175f, 0.0f);
    } else if (mode == 2) {
        CP_3C6DA0 *path2;
        CP_3C6DA0 *route;
        CP_3C6DA0 *positions;
        path2 = (CP_3C6DA0 *)D_L17_0021CD80[params->path];
        route = (CP_3C6DA0 *)D_L17_001DED10[params->route].spline;
        positions = (CP_3C6DA0 *)D_L17_0021CD80[params->positions];
        markers = (CP_3C6DA0 *)D_L17_0021CD80[params->markers];
        previous = markers->count - 1;
        for (i = 0; i < markers->count; i++) {
            begin = (s32)markers->point[previous].f[3];
            end = (s32)markers->point[i].f[3];
            if (end < begin) {
                if (hero_index >= begin || hero_index < end) break;
            } else if (hero_index >= begin && hero_index < end) break;
            previous = i;
        }
        *(s32 *)(follow + 0x10) = i;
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
        func_L01_00476498(path2, &point, &selection_index, &selection_distance, 1, target_distance);
        speed = positions->point[previous].f[0];
        if (speed <= 0.0f) speed = 0.01f;
        else {
            angular_rate *= speed;
            speed *= 0.01f;
        }
        if (fabs_asm(*(f32 *)(cam_data + 0x10) - speed) < 0.00015f)
            *(f32 *)(cam_data + 0x10) = speed;
        else if (*(f32 *)(cam_data + 0x10) < speed)
            *(f32 *)(cam_data + 0x10) += 0.00015f;
        else
            *(f32 *)(cam_data + 0x10) -= 0.00015f;
        *(f32 *)(camera + 0x30) = func_00382BC8((f32 *)cam_data, *(f32 *)(camera + 0x30), point.x, *(f32 *)(cam_data + 0x10), 0.175f, 0.0f);
        *(f32 *)(camera + 0x34) = func_00382BC8((f32 *)(cam_data + 4), *(f32 *)(camera + 0x34), point.y, *(f32 *)(cam_data + 0x10), 0.175f, 0.0f);
        *(f32 *)(camera + 0x38) = func_00382BC8((f32 *)(cam_data + 8), *(f32 *)(camera + 0x38), point.z, *(f32 *)(cam_data + 0x10), 0.175f, 0.0f);
    } else {
        other_path = (CP_3C6DA0 *)D_L17_0021CD80[path_index];
        if (params->route < 0) {
            func_L01_00476B98(other_path, D_001A4BE0 + 0x80, &sampled, &cursor_index, &cursor_distance, 0, 20.0f, 1.0f, 0.0f);
            sample_distance = params->camera_ahead == 1 ? -(params->sample_distance * 4.0f) : params->sample_distance;
            func_L01_00476498(other_path, &sampled, &cursor_index, &cursor_distance, 1, sample_distance);
            *(vu0_q *)&desired = *(vu0_q *)&sampled;
        } else {
            sample_distance = params->sample_distance;
            advance_index = hero_index;
            advance_distance = hero_distance;
            func_L01_00476498(hero_path, &sampled, &advance_index, &advance_distance, 1, sample_distance);
            func_L01_00476B98(other_path, &sampled, &desired, &cursor_index, &cursor_distance, 0, 20.0f, 1.0f, 0.0f);
        }
        *(f32 *)(camera + 0x30) = func_00382BC8((f32 *)cam_data, *(f32 *)(camera + 0x30), desired.x, position_rate, 0.175f, 0.0f);
        *(f32 *)(camera + 0x34) = func_00382BC8((f32 *)(cam_data + 4), *(f32 *)(camera + 0x34), desired.y, position_rate, 0.175f, 0.0f);
        *(f32 *)(camera + 0x38) = func_00382BC8((f32 *)(cam_data + 8), *(f32 *)(camera + 0x38), desired.z, position_rate, 0.175f, 0.0f);
    }
    if (params->route < 0) {
        look_path = (CP_3C6DA0 *)D_L17_0021CD80[params->path];
        func_L01_00476B98(look_path, D_001A4BE0 + 0x80, &point, &cursor_index, &cursor_distance, 0, 20.0f, 1.0f, 0.0f);
        if (D_001D545C == 14 && params->mode == 0)
            func_L01_00476498(look_path, &tangent, &cursor_index, &cursor_distance, 0, look_ahead);
        else
            func_L01_00476498(look_path, &tangent, &cursor_index, &cursor_distance, 1, look_ahead);
        vec_sub_ba(&tangent, &tangent, &point);
        vec_add_ab(&point, D_001A4BE0 + 0x80, &tangent);
    } else {
        final_advance_index = hero_index;
        final_advance_distance = hero_distance;
        func_L01_00476498(hero_path, &point, &final_advance_index, &final_advance_distance, 1, look_ahead);
    }
    func_0038CF68(&eye_offset, cam_view(*(s32 *)(camera + 0x94)) + 0x20, *(f32 *)(motion + 0x4C));
    vec_add_ba(&sampled, &eye_offset, &point);
    vec_sub_ba(&direction, &sampled, camera + 0x30);
    {
        direction_length = func_0038CEA8(&direction);
        angle = 0.0f;
        if (direction_length != 0.0f) {
            func_0038CE20(&direction, &direction, 1.0f / direction_length);
            angle = 1.5707964f - func_0038D0C8(func_0038CE68(&direction, camera));
        }
        if (fabs_asm(*(f32 *)(turn + 0x20) - angular_rate) < 0.00015f)
            *(f32 *)(turn + 0x20) = angular_rate;
        else if (*(f32 *)(turn + 0x20) < angular_rate)
            *(f32 *)(turn + 0x20) += 0.00015f;
        else
            *(f32 *)(turn + 0x20) -= 0.00015f;
        smoothed_angle = func_00382C58(turn + 0x34, 0.0f, angle, *(f32 *)(turn + 0x20), 0.175f, 0.0f);
    }
    func_0038CE90(&tangent, &direction, camera + 0x40);
    func_0038D890(camera, camera + 0x40, &tangent, smoothed_angle);
    func_0038CF68(camera + 0x40, camera, 1.0f);
    func_0038CF68(camera, camera, 1.0f);
    func_0038CE90(camera + 0x10, camera, cam_view(*(s32 *)(camera + 0x94)) + 0x20);
    func_0038CF68(camera + 0x10, camera + 0x10, 1.0f);
    func_0038CE90(camera + 0x20, camera + 0x10, camera);
}
/* localdecomp:end func_L17_003C6DA0 */
