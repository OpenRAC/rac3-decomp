#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_vehicle_move_mp.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_audio_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_movie.h"
#include "structs/camera_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00572490 */
#include "vu0.h"


/* an alias: `camera_vehicle_aim_mp` below declares `level_cameras_mp` with its own row type */
__asm__(".extern D_L39_0024B850_00572490, 16");
extern struct LevelCamerasMp *level_cameras_mp_00572490;
extern vu0_v4 vehicle_camera_offsets[];
extern u8 coll_result_multiplayer_menu[];
__asm__(".extern D_L39_0024B760, 8");
extern f32 vehicle_camera_fov_mp[] __attribute__((section(".sdata")));
extern struct MpHero *hero_local_get(s32);
extern u8 *vehicle_find_by_moby(struct Moby *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);


typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *unk_18;
} CameraVehicleMoveMpCollResult;


/* Per-frame position of the vehicle camera: takes the offset for the target's type (tilted or
   adjusted for some vehicle classes), eases towards it in the target's frame and keeps the
   camera out of walls. */
void camera_vehicle_move_mp(struct CameraVehicleCameraObject *camera_object)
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
    struct LevelCamerasMpInfo *pvars;
    s32 player;
    s32 smooth_height;
    s32 hit;
    struct MpHero *ratchet;
    u8 *target;
    struct Moby *target_moby;
    struct CameraVehicleVehicleInfo *vehicle_info;
    u8 *camera_data;
    struct CameraVehicleMoveVehicleVars *vehicle_vars;
    struct DamageRecord *damage_record;
    u8 *coll_result;
    u8 *eased_offset;
    f32 offset_pitch;
    f32 pull_back;
    f32 extra_height;

    player = camera_object->player;
    smooth_height = 0;
    pvars = level_cameras_mp_00572490[camera_object->level_cameras_index].info;
    offset_pitch = 0.0f;
    pull_back = 0.0f;
    extra_height = 0.0f;
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    ratchet = hero_local_get(player);
    qzero(&offset);
    target = pvars->state[player];
    if (target != 0) {
        target_moby = target;
        vehicle_info = vehicle_find_by_moby(target_moby);
        offset = vehicle_camera_offsets[vehicle_info->unk_2FC];
        if (target_moby->oclass == 0x107E) {
            struct CameraVehicleVars *veh = target_moby->pvar;

            offset_pitch = veh->offset_pitch;
            up = veh->unk_3C0;
        } else if (target_moby->oclass == 0x107C || target_moby->oclass == 0x1A17) {
            f32 a = 0.0f;
            f32 b = 0.0f;

            vehicle_vars = ((struct Moby *)vehicle_info->unk_2D0)->pvar;
            smooth_height = 1;
            if (target_moby->oclass == 0x1A17) {
                offset.x = 7.0f;
                offset.y = 0.0f;
                offset.z = 2.5f;
                offset.w = 1.0f;
            } else {
                offset = vehicle_camera_offsets[vehicle_info->unk_2FC];
            }
            if (vehicle_info->unk_300 != 0) {
                a = 15.0f;
                b = 1.5f;
            }
            game_spring(&pvars->unk_60[player], &pvars->unk_70[player], a, 0.0020943952f, 0.027925269f, 0.0f);
            game_spring(&pvars->unk_80[player], &pvars->unk_90[player], b, 0.00504f, 0.14400001f, 0.0f);
            pull_back = pvars->unk_80[player];
            offset_pitch = pvars->unk_60[player] * 0.017453292f;
            pvars->unk_100[player]++;
            if (vehicle_vars->unk_713 == 0 &&
                ((CameraVehicleMoveVehicleVarsUnk720 *)vehicle_vars->unk_720)->unk_0C * 0.020000001f < vehicle_info->unk_310 &&
                pvars->unk_100[player] < 42) {
                if (vehicle_info->unk_300 != 0) {
                    pvars->unk_C0[player] = -1.25f;
                } else {
                    pvars->unk_C0[player] = -0.5f;
                }
            } else {
                pvars->unk_C0[player] = -1.5f;
            }
            if (pvars->fov_degrees[player] == vehicle_camera_fov_mp[0]) {
                pvars->unk_100[player] = 0;
            }
            extra_height = pvars->unk_C0[player];
        }
    } else {
        target_moby = ratchet->body_moby;
    }
    pos = target_moby->position;
    if (smooth_height != 0) {
        game_spring(&pvars->target_z[camera_object->player], &pvars->unk_F0[camera_object->player], pos.z, 0.16000001f, 0.060000002f, 0.0f);
        pos.z = pvars->target_z[camera_object->player];
    } else {
        pvars->target_z[camera_object->player] = pos.z;
    }
    offset.x = offset.x + (pull_back + extra_height);
    camera_data = camera_object->camera_data;
    eased_offset = camera_data + 0x70;
    prev_position = camera_object->prev_position;
    if (offset_pitch != 0.0f) {
        f32 s = fast_sin(offset_pitch);
        f32 c = fast_cos(offset_pitch);
        d = offset;
        offset.x = c * d.x - s * d.z;
        offset.y = d.y;
        offset.z = s * d.x + c * d.z;
    }
    vec_scale(&basis[0], target_moby->matrix, -1.0f);
    basis[3] = pos;
    basis[2] = up;
    vec3_cross(&basis[1], &basis[0], &up);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[0], &basis[2], &basis[1]);
    vec4_transform(&d, &offset, basis);
    vec_sub_ab(&to_goal, &d, &pos);
    vec3_lerp(eased_offset, (f32 *)eased_offset, (f32 *)&to_goal, 0.045f);
    up = ((CameraVehicleMoveMpCameraData *)camera_data)->unk_70;
    vec_add_ab(&camera_object->prev_position, &pos, &up);
    qzero(&focus);
    damage_record = moby_damage_record(target_moby);
    if (damage_record != 0) {
        vec_scale(&focus, &target_moby->matrix[2], damage_record->aim_height);
    }
    vec_add_ab(&focus, &focus, &pos);
    hit = 0;
    if (coll_line(&focus, &camera_object->prev_position, 4, target_moby, 0) != 0) {
        coll_result = coll_result_multiplayer_menu;
        if (((CameraVehicleMoveMpCollResult *)coll_result)->unk_18 == 0 || ((struct Moby *)((CameraVehicleMoveMpCollResult *)coll_result)->unk_18)->oclass == 0x1AD6) {
            vec_sub_ba(&d, &focus, coll_result + 0x20);
            hit = 1;
            vec_set_length(&up, &d, 0.02f);
            vec_add_ab(&camera_object->prev_position, coll_result + 0x20, &up);
        }
    }
    if (hit == 0 && coll_line(&prev_position, &camera_object->prev_position, 4, 0, 0) != 0) {
        coll_result = coll_result_multiplayer_menu;
        if (((CameraVehicleMoveMpCollResult *)coll_result)->unk_18 == 0 || ((struct Moby *)((CameraVehicleMoveMpCollResult *)coll_result)->unk_18)->oclass == 0x1AD6) {
            vec_sub_ba(&d, &prev_position, coll_result + 0x20);
            vec_set_length(&up, &d, 0.02f);
            vec_add_ab(&camera_object->prev_position, coll_result + 0x20, &up);
        }
    }
    if (coll_sphere_push(&camera_object->prev_position, 4, 0, 0.25f) != 0) {
        struct CameraVehicleRecord2 *sphere_result = coll_result_multiplayer_menu;

        if (sphere_result->unk_18 == 0) {
            camera_object->prev_position = sphere_result->prev_position;
        }
        if (sphere_result->unk_18 != 0 && ((struct Moby *)sphere_result->unk_18)->oclass == 0x1AD6) {
            vec_set_length(&push, &sphere_result->unk_40, 1.0f);
            vec_scale(&push, &push, 0.25f);
            vec_add_ab(&camera_object->prev_position, &camera_object->prev_position, &push);
        }
    }
}
/* localdecomp:end func_L39_00572490 */

/* localdecomp:start func_L39_00572B08 */
#include "vu0.h"


__asm__(".extern D_L39_0024B850, 16");
extern struct LevelCamerasMp *level_cameras_mp;

extern struct MpPlayerSettings mp_player_settings;
extern s32 net_camera_invert_x[][8];
__asm__(".extern D_L39_0024B760, 8");
extern f32 angle_add(f32, f32);
extern f32 approach_float(f32 *, f32, f32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x720];
    /* 0x720 */ u8 *unk_720;
} CameraVehicleAimVarsView2;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} CameraVehicleAimVarsView2Unk720;


/* Per-frame aim of the vehicle camera: sets the field of view for the target's type, picks a
   side offset (from the right stick, honoring the invert option, on one vehicle class) and
   points the camera at the target from its current position. */
void camera_vehicle_aim_mp(struct CameraVehicleAimRecord *camera_object)
{
    vu0_v4 side_offset;
    vu0_v4 aim_point;
    vu0_v4 up;
    vu0_v4 height_axis;
    vu0_v4 t40;
    vu0_v4 t50;
    s32 vertical_height;
    s32 player;
    struct LevelCamerasMpInfo *pvars;
    struct MpHero *ratchet;
    struct Moby *target;
    struct Moby *target_moby;
    struct CameraVehicleAimVehicleInfo *vehicle_info;
    struct CameraVehicleAimVars *vehicle_vars;
    f32 *height;
    f32 fov;

    player = camera_object->player;
    vertical_height = 1;
    pvars = level_cameras_mp[camera_object->unk_84].info;
    fov = 80.0f;
    ratchet = hero_local_get(player);
    qzero(&side_offset);
    *(vu0_q *)&up = 0;
    *(vu0_q *)&height_axis = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    height_axis.z = 1.0f;
    height_axis.w = 1.0f;
    height = (*(u8 **)&camera_object->unk_40[48] + 0x90);
    target = pvars->state[player];
    if (target != 0) {
        target_moby = target;
        vehicle_info = vehicle_find_by_moby(target_moby);
        fov = vehicle_camera_fov_mp[vehicle_info->vehicle_camera_fov_index];
        if (target_moby->oclass == 0x107E) {
            s32 hero_index = ratchet->player_index;
            s32 b = mp_player_settings.time[hero_index];
            f32 sign;
            f32 stick_x;
            f32 side_goal;
            f32 spring_gain;

            vehicle_vars = target_moby->pvar;
            spring_gain = 0.012f;
            sign = 1.0f;
            if (net_camera_invert_x[b][hero_index] != 0) {
                sign = -1.0f;
            }
            if (b == 0) {
                sign = 1.0f;
            }
            stick_x = ((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_100 * sign;
            if ((f32)ratchet->timer_320 > 0.0f) {
                stick_x = 0.0f;
            }
            up = vehicle_vars->unk_3C0;
            if (stick_x > 0.01f) {
                side_goal = -1.4f;
            } else if (stick_x < -0.01f) {
                side_goal = 1.4f;
            } else {
                side_goal = 0.0f;
                spring_gain = 0.009f;
            }
            game_spring(&pvars->height[player], &pvars->side_velocity[player], side_goal, spring_gain * 1.44f, 0.57600003f, 0.120000005f);
            if (vehicle_vars->unk_3BC != 0) {
                f32 a = angle_add(target->rotation.z, 1.5707964f);
                side_offset.x = fast_cos(a) * pvars->height[player];
                side_offset.y = fast_sin(a) * pvars->height[player];
                side_offset.z = 0.0f;
            } else {
                height_axis = vehicle_vars->unk_3C0;
                vertical_height = 0;
                vec_scale(&side_offset, &vehicle_vars->unk_2E0, -pvars->height[player]);
            }
        } else if (target_moby->oclass == 0x107C || target_moby->oclass == 0x1A17) {
            if (((CameraVehicleAimVarsView2Unk720 *)((CameraVehicleAimVarsView2 *)((struct Moby *)vehicle_info->unk_2D0)->pvar)->unk_720)->unk_0C * 0.020000001f < vehicle_info->unk_310 &&
                pvars->unk_B0[player] <= vehicle_info->unk_310) {
                approach_float(&pvars->fov_degrees[player], 97.0f, 0.34906587f);
            } else {
                approach_float(&pvars->fov_degrees[player], vehicle_camera_fov_mp[0], 0.10471976f);
            }
            fov = pvars->fov_degrees[player];
            pvars->unk_B0[player] = vehicle_info->unk_310;
        }
    } else {
        target_moby = ratchet->body_moby;
    }
    camera_fov_set(camera_object->player, 0, 0, fov * 0.017453292f, 0.005f, 0.2f, 0.0f);
    t40 = *(vu0_v4 *)&target_moby->position;
    t40.z = pvars->target_z[camera_object->player];
    aim_point = t40;
    if (vertical_height != 0) {
        aim_point.z += *height;
    } else {
        vec_scale(&t50, &height_axis, *height);
        vec_add_ab(&aim_point, &aim_point, &t50);
    }
    vec_add_ba(&aim_point, &aim_point, &side_offset);
    vec_sub_ba(camera_object, &aim_point, &camera_object->unk_30);
    vec_set_length(camera_object, camera_object, 1.0f);
    vec3_cross(&camera_object->unk_10, camera_object, &up);
    vec_set_length(&camera_object->unk_10, &camera_object->unk_10, 1.0f);
    vec3_cross(camera_object->unk_20, &camera_object->unk_10, camera_object);
}
/* localdecomp:end func_L39_00572B08 */
