#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_camera_move.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_vehicles_records.h"
#include "structs/pad.h"
#include "structs/camera.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"


/* localdecomp:start func_L09_00407670 */
#include "vu0.h"


__asm__(".extern D_L09_001DF884, 16");
extern struct CameraClasses *camera_classes_tyhrranosis;
extern struct Hero hero;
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
extern struct DamageRecord *moby_damage_record(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, s32, f32);


/* Moves the vehicle camera each frame: eases it toward the class's follow offset (tilted and
   pulled by jumping and speed), smooths its height, and keeps it from passing through walls. */
void vehicle_camera_move(struct VehicleCameraRecord *camera)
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
    struct Moby *target;
    struct VehicleCamera2Vars *vars;
    struct VehicleCameraMotion *motion;
    struct Moby *ctx;
    u8 *vehicle;
    u8 *m;
    u8 *smoothed_offset;
    struct Hero *ratchet;
    struct DamageRecord *r;
    struct CollResult *g;
    f32 tilt;
    f32 lift;
    f32 pull;

    cam_table = camera_classes_tyhrranosis[camera->unk_84].cam;
    player = camera->player;
    ratchet = &hero;
    smooth_height = 0;
    tilt = 0.0f;
    lift = 0.0f;
    pull = 0.0f;
    *(vu0_q *)&dir = 0;
    dir.z = 1.0f;
    dir.w = 1.0f;
    ctx = ratchet->own_moby;
    ctx->collision = 0;
    qzero(&offset);
    vehicle = cam_table->target[player];
    if (vehicle != 0) {
        target = vehicle;
        if (target->oclass == 0x107E) {
            struct VehicleCamera2Vars *w = target->pvar;

            tilt = w->tilt;
            dir = w->dir;
            offset = vehicle_camera_offset_class_107e[0];
        } else if (target->oclass == 0x107C || target->oclass == 0x1A17) {
            f32 angleGoal = 0.0f;
            f32 offsetGoal = 0.0f;

            vars = target->pvar;
            smooth_height = 1;
            motion = vars->motion;
            if (target->oclass == 0x1A17) {
                offset.x = 7.0f;
                offset.y = 0.0f;
                offset.z = 2.5f;
                offset.w = 1.0f;
            } else {
                offset = vehicle_camera_offsets[motion->unk_124];
            }
            if (motion->unk_128 != 0) {
                angleGoal = 15.0f;
                offsetGoal = 1.5f;
            }
            pull = 0.0f;
            game_spring_00407670(&cam_table->unk_60[player], angleGoal, &cam_table->unk_70[player], 0.0020943952f, 0.02792527f, pull);
            game_spring_00407670(&cam_table->unk_80[player], offsetGoal, &cam_table->unk_90[player], 0.00504f, 0.14400001f, pull);
            lift = cam_table->unk_80[player];
            tilt = cam_table->unk_60[player] * 0.017453292f;
            cam_table->unk_100[player]++;
            if (vars->unk_713 == 0 &&
                ((VehicleCameraAimVarsUnk720 *)((VehicleCameraMoveVars *)(vars))->unk_720)->unk_0C * 0.020000001f < motion->unk_138 &&
                cam_table->unk_100[player] < 42) {
                if (motion->unk_128 != 0) {
                    cam_table->unk_C0[player] = -1.25f;
                } else {
                    cam_table->unk_C0[player] = -0.5f;
                }
            } else {
                cam_table->unk_C0[player] = -1.5f;
            }
            if (cam_table->unk_A0[player] == vehicle_camera_fov_default) {
                cam_table->unk_100[player] = 0;
            }
            pull = cam_table->unk_C0[player];
        }
    } else {
        VehicleCameraMoveDataView *e = (camera->player * 0x460 + camera_transform_tyhrranosis);

        target = e->target;
    }
    pos = target->position;
    if (smooth_height) {
        game_spring_00407670(&cam_table->unk_E0[camera->player], pos.z, &cam_table->unk_F0[camera->player], 0.16000001f, 0.060000002f, 0.0f);
        pos.z = cam_table->unk_E0[camera->player];
    } else {
        cam_table->unk_E0[camera->player] = pos.z;
    }
    offset.x += lift + pull;
    m = camera->cam_data;
    smoothed_offset = m + 0x70;
    prev_pos = camera->prev_pos;
    if (tilt != 0.0f) {
        f32 sn = fast_sin(tilt);
        f32 cs = fast_cos(tilt);
        tmp = offset;
        offset.x = cs * tmp.x - sn * tmp.z;
        offset.y = tmp.y;
        offset.z = sn * tmp.x + cs * tmp.z;
    }
    vec_scale(&mat[0], &target->matrix[0], -1.0f);
    mat[3] = pos;
    mat[2] = dir;
    vec3_cross(&mat[1], &mat[0], &dir);
    vec_set_length(&mat[1], &mat[1], 1.0f);
    vec3_cross(&mat[0], &mat[2], &mat[1]);
    vec4_transform(&tmp, &offset, mat);
    vec_sub_ab(&d, &tmp, &pos);
    vec3_lerp(smoothed_offset, smoothed_offset, &d, 0.045f);
    dir = ((VehicleCameraMoveDataView2 *)m)->dir;
    vec_add_ab(&camera->prev_pos, &pos, &dir);
    qzero(&ray_start);
    r = moby_damage_record(target);
    if (r != 0) {
        vec_scale(&ray_start, &target->matrix[2], r->aim_height);
    }
    vec_add_ab(&ray_start, &ray_start, &pos);
    blocked = 0;
    if (coll_line(&ray_start, &camera->prev_pos, 4, target, 0)) {
        g = coll_result;
        if (g->moby == 0 || g->moby->oclass == 0x1AD6) {
            vec_sub_ba(&tmp, &ray_start, &g->pos);
            vec_set_length(&dir, &tmp, 0.02f);
            blocked = 1;
            vec_add_ab(&camera->prev_pos, &g->pos, &dir);
        }
    }
    if (!blocked && coll_line(&prev_pos, &camera->prev_pos, 4, 0, 0)) {
        g = coll_result;
        if (g->moby == 0 || g->moby->oclass == 0x1AD6) {
            vec_sub_ba(&tmp, &prev_pos, &g->pos);
            vec_set_length(&dir, &tmp, 0.02f);
            vec_add_ab(&camera->prev_pos, &g->pos, &dir);
        }
    }
    if (coll_sphere_push(&camera->prev_pos, 4, 0, 0.25f)) {
        struct CollResult *g2 = coll_result;

        if (g2->moby == 0) {
            camera->prev_pos = g2->corrected;
        }
        if (g2->moby != 0 && g2->moby->oclass == 0x1AD6) {
            vu0_v4 push;

            vec_set_length(&push, &g2->normal, 1.0f);
            vec_scale(&push, &push, 0.25f);
            vec_add_ab(&camera->prev_pos, &camera->prev_pos, &push);
        }
    }
    {
        struct Hero *h = &hero;
        struct Moby *moby = h->own_moby;

        moby->collision = moby->pclass->collision;
    }
}
/* localdecomp:end func_L09_00407670 */

/* localdecomp:start func_L09_00407D08 */
#include "vu0.h"


__asm__(".extern D_L09_001DF884, 16");

extern VehicleCameraMoveView camera_invert_h_options[];
extern u8 camera_setting[];
__asm__(".extern D_L09_001DF778, 4");
extern f32 approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);

extern struct Pad *hero_pad;


__asm__(".extern D_001D52FC, 16");
/* Aims the vehicle camera: sets the field of view (wider at high speed), picks the point to look
   at above the vehicle, and builds the camera's rotation basis toward it. */
void vehicle_camera_aim(struct CameraVehicleAimRecord *camera)
{
    vu0_v4 offset;
    vu0_v4 look_at;
    vu0_v4 up_axis;
    vu0_v4 target_up;
    vu0_v4 t40;
    vu0_v4 t50;
    s32 world_up;
    s32 player;
    struct CameraClassesCam *cam;
    struct Moby *vehicle;
    struct Moby *target;
    struct VehicleCameraAimRecord *o;
    struct VehicleCamera2Vars *vars;
    f32 *look_height;
    f32 fov;

    player = camera->player;
    world_up = 1;
    cam = camera_classes_tyhrranosis[camera->unk_84].cam;
    fov = 80.0f;
    qzero(&offset);
    *(vu0_q *)&up_axis = 0;
    *(vu0_q *)&target_up = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    target_up.z = 1.0f;
    target_up.w = 1.0f;
    look_height = (f32 *)(*(u8 **)&camera->unk_40[48] + 0x90);
    vehicle = cam->target[player];
    if (vehicle != 0) {
        target = vehicle;
        if (target->oclass == 0x107E) {
            s32 b = camera_setting[0];
            f32 sign;
            f32 x;
            f32 t;
            f32 speed;

            vars = target->pvar;
            speed = 0.012f;
            sign = 1.0f;
            if (camera_invert_h_options[b].v != 0) {
                sign = -1.0f;
            }
            if (b == 0) {
                sign = 1.0f;
            }
            x = hero_pad->rx * sign;
            up_axis = vars->dir;
            if (x > 0.01f) {
                t = -1.4f;
            } else if (x < -0.01f) {
                t = 1.4f;
            } else {
                t = 0.0f;
                speed = 0.009f;
            }
            game_spring(&cam->unk_40[player], &cam->unk_50[player], t, speed * 1.44f, 0.57600003f, 0.120000005f);
            if (vars->unk_3BC != 0) {
                f32 a = angle_add(vehicle->rotation.z, 1.5707964f);
                offset.x = fast_cos(a) * cam->unk_40[player];
                offset.y = fast_sin(a) * cam->unk_40[player];
                offset.z = 0.0f;
            } else {
                target_up = vars->dir;
                world_up = 0;
                vec_scale(&offset, &vars->unk_2E0, -cam->unk_40[player]);
            }
        } else if (target->oclass == 0x107C || target->oclass == 0x1A17) {
            o = ((struct VehicleCameraAimVars *)target->pvar)->unk_6D0;
            if (((VehicleCameraAimVarsUnk720 *)((struct VehicleCameraAimVars *)((struct Moby *)o->unk_100)->pvar)->unk_720)->unk_0C * 0.020000001f < o->unk_138 &&
                cam->unk_B0[player] <= o->unk_138) {
                approach_float(&cam->unk_A0[player], 97.0f, 0.34906587f);
            } else {
                approach_float(&cam->unk_A0[player], vehicle_camera_fov_default, 0.10471976f);
            }
            fov = cam->unk_A0[player];
            cam->unk_B0[player] = o->unk_138;
        }
    } else {
        VehicleCameraMoveDataView *e = (camera->player * 0x460 + camera_transform_tyhrranosis);
        target = e->target;
    }
    camera_fov_set(camera->player, 0, 0, fov * 0.017453292f, 0.005f, 0.2f, 0.0f);
    t40 = *(vu0_v4 *)&target->position;
    t40.z = cam->unk_E0[camera->player];
    look_at = t40;
    if (world_up != 0) {
        look_at.z += *look_height;
    } else {
        vec_scale(&t50, &target_up, *look_height);
        vec_add_ab(&look_at, &look_at, &t50);
    }
    vec_add_ba(&look_at, &look_at, &offset);
    vec_sub_ba(camera, &look_at, &camera->unk_30);
    vec_set_length(camera, camera, 1.0f);
    vec3_cross(&camera->unk_10, camera, &up_axis);
    vec_set_length(&camera->unk_10, &camera->unk_10, 1.0f);
    vec3_cross(camera->unk_20, &camera->unk_10, camera);
}
/* localdecomp:end func_L09_00407D08 */

/* localdecomp:start func_L09_00408150 */

/* Returns whether this player's requested camera mode is 0x1D, the hover vehicle's. */
s32 vehicle_camera_is_requested(struct CameraUpdate *camera) {
    struct VehicleCameraExitView *view = (struct VehicleCameraExitView *)(camera->player * 1120 + camera_transform_tyhrranosis);
    return view->unk_24C == 0x1D;
}
/* localdecomp:end func_L09_00408150 */

/* localdecomp:start func_L09_00408178 */
typedef struct {
    u8 pad0[0x20];
    u8 *unk_20[4];
} I_00408178;

extern u8 *camera_classes_tyhrranosis_00408178;
extern s32 hero_camera_request[];


/* Leaves the vehicle camera: unless the hero is in state 0x31, clears the camera and hero camera
   requests, forgets the followed vehicle and eases the field of view back to 63.6 degrees. */
void vehicle_camera_exit(struct VehicleCameraExitRecord *camera) {
    s32 player = camera->player;
    I_00408178 *cam_table = ((CameraClassesTyhrranosiEntry *)camera_classes_tyhrranosis_00408178)[camera->unk_84].cam_table;
    struct VehicleCameraExitView *view = camera_transform_tyhrranosis + player * 0x460;

    if (view->unk_250 != 0x31) {
        view->unk_2A3 = 0;
        camera->unk_7E = 2;
        view->unk_2C8 = 0.018f;
        view->unk_2B8 = 0.018f;
        view->unk_24C = 0;
        hero_camera_request[0] = 0;
        cam_table->unk_20[player] = 0;
        camera_fov_set(player, 0x1E, 3, (DEG_TO_RAD(13118441.0f) * NTSC_FRAME_TIME_SQUARED) * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
/* localdecomp:end func_L09_00408178 */
