#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_vehicle_move_mp.h"

/* localdecomp:start func_L39_00572490 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    u8 *target[4];
    u8 pad30[0x30];
    f32 a60[4];
    f32 a70[4];
    f32 a80[4];
    f32 a90[4];
    f32 aA0[4];
    u8 padB0[0x10];
    f32 aC0[4];
    u8 padD0[0x10];
    f32 aE0[4];
    f32 aF0[4];
    s32 a100[4];
} VehicleCameraVarsMp;

typedef struct {
    u8 pad0[0x1C];
    VehicleCameraVarsMp *cam;
} LevelCameraRecordMp;

/* an alias: `camera_vehicle_aim_mp` below declares `level_cameras_mp` with its own row type */
__asm__(".extern D_L39_0024B850_00572490, 16");
extern LevelCameraRecordMp *level_cameras_mp_00572490;
extern vu0_v4 vehicle_camera_offsets[];
extern u8 coll_result_multiplayer_menu[];
__asm__(".extern D_L39_0024B760, 8");
extern f32 vehicle_camera_fov_mp[] __attribute__((section(".sdata")));
extern u8 *hero_local_get(s32);
extern u8 *vehicle_find_by_moby(u8 *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern u8 *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Per-frame position of the vehicle camera: takes the offset for the target's type (tilted or
   adjusted for some vehicle classes), eases towards it in the target's frame and keeps the
   camera out of walls. */
void camera_vehicle_move_mp(u8 *camera_object)
{
    vu0_v4 offset;
    vu0_v4 focus;
    vu0_v4 up;
    vu0_v4 pos;
    vu0_v4 prev_position;
    vu0_v4 d;
    vu0_v4 basis[4];
    vu0_v4 to_goal;
    vu0_v4 push;
    VehicleCameraVarsMp *pvars;
    s32 player;
    s32 smooth_height;
    s32 hit;
    u8 *ratchet;
    u8 *target;
    u8 *target_moby;
    u8 *vehicle_info;
    u8 *camera_data;
    u8 *vehicle_vars;
    u8 *damage_record;
    u8 *coll_result;
    u8 *eased_offset;
    f32 offset_pitch;
    f32 pull_back;
    f32 extra_height;

    player = *(s32 *)(camera_object + 0x94);
    smooth_height = 0;
    pvars = level_cameras_mp_00572490[*(s16 *)(camera_object + 0x84)].cam;
    offset_pitch = 0.0f;
    pull_back = 0.0f;
    extra_height = 0.0f;
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    ratchet = hero_local_get(player);
    qzero(&offset);
    target = pvars->target[player];
    if (target != 0) {
        target_moby = target;
        vehicle_info = vehicle_find_by_moby(target_moby);
        offset = vehicle_camera_offsets[*(s16 *)(vehicle_info + 0x2FC)];
        if (*(s16 *)(target_moby + 0xAA) == 0x107E) {
            u8 *veh = *(u8 **)(target_moby + 0x68);

            offset_pitch = *(f32 *)(veh + 0x350);
            up = *(vu0_v4 *)(veh + 0x3C0);
        } else if (*(s16 *)(target_moby + 0xAA) == 0x107C || *(s16 *)(target_moby + 0xAA) == 0x1A17) {
            f32 a = 0.0f;
            f32 b = 0.0f;

            vehicle_vars = *(u8 **)(*(u8 **)(vehicle_info + 0x2D0) + 0x68);
            smooth_height = 1;
            if (*(s16 *)(target_moby + 0xAA) == 0x1A17) {
                offset.x = 7.0f;
                offset.y = 0.0f;
                offset.z = 2.5f;
                offset.w = 1.0f;
            } else {
                offset = vehicle_camera_offsets[*(s16 *)(vehicle_info + 0x2FC)];
            }
            if (*(u8 *)(vehicle_info + 0x300) != 0) {
                a = 15.0f;
                b = 1.5f;
            }
            game_spring(&pvars->a60[player], &pvars->a70[player], a, 0.0020943952f, 0.027925269f, 0.0f);
            game_spring(&pvars->a80[player], &pvars->a90[player], b, 0.00504f, 0.14400001f, 0.0f);
            pull_back = pvars->a80[player];
            offset_pitch = pvars->a60[player] * 0.017453292f;
            pvars->a100[player]++;
            if (*(u8 *)(vehicle_vars + 0x713) == 0 &&
                *(f32 *)(*(u8 **)(vehicle_vars + 0x720) + 0xC) * 0.020000001f < *(f32 *)(vehicle_info + 0x310) &&
                pvars->a100[player] < 42) {
                if (*(u8 *)(vehicle_info + 0x300) != 0) {
                    pvars->aC0[player] = -1.25f;
                } else {
                    pvars->aC0[player] = -0.5f;
                }
            } else {
                pvars->aC0[player] = -1.5f;
            }
            if (pvars->aA0[player] == vehicle_camera_fov_mp[0]) {
                pvars->a100[player] = 0;
            }
            extra_height = pvars->aC0[player];
        }
    } else {
        target_moby = *(u8 **)(ratchet + 0x2524);
    }
    pos = *(vu0_v4 *)(target_moby + 0x10);
    if (smooth_height != 0) {
        game_spring(&pvars->aE0[*(s32 *)(camera_object + 0x94)], &pvars->aF0[*(s32 *)(camera_object + 0x94)], pos.z, 0.16000001f, 0.060000002f, 0.0f);
        pos.z = pvars->aE0[*(s32 *)(camera_object + 0x94)];
    } else {
        pvars->aE0[*(s32 *)(camera_object + 0x94)] = pos.z;
    }
    offset.x = offset.x + (pull_back + extra_height);
    camera_data = *(u8 **)(camera_object + 0x70);
    eased_offset = camera_data + 0x70;
    prev_position = *(vu0_v4 *)(camera_object + 0x30);
    if (offset_pitch != 0.0f) {
        f32 s = fast_sin(offset_pitch);
        f32 c = fast_cos(offset_pitch);
        d = offset;
        offset.x = c * d.x - s * d.z;
        offset.y = d.y;
        offset.z = s * d.x + c * d.z;
    }
    vec_scale(&basis[0], target_moby + 0xC0, -1.0f);
    basis[3] = pos;
    basis[2] = up;
    vec3_cross(&basis[1], &basis[0], &up);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[0], &basis[2], &basis[1]);
    vec4_transform(&d, &offset, basis);
    vec_sub_ab(&to_goal, &d, &pos);
    vec3_lerp((f32 *)eased_offset, (f32 *)eased_offset, (f32 *)&to_goal, 0.045f);
    up = *(vu0_v4 *)(camera_data + 0x70);
    vec_add_ab(camera_object + 0x30, &pos, &up);
    qzero(&focus);
    damage_record = moby_damage_record(target_moby);
    if (damage_record != 0) {
        vec_scale(&focus, target_moby + 0xE0, *(f32 *)(damage_record + 0x10));
    }
    vec_add_ab(&focus, &focus, &pos);
    hit = 0;
    if (coll_line(&focus, camera_object + 0x30, 4, target_moby, 0) != 0) {
        coll_result = coll_result_multiplayer_menu;
        if (*(u8 **)(coll_result + 0x18) == 0 || *(s16 *)(*(u8 **)(coll_result + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&d, &focus, coll_result + 0x20);
            hit = 1;
            vec_set_length(&up, &d, 0.02f);
            vec_add_ab(camera_object + 0x30, coll_result + 0x20, &up);
        }
    }
    if (hit == 0 && coll_line(&prev_position, camera_object + 0x30, 4, 0, 0) != 0) {
        coll_result = coll_result_multiplayer_menu;
        if (*(u8 **)(coll_result + 0x18) == 0 || *(s16 *)(*(u8 **)(coll_result + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&d, &prev_position, coll_result + 0x20);
            vec_set_length(&up, &d, 0.02f);
            vec_add_ab(camera_object + 0x30, coll_result + 0x20, &up);
        }
    }
    if (coll_sphere_push(camera_object + 0x30, 4, 0, 0.25f) != 0) {
        u8 *sphere_result = coll_result_multiplayer_menu;

        if (*(u8 **)(sphere_result + 0x18) == 0) {
            *(vu0_v4 *)(camera_object + 0x30) = *(vu0_v4 *)(sphere_result + 0x30);
        }
        if (*(u8 **)(sphere_result + 0x18) != 0 && *(s16 *)(*(u8 **)(sphere_result + 0x18) + 0xAA) == 0x1AD6) {
            vec_set_length(&push, sphere_result + 0x40, 1.0f);
            vec_scale(&push, &push, 0.25f);
            vec_add_ab(camera_object + 0x30, camera_object + 0x30, &push);
        }
    }
}
/* localdecomp:end func_L39_00572490 */

/* localdecomp:start func_L39_00572B08 */
#include "vu0.h"

typedef int u128_00572B08 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00572B08;

typedef struct {
    u8 pad0[0x20];
    u8 *target[4];
    u8 pad30[0x10];
    f32 side[4];
    f32 side_velocity[4];
    u8 pad60[0x40];
    f32 fov_degrees[4];
    f32 fB0[4];
    u8 padC0[0x20];
    f32 target_z[4];
} Cam_00572B08;

typedef struct {
    u8 pad0[0x1C];
    Cam_00572B08 *cam;
} Row_00572B08;

__asm__(".extern D_L39_0024B850, 16");
extern Row_00572B08 *level_cameras_mp;
typedef struct {
    u8 pad0[0xA4];
    u8 bA4[4];
} G_00572B08;

extern G_00572B08 mp_player_settings;
extern s32 net_camera_invert_x[][8];
__asm__(".extern D_L39_0024B760, 8");
extern f32 vehicle_camera_fov_mp[] __attribute__((section(".sdata")));
extern u8 *hero_local_get(s32);
extern u8 *vehicle_find_by_moby(u8 *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 approach_float(f32 *, f32, f32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Per-frame aim of the vehicle camera: sets the field of view for the target's type, picks a
   side offset (from the right stick, honoring the invert option, on one vehicle class) and
   points the camera at the target from its current position. */
void camera_vehicle_aim_mp(u8 *camera_object)
{
    V_00572B08 side_offset;
    V_00572B08 aim_point;
    V_00572B08 up;
    V_00572B08 height_axis;
    V_00572B08 t40;
    V_00572B08 t50;
    s32 vertical_height;
    s32 player;
    Cam_00572B08 *pvars;
    u8 *ratchet;
    u8 *target;
    u8 *target_moby;
    u8 *vehicle_info;
    u8 *vehicle_vars;
    f32 *height;
    f32 fov;

    player = *(s32 *)(camera_object + 0x94);
    vertical_height = 1;
    pvars = level_cameras_mp[*(s16 *)(camera_object + 0x84)].cam;
    fov = 80.0f;
    ratchet = hero_local_get(player);
    qzero(&side_offset);
    *(u128_00572B08 *)&up = 0;
    *(u128_00572B08 *)&height_axis = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    height_axis.z = 1.0f;
    height_axis.w = 1.0f;
    height = (f32 *)(*(u8 **)(camera_object + 0x70) + 0x90);
    target = pvars->target[player];
    if (target != 0) {
        target_moby = target;
        vehicle_info = vehicle_find_by_moby(target_moby);
        fov = vehicle_camera_fov_mp[*(s16 *)(vehicle_info + 0x2FC)];
        if (*(s16 *)(target_moby + 0xAA) == 0x107E) {
            s32 hero_index = *(s32 *)(ratchet + 0x2544);
            s32 b = mp_player_settings.bA4[hero_index];
            f32 sign;
            f32 stick_x;
            f32 side_goal;
            f32 spring_gain;

            vehicle_vars = *(u8 **)(target_moby + 0x68);
            spring_gain = 0.012f;
            sign = 1.0f;
            if (net_camera_invert_x[b][hero_index] != 0) {
                sign = -1.0f;
            }
            if (b == 0) {
                sign = 1.0f;
            }
            stick_x = *(f32 *)(*(u8 **)(ratchet + 0x2534) + 0x100) * sign;
            if ((f32)*(s16 *)(ratchet + 0x320) > 0.0f) {
                stick_x = 0.0f;
            }
            *(u128_00572B08 *)&up = *(u128_00572B08 *)(vehicle_vars + 0x3C0);
            if (stick_x > 0.01f) {
                side_goal = -1.4f;
            } else if (stick_x < -0.01f) {
                side_goal = 1.4f;
            } else {
                side_goal = 0.0f;
                spring_gain = 0.009f;
            }
            game_spring(&pvars->side[player], &pvars->side_velocity[player], side_goal, spring_gain * 1.44f, 0.57600003f, 0.120000005f);
            if (*(s32 *)(vehicle_vars + 0x3BC) != 0) {
                f32 a = angle_add(*(f32 *)(target + 0xF8), 1.5707964f);
                side_offset.x = fast_cos(a) * pvars->side[player];
                side_offset.y = fast_sin(a) * pvars->side[player];
                side_offset.z = 0.0f;
            } else {
                *(u128_00572B08 *)&height_axis = *(u128_00572B08 *)(vehicle_vars + 0x3C0);
                vertical_height = 0;
                vec_scale(&side_offset, vehicle_vars + 0x2E0, -pvars->side[player]);
            }
        } else if (*(s16 *)(target_moby + 0xAA) == 0x107C || *(s16 *)(target_moby + 0xAA) == 0x1A17) {
            if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(vehicle_info + 0x2D0) + 0x68) + 0x720) + 0xC) * 0.020000001f < *(f32 *)(vehicle_info + 0x310) &&
                pvars->fB0[player] <= *(f32 *)(vehicle_info + 0x310)) {
                approach_float(&pvars->fov_degrees[player], 97.0f, 0.34906587f);
            } else {
                approach_float(&pvars->fov_degrees[player], vehicle_camera_fov_mp[0], 0.10471976f);
            }
            fov = pvars->fov_degrees[player];
            pvars->fB0[player] = *(f32 *)(vehicle_info + 0x310);
        }
    } else {
        target_moby = *(u8 **)(ratchet + 0x2524);
    }
    camera_fov_set(*(s32 *)(camera_object + 0x94), 0, 0, fov * 0.017453292f, 0.005f, 0.2f, 0.0f);
    t40 = *(V_00572B08 *)(target_moby + 0x10);
    t40.z = pvars->target_z[*(s32 *)(camera_object + 0x94)];
    aim_point = t40;
    if (vertical_height != 0) {
        aim_point.z += *height;
    } else {
        vec_scale(&t50, &height_axis, *height);
        vec_add_ab(&aim_point, &aim_point, &t50);
    }
    vec_add_ba(&aim_point, &aim_point, &side_offset);
    vec_sub_ba(camera_object, &aim_point, camera_object + 0x30);
    vec_set_length(camera_object, camera_object, 1.0f);
    vec3_cross(camera_object + 0x10, camera_object, &up);
    vec_set_length(camera_object + 0x10, camera_object + 0x10, 1.0f);
    vec3_cross(camera_object + 0x20, camera_object + 0x10, camera_object);
}
/* localdecomp:end func_L39_00572B08 */
