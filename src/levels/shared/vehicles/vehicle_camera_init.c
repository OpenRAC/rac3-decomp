#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x20];
    u8 *a20[4];
    u8 pad30[0x10];
    s32 a40[4];
    s32 a50[4];
    u8 pad60[0x40];
    f32 aA0[4];
    u8 padB0[0x30];
    f32 aE0[4];
    s32 aF0[4];
} VehicleCameraData;
typedef struct {
    u8 pad0[0x240];
    u8 *a240;
    u8 *a244;
    u8 pad248[0x218];
} VehicleCameraView;

/* localdecomp:start func_L09_00407208 */
#include "vu0.h"

__asm__(".extern D_L09_001DF884, 16");
extern u8 *camera_classes_tyhrranosis;

extern VehicleCameraView camera_transform_tyhrranosis[];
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
extern u8 *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec_length_xy(void *);
extern void vec3_cross(void *, void *, void *);

/* Sets up the vehicle camera: reads the followed vehicle's class to choose the follow offset and
   look height, places the camera behind it clear of walls, and aims it. */
void vehicle_camera_init(u8 *camera) {
    s32 player;
    VehicleCameraView *view;
    u8 *cam_data;
    VehicleCameraData *cam_table;
    u8 *offset;
    u8 *target;
    u8 *record;
    u8 *hit;
    u8 *target_up;
    u8 *vehicle;
    s32 type;
    f32 *look_height;
    vu0_v4 basis[4];
    vu0_v4 delta;
    vu0_v4 eye;
    vu0_v4 up;

    player = *(s32 *)(camera + 0x94);
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    view = &camera_transform_tyhrranosis[player];
    cam_data = *(u8 **)(camera + 0x70);
    look_height = (f32 *)(cam_data + 0x90);
    cam_table = *(VehicleCameraData **)(camera_classes_tyhrranosis + *(s16 *)(camera + 0x84) * 0x20 + 0x1C);
    *(s32 *)(cam_data + 0x94) = 0;
    *(s32 *)(cam_data + 0x98) = 0;
    cam_table->aA0[player] = 90.0f;
    offset = cam_data + 0x70;
    qzero(cam_data + 0x70);
    *(f32 *)(offset + 0x10) = 0.0f;
    *look_height = 0.0f;
    vehicle = view->a244;
    if (vehicle != 0) {
        target = vehicle;
        cam_table->a20[player] = target;
        type = *(s16 *)(target + 0xAA);
        if (type == 0x107E) {
            u8 *vars = *(u8 **)(target + 0x68);
            *(vu0_v4 *)&up = *(vu0_v4 *)(vars + 0x3C0);
            *(vu0_v4 *)(cam_data + 0x70) = vehicle_camera_offset_class_107e[0];
            vec_rotate_by_matrix(offset, offset, vars + 0x2D0);
            *look_height = vehicle_camera_look_height_class_107e;
            *(f32 *)(offset + 0x10) = vec_length(offset);
        } else if (type == 0x1A17) {
            cam_table->a20[player] = target;
            *(f32 *)(cam_data + 0x70) = 7.0f;
            *(s32 *)(offset + 4) = 0;
            *(f32 *)(offset + 8) = 2.5f;
            *(f32 *)(offset + 0xC) = 1.0f;
            *look_height = 1.8f;
            *(f32 *)(offset + 0x10) = vec_length(offset);
        } else if (type == 0x107C) {
            u8 *vars = *(u8 **)(target + 0x68);
            cam_table->a20[player] = target;
            *(vu0_v4 *)(cam_data + 0x70) = vehicle_camera_offsets[*(s16 *)(*(u8 **)(vars + 0x6D0) + 0x124)];
            *look_height = vehicle_camera_look_heights[*(s16 *)(*(u8 **)(vars + 0x6D0) + 0x124)];
            *(f32 *)(offset + 0x10) = vec_length(offset);
        }
    } else {
        target = view->a240;
    }
    vec_scale(&basis[0], target + 0xC0, -1.0f);
    vec_scale(&basis[1], target + 0xD0, -1.0f);
    target_up = target + 0xE0;
    basis[2] = *(vu0_v4 *)target_up;
    basis[3] = *(vu0_v4 *)(target + 0x10);
    cam_table->aE0[player] = *(f32 *)(target + 0x18);
    cam_table->aF0[player] = 0;
    vec4_transform(camera + 0x30, offset, basis);
    qzero(&eye);
    record = moby_damage_record(target);
    if (record != 0) {
        vec_scale(&eye, target_up, *(f32 *)(record + 0x10));
    }
    vec_add_ab(&eye, &eye, target + 0x10);
    if (coll_line(&eye, camera + 0x30, 4, 0, 0) != 0) {
        hit = coll_result;
        if (*(u8 **)(hit + 0x18) == 0 || *(s16 *)(*(u8 **)(hit + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&delta, &eye, hit + 0x20);
            vec_set_length(&up, &delta, 0.02f);
            vec_add_ab(camera + 0x30, hit + 0x20, &up);
        }
    }
    if (coll_sphere_push(camera + 0x30, 4, 0, 0.15f) != 0) {
        u8 *push_hit = coll_result;
        if (*(u8 **)(push_hit + 0x18) == 0 || *(s16 *)(*(u8 **)(push_hit + 0x18) + 0xAA) == 0x1AD6) {
            *(vu0_v4 *)(camera + 0x30) = *(vu0_v4 *)(push_hit + 0x30);
        }
    }
    vec_sub_ba(offset, camera + 0x30, target + 0x10);
    *(f32 *)(offset + 0x10) = vec_length_xy(offset);
    delta = *(vu0_v4 *)(target + 0x10);
    delta.z = delta.z + *look_height;
    vec_sub_ba(camera, &delta, camera + 0x30);
    vec_set_length(camera, camera, 1.0f);
    vec3_cross(camera + 0x10, camera, &up);
    vec_set_length(camera + 0x10, camera + 0x10, 1.0f);
    vec3_cross(camera + 0x20, camera + 0x10, camera);
    cam_table->a40[player] = 0;
    cam_table->a50[player] = 0;
}
/* localdecomp:end func_L09_00407208 */

/* localdecomp:start func_L09_00407618 */
extern void vehicle_camera_init(u8 *);
/* Initializes the vehicle camera and clears its halfword at +0x7E. */
void vehicle_camera_enter(u8 *camera) {
    vehicle_camera_init(camera);
    *(s16 *)(camera + 0x7E) = 0;
}
/* localdecomp:end func_L09_00407618 */
