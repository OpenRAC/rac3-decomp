#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/camera_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00571780 */
#include "vu0.h"
extern struct LevelCamerasMp *level_cameras_mp_us;
__asm__(".extern D_L39_0024B950, 16");
extern vu0_v4 vehicle_camera_offsets_mp_us[];
__asm__(".extern D_001DFFE0_sda, 4");
extern f32 D_001DFFE0_sda;
extern struct CollResult coll_result_mp_us;
extern struct MpHero *hero_local_get_us(s32);
extern struct CameraVehicleVehicleInfo *vehicle_find_by_moby(struct Moby *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);


/* Positions the camera behind the player's target object (a vehicle or other class by id), working
 * out an offset, up vector and angle, and pushing the result out of collisions with
 * coll_sphere_push and game_spring smoothing. */
void camera_vehicle_move_mp_us(struct CameraVehicleCameraObject *a0)
{
    vu0_v4 off, pos, up, targetPos, oldPos, temp, axis, side, basis[2], delta, last;
    s32 p, smooth, hit;
    struct LevelCamerasMpInfo *cam;
    struct MpHero *pl;
    struct Moby *obj;
    struct CameraVehicleVehicleInfo *state;
    struct CameraVehicleMoveVehicleVars *vehicle;
    u8 *move;
    u8 *tgt;
    struct CameraVehicleVars *m;
    struct DamageRecord *data;
    f32 *h;
    f32 angle, height, extra, sn, cs, x, z;
    p = a0->player;
    smooth = 0;
    cam = level_cameras_mp_us[a0->level_cameras_index].info;
    angle = 0.0f;
    extra = 0.0f;
    height = 0.0f;
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    pl = hero_local_get_us(p);
    qzero(&off);
    tgt = cam->state[p];
    if (tgt != 0) {
        obj = tgt;
        state = vehicle_find_by_moby(obj);
        off = vehicle_camera_offsets_mp_us[state->unk_2FC];
        if (obj->oclass == 0x107E) {
            m = obj->pvar;
            angle = m->offset_pitch;
            up = *(vu0_v4 *)&m->unk_3C0;
        } else if (obj->oclass == 0x107C || obj->oclass == 0x1A17) {
            vehicle = ((struct Moby *)state->unk_2D0)->pvar;
            x = 0.0f;
            height = 0.0f;
            smooth = 1;
            if (obj->oclass == 0x1A17) {
                off.x = 7.0f;
                off.y = 0.0f;
                off.z = 2.5f;
                off.w = 1.0f;
            } else {
                off = vehicle_camera_offsets_mp_us[state->unk_2FC];
            }
            if (state->unk_300) {
                x = 15.0f;
                height = 1.5f;
            }
            game_spring(&cam->unk_60[p], &cam->unk_70[p], x, (DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(4000.0f) * NTSC_FRAME_TIME_SQUARED), 0.0f);
            game_spring(&cam->unk_80[p], &cam->unk_90[p], height, 0.0035f, 0.1f, 0.0f);
            extra = cam->unk_80[p];
            angle = cam->unk_60[p] * DEG_TO_RAD(1.0f);
            cam->unk_100[p]++;
            if (vehicle->unk_713 == 0 &&
                ((CameraVehicleMoveVehicleVarsUnk720 *)vehicle->unk_720)->unk_0C * NTSC_FRAME_TIME < state->unk_310 &&
                cam->unk_100[p] < 50) {
                if (state->unk_300)
                    cam->unk_C0[p] = -1.25f;
                else
                    cam->unk_C0[p] = -0.5f;
            } else {
                cam->unk_C0[p] = -1.5f;
            }
            if (cam->fov_degrees[p] == D_001DFFE0_sda)
                cam->unk_100[p] = 0;
            height = cam->unk_C0[p];
        }
    } else {
        obj = pl->body_moby;
    }
    targetPos = *(vu0_v4 *)&obj->position;
    if (smooth) {
        game_spring(&cam->target_z[a0->player], &cam->unk_F0[a0->player], targetPos.z, 0.11111111f, 0.041666668f, 0.0f);
        targetPos.z = cam->target_z[a0->player];
    } else {
        cam->target_z[a0->player] = targetPos.z;
    }
    off.x += extra + height;
    move = a0->camera_data;
    h = (move + 0x70);
    oldPos = *(vu0_v4 *)&a0->prev_position;
    if (angle != 0.0f) {
        sn = fast_sin_us(angle);
        cs = fast_cos_us(angle);
        temp = off;
        off.x = cs * temp.x - sn * temp.z;
        off.y = temp.y;
        off.z = sn * temp.x + cs * temp.z;
    }
    vec_scale_us(&axis, obj->matrix, -1.0f);
    basis[1] = targetPos;
    basis[0] = up;
    vec3_cross_us(&side, &axis, &up);
    vec_set_length_us(&side, &side, 1.0f);
    vec3_cross_us(&axis, basis, &side);
    vec4_transform_us(&temp, &off, &axis);
    vec_sub_ab(&delta, &temp, &targetPos);
    vec3_lerp_us(h, h, &delta, 0.045f);
    up = ((CameraVehicleMoveMpCameraData *)move)->unk_70;
    vec_add_ab(&a0->prev_position, &targetPos, &up);
    qzero(&pos);
    data = moby_damage_record_us(obj);
    if (data)
        vec_scale_us(&pos, &obj->matrix[2], data->aim_height);
    vec_add_ab(&pos, &pos, &targetPos);
    hit = 0;
    if (coll_line_us(&pos, &a0->prev_position, 4, obj, 0)) {
        if (!coll_result_mp_us.moby || coll_result_mp_us.moby->oclass == 0x1AD6) {
            vec_sub_ab(&temp, &pos, &coll_result_mp_us.pos);
            vec_set_length_us(&up, &temp, 0.02f);
            hit = 1;
            vec_add_ab(&a0->prev_position, &coll_result_mp_us.pos, &up);
        }
    }
    if (!hit && coll_line_us(&oldPos, &a0->prev_position, 4, 0, 0)) {
        if (!coll_result_mp_us.moby || ((struct Moby *)coll_result_mp_us.moby)->oclass == 0x1AD6) {
            vec_sub_ab(&temp, &oldPos, &coll_result_mp_us.pos);
            vec_set_length_us(&up, &temp, 0.02f);
            vec_add_ab(&a0->prev_position, &coll_result_mp_us.pos, &up);
        }
    }
    if (coll_sphere_push(&a0->prev_position, 4, 0, 0.25f)) {
        if (!(u8 *)coll_result_mp_us.moby)
            *(vu0_v4 *)&a0->prev_position = coll_result_mp_us.corrected;
        if ((u8 *)coll_result_mp_us.moby && ((struct Moby *)coll_result_mp_us.moby)->oclass == 0x1AD6) {
            vec_set_length_us(&last, &coll_result_mp_us.normal, 1.0f);
            vec_scale_us(&last, &last, 0.25f);
            vec_add_ab(&a0->prev_position, &a0->prev_position, &last);
        }
    }
}
/* localdecomp:end func_L39_00571780 */
