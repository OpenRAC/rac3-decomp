#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_camera_move.h"

typedef int u128_00407D08 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00407D08;
typedef struct {
    u8 pad0[0x20];
    u8 *target[4];
    u8 pad30[0x10];
    f32 f40[4];
    f32 f50[4];
    u8 pad60[0x40];
    f32 fA0[4];
    f32 fB0[4];
    u8 padC0[0x20];
    f32 fE0[4];
} Cam_00407D08;
typedef struct {
    u8 pad0[0x1C];
    Cam_00407D08 *cam;
} VehicleCameraClassRow;
typedef struct {
    s32 v;
    u8 pad[0x1C];
} Pad_00407D08;

/* localdecomp:start func_L09_00407670 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    u8 *target[4];
    u8 pad30[0x30];
    f32 f60[4];
    f32 f70[4];
    f32 f80[4];
    f32 f90[4];
    f32 fA0[4];
    f32 fB0[4];
    f32 fC0[4];
    f32 fD0[4];
    f32 fE0[4];
    f32 fF0[4];
    s32 i100[4];
} VehicleCameraData;

__asm__(".extern D_L09_001DF884, 16");
extern VehicleCameraClassRow *camera_classes_tyhrranosis;
extern u8 hero[];
extern vu0_v4 vehicle_camera_offset_class_107e[];
extern vu0_v4 vehicle_camera_offsets[];
extern u8 camera_transform_tyhrranosis[];
extern u8 coll_result[];
__asm__(".extern D_L09_001DF778, 4");
extern f32 vehicle_camera_fov_default;
/* `game_spring` is (value, target, rate, gain, damping, cap); this file's later declaration
   has the two pointers first, and retail's argument order needs the real one: an alias */
extern f32 game_spring_00407670(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern u8 *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, s32, f32);

/* Moves the vehicle camera each frame: eases it toward the class's follow offset (tilted and
   pulled by jumping and speed), smooths its height, and keeps it from passing through walls. */
void vehicle_camera_move(u8 *camera)
{
    vu0_v4 offset;
    vu0_v4 ray_start;
    vu0_v4 dir;
    vu0_v4 pos;
    vu0_v4 prev_pos;
    vu0_v4 tmp;
    vu0_v4 mat[4];
    vu0_v4 d;
    VehicleCameraData *cam_table;
    s32 player;
    s32 smooth_height;
    s32 blocked;
    u8 *target;
    u8 *vars;
    u8 *motion;
    u8 *ctx;
    u8 *vehicle;
    u8 *m;
    u8 *smoothed_offset;
    u8 *ratchet;
    u8 *r;
    u8 *g;
    f32 tilt;
    f32 lift;
    f32 pull;

    cam_table = (VehicleCameraData *)camera_classes_tyhrranosis[*(s16 *)(camera + 0x84)].cam;
    player = *(s32 *)(camera + 0x94);
    ratchet = hero;
    smooth_height = 0;
    tilt = 0.0f;
    lift = 0.0f;
    pull = 0.0f;
    *(vu0_q *)&dir = 0;
    dir.z = 1.0f;
    dir.w = 1.0f;
    ctx = *(u8 **)(ratchet + 0xBF8);
    *(s32 *)(ctx + 0x98) = 0;
    qzero(&offset);
    vehicle = cam_table->target[player];
    if (vehicle != 0) {
        target = vehicle;
        if (*(s16 *)(target + 0xAA) == 0x107E) {
            u8 *w = *(u8 **)(target + 0x68);

            tilt = *(f32 *)(w + 0x350);
            dir = *(vu0_v4 *)(w + 0x3C0);
            offset = vehicle_camera_offset_class_107e[0];
        } else if (*(s16 *)(target + 0xAA) == 0x107C || *(s16 *)(target + 0xAA) == 0x1A17) {
            f32 angleGoal = 0.0f;
            f32 offsetGoal = 0.0f;

            vars = *(u8 **)(target + 0x68);
            smooth_height = 1;
            motion = *(u8 **)(vars + 0x6D0);
            if (*(s16 *)(target + 0xAA) == 0x1A17) {
                offset.x = 7.0f;
                offset.y = 0.0f;
                offset.z = 2.5f;
                offset.w = 1.0f;
            } else {
                offset = vehicle_camera_offsets[*(s16 *)(motion + 0x124)];
            }
            if (*(s16 *)(motion + 0x128) != 0) {
                angleGoal = 15.0f;
                offsetGoal = 1.5f;
            }
            pull = 0.0f;
            game_spring_00407670(&cam_table->f60[player], angleGoal, &cam_table->f70[player], 0.0020943952f, 0.02792527f, pull);
            game_spring_00407670(&cam_table->f80[player], offsetGoal, &cam_table->f90[player], 0.00504f, 0.14400001f, pull);
            lift = cam_table->f80[player];
            tilt = cam_table->f60[player] * 0.017453292f;
            cam_table->i100[player]++;
            if (*(u8 *)(vars + 0x713) == 0 &&
                *(f32 *)(*(u8 **)(vars + 0x720) + 0xC) * 0.020000001f < *(f32 *)(motion + 0x138) &&
                cam_table->i100[player] < 42) {
                if (*(s16 *)(motion + 0x128) != 0) {
                    cam_table->fC0[player] = -1.25f;
                } else {
                    cam_table->fC0[player] = -0.5f;
                }
            } else {
                cam_table->fC0[player] = -1.5f;
            }
            if (cam_table->fA0[player] == vehicle_camera_fov_default) {
                cam_table->i100[player] = 0;
            }
            pull = cam_table->fC0[player];
        }
    } else {
        u8 *e = (u8 *)(*(s32 *)(camera + 0x94) * 0x460 + (s32)camera_transform_tyhrranosis);

        target = *(u8 **)(e + 0x240);
    }
    pos = *(vu0_v4 *)(target + 0x10);
    if (smooth_height) {
        game_spring_00407670(&cam_table->fE0[*(s32 *)(camera + 0x94)], pos.z, &cam_table->fF0[*(s32 *)(camera + 0x94)], 0.16000001f, 0.060000002f, 0.0f);
        pos.z = cam_table->fE0[*(s32 *)(camera + 0x94)];
    } else {
        cam_table->fE0[*(s32 *)(camera + 0x94)] = pos.z;
    }
    offset.x += lift + pull;
    m = *(u8 **)(camera + 0x70);
    smoothed_offset = m + 0x70;
    prev_pos = *(vu0_v4 *)(camera + 0x30);
    if (tilt != 0.0f) {
        f32 sn = fast_sin(tilt);
        f32 cs = fast_cos(tilt);
        tmp = offset;
        offset.x = cs * tmp.x - sn * tmp.z;
        offset.y = tmp.y;
        offset.z = sn * tmp.x + cs * tmp.z;
    }
    vec_scale(&mat[0], target + 0xC0, -1.0f);
    mat[3] = pos;
    mat[2] = dir;
    vec3_cross(&mat[1], &mat[0], &dir);
    vec_set_length(&mat[1], &mat[1], 1.0f);
    vec3_cross(&mat[0], &mat[2], &mat[1]);
    vec4_transform(&tmp, &offset, mat);
    vec_sub_ab(&d, &tmp, &pos);
    vec3_lerp(smoothed_offset, smoothed_offset, &d, 0.045f);
    dir = *(vu0_v4 *)(m + 0x70);
    vec_add_ab(camera + 0x30, &pos, &dir);
    qzero(&ray_start);
    r = moby_damage_record(target);
    if (r != 0) {
        vec_scale(&ray_start, target + 0xE0, *(f32 *)(r + 0x10));
    }
    vec_add_ab(&ray_start, &ray_start, &pos);
    blocked = 0;
    if (coll_line(&ray_start, camera + 0x30, 4, target, 0)) {
        g = coll_result;
        if (*(u8 **)(g + 0x18) == 0 || *(s16 *)(*(u8 **)(g + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&tmp, &ray_start, g + 0x20);
            vec_set_length(&dir, &tmp, 0.02f);
            blocked = 1;
            vec_add_ab(camera + 0x30, g + 0x20, &dir);
        }
    }
    if (!blocked && coll_line(&prev_pos, camera + 0x30, 4, 0, 0)) {
        g = coll_result;
        if (*(u8 **)(g + 0x18) == 0 || *(s16 *)(*(u8 **)(g + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&tmp, &prev_pos, g + 0x20);
            vec_set_length(&dir, &tmp, 0.02f);
            vec_add_ab(camera + 0x30, g + 0x20, &dir);
        }
    }
    if (coll_sphere_push(camera + 0x30, 4, 0, 0.25f)) {
        u8 *g2 = coll_result;

        if (*(u8 **)(g2 + 0x18) == 0) {
            *(vu0_v4 *)(camera + 0x30) = *(vu0_v4 *)(g2 + 0x30);
        }
        if (*(u8 **)(g2 + 0x18) != 0 && *(s16 *)(*(u8 **)(g2 + 0x18) + 0xAA) == 0x1AD6) {
            vu0_v4 push;

            vec_set_length(&push, g2 + 0x40, 1.0f);
            vec_scale(&push, &push, 0.25f);
            vec_add_ab(camera + 0x30, camera + 0x30, &push);
        }
    }
    {
        u8 *h = hero;
        u8 *moby = *(u8 **)(h + 0xBF8);

        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L09_00407670 */

/* localdecomp:start func_L09_00407D08 */
#include "vu0.h"


__asm__(".extern D_L09_001DF884, 16");
extern VehicleCameraClassRow *camera_classes_tyhrranosis;

extern Pad_00407D08 camera_invert_h_options[];
extern u8 camera_setting[];
extern u8 camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001DF778, 4");
extern f32 vehicle_camera_fov_default;
extern f32 approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
/* Aims the vehicle camera: sets the field of view (wider at high speed), picks the point to look
   at above the vehicle, and builds the camera's rotation basis toward it. */
void vehicle_camera_aim(u8 *camera)
{
    V_00407D08 offset;
    V_00407D08 look_at;
    V_00407D08 up_axis;
    V_00407D08 target_up;
    V_00407D08 t40;
    V_00407D08 t50;
    s32 world_up;
    s32 player;
    Cam_00407D08 *cam;
    u8 *vehicle;
    u8 *target;
    u8 *o;
    u8 *vars;
    f32 *look_height;
    f32 fov;

    player = *(s32 *)(camera + 0x94);
    world_up = 1;
    cam = camera_classes_tyhrranosis[*(s16 *)(camera + 0x84)].cam;
    fov = 80.0f;
    qzero(&offset);
    *(u128_00407D08 *)&up_axis = 0;
    *(u128_00407D08 *)&target_up = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    target_up.z = 1.0f;
    target_up.w = 1.0f;
    look_height = (f32 *)(*(u8 **)(camera + 0x70) + 0x90);
    vehicle = cam->target[player];
    if (vehicle != 0) {
        target = vehicle;
        if (*(s16 *)(target + 0xAA) == 0x107E) {
            s32 b = camera_setting[0];
            f32 sign;
            f32 x;
            f32 t;
            f32 speed;

            vars = *(u8 **)(target + 0x68);
            speed = 0.012f;
            sign = 1.0f;
            if (camera_invert_h_options[b].v != 0) {
                sign = -1.0f;
            }
            if (b == 0) {
                sign = 1.0f;
            }
            x = *(f32 *)(hero_pad + 0x100) * sign;
            *(u128_00407D08 *)&up_axis = *(u128_00407D08 *)(vars + 0x3C0);
            if (x > 0.01f) {
                t = -1.4f;
            } else if (x < -0.01f) {
                t = 1.4f;
            } else {
                t = 0.0f;
                speed = 0.009f;
            }
            game_spring(&cam->f40[player], &cam->f50[player], t, speed * 1.44f, 0.57600003f, 0.120000005f);
            if (*(s32 *)(vars + 0x3BC) != 0) {
                f32 a = angle_add(*(f32 *)(vehicle + 0xF8), 1.5707964f);
                offset.x = fast_cos(a) * cam->f40[player];
                offset.y = fast_sin(a) * cam->f40[player];
                offset.z = 0.0f;
            } else {
                *(u128_00407D08 *)&target_up = *(u128_00407D08 *)(vars + 0x3C0);
                world_up = 0;
                vec_scale(&offset, vars + 0x2E0, -cam->f40[player]);
            }
        } else if (*(s16 *)(target + 0xAA) == 0x107C || *(s16 *)(target + 0xAA) == 0x1A17) {
            o = *(u8 **)(*(u8 **)(target + 0x68) + 0x6D0);
            if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(o + 0x100) + 0x68) + 0x720) + 0xC) * 0.020000001f < *(f32 *)(o + 0x138) &&
                cam->fB0[player] <= *(f32 *)(o + 0x138)) {
                approach_float(&cam->fA0[player], 97.0f, 0.34906587f);
            } else {
                approach_float(&cam->fA0[player], vehicle_camera_fov_default, 0.10471976f);
            }
            fov = cam->fA0[player];
            cam->fB0[player] = *(f32 *)(o + 0x138);
        }
    } else {
        u8 *e = (u8 *)(*(s32 *)(camera + 0x94) * 0x460 + (s32)camera_transform_tyhrranosis);
        target = *(u8 **)(e + 0x240);
    }
    camera_fov_set(*(s32 *)(camera + 0x94), 0, 0, fov * 0.017453292f, 0.005f, 0.2f, 0.0f);
    t40 = *(V_00407D08 *)(target + 0x10);
    t40.z = cam->fE0[*(s32 *)(camera + 0x94)];
    look_at = t40;
    if (world_up != 0) {
        look_at.z += *look_height;
    } else {
        vec_scale(&t50, &target_up, *look_height);
        vec_add_ab(&look_at, &look_at, &t50);
    }
    vec_add_ba(&look_at, &look_at, &offset);
    vec_sub_ba(camera, &look_at, camera + 0x30);
    vec_set_length(camera, camera, 1.0f);
    vec3_cross(camera + 0x10, camera, &up_axis);
    vec_set_length(camera + 0x10, camera + 0x10, 1.0f);
    vec3_cross(camera + 0x20, camera + 0x10, camera);
}
/* localdecomp:end func_L09_00407D08 */

/* localdecomp:start func_L09_00408150 */
extern u8 camera_transform_tyhrranosis[];

/* Returns whether this player's requested camera mode is 0x1D, the hover vehicle's. */
s32 vehicle_camera_is_requested(u8 *camera) {
    u8 *view = (u8 *)(*(s32 *)(camera + 148) * 1120 + (s32)camera_transform_tyhrranosis);
    return *(s32 *)(view + 588) == 0x1D;
}
/* localdecomp:end func_L09_00408150 */

/* localdecomp:start func_L09_00408178 */
typedef struct {
    u8 pad0[0x20];
    u8 *a20[4];
} I_00408178;

extern u8 *camera_classes_tyhrranosis_00408178;
extern u8 camera_transform_tyhrranosis[];
extern s32 hero_camera_request[];
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);

/* Leaves the vehicle camera: unless the hero is in state 0x31, clears the camera and hero camera
   requests, forgets the followed vehicle and eases the field of view back to 63.6 degrees. */
void vehicle_camera_exit(u8 *camera) {
    s32 player = *(s32 *)(camera + 0x94);
    I_00408178 *cam_table = *(I_00408178 **)(camera_classes_tyhrranosis_00408178 + *(s16 *)(camera + 0x84) * 0x20 + 0x1C);
    u8 *view = camera_transform_tyhrranosis + player * 0x460;

    if (*(s32 *)(view + 0x250) != 0x31) {
        view[0x2A3] = 0;
        *(s16 *)(camera + 0x7E) = 2;
        *(f32 *)(view + 0x2C8) = 0.018f;
        *(f32 *)(view + 0x2B8) = 0.018f;
        *(s32 *)(view + 0x24C) = 0;
        hero_camera_request[0] = 0;
        cam_table->a20[player] = 0;
        camera_fov_set(player, 0x1E, 3, 63.6f * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
/* localdecomp:end func_L09_00408178 */
