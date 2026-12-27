#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"
#include "structs/vehicles_types.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"


/* localdecomp:start func_L09_00407208 */
#include "vu0.h"

__asm__(".extern D_L09_001DF884, 16");
extern u8 *camera_classes_tyhrranosis;

extern struct CameraTransform camera_transform_tyhrranosis[];
extern vu0_v4 vehicle_camera_offset_class_107e[];
extern vu0_v4 vehicle_camera_offsets[];
extern u8 coll_result[];
extern f32 vehicle_camera_look_height_class_107e;
__asm__(".extern D_L09_001DF790, 8");
extern f32 vehicle_camera_look_heights[] __attribute__((section(".sdata")));
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec_length_xy(void *);
extern void vec3_cross(void *, void *, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x124];
    /* 0x124 */ s16 unk_124;
} VehicleCamera2VarsMotion;


/* Sets up the vehicle camera: reads the followed vehicle's class to choose the follow offset and
   look height, places the camera behind it clear of walls, and aims it. */
void vehicle_camera_init(struct VehicleCameraRecord *camera) {
    s32 player;
    struct CameraTransform *view;
    struct VehicleCameraCamData *cam_data;
    VehicleCameraShared *cam_table;
    struct VehicleCameraOffset *offset;
    struct Moby *target;
    struct DamageRecord *record;
    struct CollResult *hit;
    u8 *target_up;
    u8 *vehicle;
    s32 type;
    f32 *look_height;
    vu0_v4 basis[4];
    vu0_v4 delta;
    vu0_v4 eye;
    vu0_v4 up;

    player = camera->player;
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    view = &camera_transform_tyhrranosis[player];
    cam_data = camera->cam_data;
    look_height = (f32 *)&cam_data->unk_80[16];
    cam_table = ((CameraClassesTyhrranosiEntry *)camera_classes_tyhrranosis)[camera->unk_84].cam_table;
    cam_data->unk_94 = 0;
    cam_data->unk_98 = 0;
    cam_table->unk_A0[player] = 90.0f;
    offset = &cam_data->offset;
    qzero(&cam_data->offset);
    offset->length = 0.0f;
    *look_height = 0.0f;
    vehicle = view->vehicle;
    if (vehicle != 0) {
        target = vehicle;
        cam_table->unk_20[player] = target;
        type = target->oclass;
        if (type == 0x107E) {
            struct VehicleCamera2Vars *vars = target->pvar;
            *(vu0_v4 *)&up = vars->dir;
            cam_data->offset = vehicle_camera_offset_class_107e[0];
            vec_rotate_by_matrix(offset, offset, &vars->unk_2D0);
            *look_height = vehicle_camera_look_height_class_107e;
            offset->length = vec_length(offset);
        } else if (type == 0x1A17) {
            cam_table->unk_20[player] = target;
            cam_data->offset.x = 7.0f;
            *(s32 *)&offset->unk_00.y = 0;
            offset->unk_00.z = 2.5f;
            offset->unk_00.w = 1.0f;
            *look_height = 1.8f;
            offset->length = vec_length(offset);
        } else if (type == 0x107C) {
            struct VehicleCamera2Vars *vars = target->pvar;
            cam_table->unk_20[player] = target;
            cam_data->offset = vehicle_camera_offsets[((VehicleCamera2VarsMotion *)vars->motion)->unk_124];
            *look_height = vehicle_camera_look_heights[((VehicleCamera2VarsMotion *)vars->motion)->unk_124];
            offset->length = vec_length(offset);
        }
    } else {
        target = view->frame;
    }
    vec_scale(&basis[0], target->matrix, -1.0f);
    vec_scale(&basis[1], &target->matrix[1], -1.0f);
    target_up = &target->matrix[2];
    basis[2] = *(vu0_v4 *)target_up;
    basis[3] = target->position;
    cam_table->unk_E0[player] = target->position.z;
    cam_table->unk_F0[player] = 0;
    vec4_transform(&camera->prev_pos, offset, basis);
    qzero(&eye);
    record = moby_damage_record(target);
    if (record != 0) {
        vec_scale(&eye, target_up, record->aim_height);
    }
    vec_add_ab(&eye, &eye, &target->position);
    if (coll_line(&eye, &camera->prev_pos, 4, 0, 0) != 0) {
        hit = coll_result;
        if (hit->moby == 0 || hit->moby->oclass == 0x1AD6) {
            vec_sub_ba(&delta, &eye, &hit->pos);
            vec_set_length(&up, &delta, 0.02f);
            vec_add_ab(&camera->prev_pos, &hit->pos, &up);
        }
    }
    if (coll_sphere_push(&camera->prev_pos, 4, 0, 0.15f) != 0) {
        struct CollResult *push_hit = coll_result;
        if (push_hit->moby == 0 || push_hit->moby->oclass == 0x1AD6) {
            camera->prev_pos = push_hit->corrected;
        }
    }
    vec_sub_ba(offset, &camera->prev_pos, &target->position);
    offset->length = vec_length_xy(offset);
    delta = target->position;
    delta.z = delta.z + *look_height;
    vec_sub_ba(camera, &delta, &camera->prev_pos);
    vec_set_length(camera, camera, 1.0f);
    vec3_cross(&camera->unk_10, camera, &up);
    vec_set_length(&camera->unk_10, &camera->unk_10, 1.0f);
    vec3_cross(camera->unk_20, &camera->unk_10, camera);
    cam_table->unk_40[player] = 0;
    cam_table->unk_50[player] = 0;
}
/* localdecomp:end func_L09_00407208 */

/* localdecomp:start func_L09_00407618 */
extern void vehicle_camera_init(struct VehicleCameraRecord *);
/* Initializes the vehicle camera and clears its halfword. */
void vehicle_camera_enter(struct VehicleCameraRecord *camera) {
    vehicle_camera_init(camera);
    camera->unk_7E = 0;
}
/* localdecomp:end func_L09_00407618 */
