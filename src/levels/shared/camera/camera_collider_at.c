#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_collider_at.h"
#include "structs/shared_camera_records.h"

/* localdecomp:start func_L01_003F7350 */
#include "vu0.h"

extern u8 *camera_collider_grid;
extern f32 vec_length_xy(void *);
extern s32 camera_collider_test(vu0_v4 p, struct CameraColliderVolume *o, f32 r);

/* Looks up the point's cell in the 64 x 64 grid of level volumes (16 units to a cell) and
   returns the first volume record there that a sphere of the given radius at the point touches,
   or 0. */
struct CameraColliderVolume *camera_collider_at(vu0_v4 *point, f32 radius) {
    vu0_v4 center;
    vu0_v4 *center_ptr = &center;
    vu0_v4 offset;
    f32 volume_radius;
    s32 cell_x;
    s32 cell_y;
    u8 *grid;
    u8 *cell;
    struct CameraColliderVolume *volume;
    s32 i;

    center = *point;
    cell_x = (s32)(center.x * 0.0625f);
    cell_y = (s32)(center.y * 0.0625f);
    if (cell_x >= 0 && cell_y >= 0 && cell_x <= 64 && cell_y <= 64) {
        grid = camera_collider_grid;
        cell = (u8 *)((s32 *)grid)[cell_y * 64 + cell_x];
        if (cell == 0) {
            return 0;
        }
        cell += (s32)grid;
        for (i = 0; i < *(s32 *)cell; i++) {
            volume = cell + 0x10 + i * 0x30;
            vec_sub_ab(&offset, volume, center_ptr);
            volume_radius = volume->volume.w;
            offset.w = 1.0f;
            if (vec_length_xy(&offset) < volume_radius + radius) {
                if (camera_collider_test(*center_ptr, volume, radius) != 0) {
                    return volume;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F7350 */

/* localdecomp:start func_L01_003F7490 */
#include "vu0.h"

extern u8 *level_cuboids_l01;
extern u8 *cylinder_table_veldin;
extern u8 *sphere_table_veldin;
extern u8 *level_clip_volumes;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);

/* Tests whether point p is inside the volume a grid record refers to (type 3 box, 5 sphere, 6
   cylinder, 7 pill); radius widens only the sphere. Returns 0 for other types. */
s32 camera_collider_test(vu0_v4 p, struct CameraColliderVolume *volume, f32 radius) {
    vu0_v4 cap;
    vu0_v4 offset;
    vu0_v4 local;

    switch (volume->state) {
    case 3: {
        struct CameraColliderTestShape *shape = level_cuboids_l01 + volume->cuboid_index * 0x80;
        vec_sub_ab(&offset, &p, &shape->unk_30);
        *(s32 *)&offset.w = 0;
        vec_rotate_by_matrix(&local, &offset, &shape->unk_40);
        return local.x >= -1.0f && local.x <= 1.0f && local.y >= -1.0f && local.y <= 1.0f &&
               local.z >= -1.0f && local.z <= 1.0f;
    }
    case 6: {
        struct CameraColliderTestShape *shape = cylinder_table_veldin + volume->cuboid_index * 0x80;
        s32 result = 0;
        vec_sub_ab(&offset, &p, &shape->unk_30);
        *(s32 *)&offset.w = 0;
        vec_rotate_by_matrix(&local, &offset, &shape->unk_40);
        if (vec_length_xy(&local) < 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
            result = 1;
        }
        return result;
    }
    case 5: {
        struct CameraColliderTestShape *shape = sphere_table_veldin + volume->cuboid_index * 0x80;
        f32 s = vec_length(shape) + radius;
        return vec_distance(&p, &shape->unk_30) < s;
    }
    case 7: {
        struct CameraColliderTestShape *shape = level_clip_volumes + volume->cuboid_index * 0x90;
        vec_sub_ab(&offset, &p, &shape->unk_30);
        *(s32 *)&offset.w = 0;
        vec_rotate_by_matrix(&local, &offset, &shape->unk_40);
        if (vec_length_xy(&local) < 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
            return 1;
        }
        /* a pill: the cylinder above plus a round cap at each end */
        cap.x = 0.0f;
        cap.y = 0.0f;
        cap.z = 1.0f;
        cap.w = 1.0f;
        vec_rotate_by_matrix(&local, &cap, shape);
        vec_add_ab(&local, &local, &shape->unk_30);
        vec_sub_ab(&cap, &p, &local);
        if (vec_length(&cap) < shape->unk_80) {
            return 1;
        }
        cap.x = 0.0f;
        cap.y = 0.0f;
        cap.w = 1.0f;
        cap.z = -1.0f;
        vec_rotate_by_matrix(&local, &cap, shape);
        vec_add_ab(&local, &local, &shape->unk_30);
        vec_sub_ab(&cap, &p, &local);
        if (vec_length(&cap) < shape->unk_80) {
            return 1;
        }
        return 0;
    }
    }
    return 0;
}
/* localdecomp:end func_L01_003F7490 */
