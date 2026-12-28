#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/enemy.h"


/* localdecomp:start func_L09_004054C8 */
#include "vu0.h"


__asm__(".extern D_L09_001DF904, 16");
extern struct CameraClasses *camera_classes_tyhrranosis_us;
extern struct Hero hero_us;
extern vu0_v4 vehicle_camera_offset_class_107e_us[];
extern vu0_v4 vehicle_camera_offsets_us[];
extern u8 camera_transform_tyhrranosis_us[];
extern u8 coll_result_tyhrranosis_us[];
__asm__(".extern D_L09_001DF7B8, 4");
extern f32 vehicle_camera_fov_default_us;
/* `game_spring` is (value, target, rate, gain, damping, cap); this file's later declaration
   has the two pointers first, and retail's argument order needs the real one: an alias */
extern f32 func_L01_00445168_004054C8(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, s32, f32);


/* Moves the vehicle camera each frame: eases it toward the class's follow offset (tilted and
   pulled by jumping and speed), smooths its height, and keeps it from passing through walls. */
void vehicle_camera_move_us(struct VehicleCameraRecord *obj)
{
    vu0_v4 off;
    vu0_v4 eye;
    vu0_v4 dir;
    vu0_v4 pos;
    vu0_v4 old;
    vu0_v4 tmp;
    vu0_v4 mat[4];
    vu0_v4 d;
    VehicleCameraData *table;
    s32 idx;
    s32 special;
    s32 hit;
    struct Moby *target;
    struct VehicleCamera2Vars *data;
    struct VehicleCameraMotion *state;
    struct Moby *ctx;
    u8 *x;
    u8 *m;
    u8 *v;
    struct Hero *hero;
    struct DamageRecord *r;
    struct VehicleCameraMoveRecord *g;
    f32 angle;
    f32 extra;
    f32 bias;

    table = camera_classes_tyhrranosis_us[obj->unk_84].cam;
    idx = obj->player;
    hero = &hero_us;
    special = 0;
    angle = 0.0f;
    extra = 0.0f;
    bias = 0.0f;
    *(vu0_q *)&dir = 0;
    dir.z = 1.0f;
    dir.w = 1.0f;
    ctx = hero->own_moby;
    ctx->collision = 0;
    qzero(&off);
    x = table->target[idx];
    if (x != 0) {
        target = x;
        if (target->oclass == 0x107E) {
            struct VehicleCamera2Vars *w = target->pvar;

            angle = w->tilt;
            dir = w->dir;
            off = vehicle_camera_offset_class_107e_us[0];
        } else if (target->oclass == 0x107C || target->oclass == 0x1A17) {
            f32 angleGoal = 0.0f;
            f32 offsetGoal = 0.0f;

            data = target->pvar;
            special = 1;
            state = data->motion;
            if (target->oclass == 0x1A17) {
                off.x = 7.0f;
                off.y = 0.0f;
                off.z = 2.5f;
                off.w = 1.0f;
            } else {
                off = vehicle_camera_offsets_us[state->unk_124];
            }
            if (state->unk_128 != 0) {
                angleGoal = 15.0f;
                offsetGoal = 1.5f;
            }
            bias = 0.0f;
            func_L01_00445168_004054C8(&table->unk_60[idx], angleGoal, &table->unk_70[idx], (DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(4000.0f) * NTSC_FRAME_TIME_SQUARED), bias);
            func_L01_00445168_004054C8(&table->unk_80[idx], offsetGoal, &table->unk_90[idx], 0.0035f, 0.1f, bias);
            extra = table->unk_80[idx];
            angle = table->unk_60[idx] * DEG_TO_RAD(1.0f);
            table->unk_100[idx]++;
            if (data->unk_713 == 0 &&
                ((VehicleCameraAimVarsUnk720 *)((VehicleCameraMoveVars *)(data))->unk_720)->unk_0C * NTSC_FRAME_TIME < state->unk_138 &&
                table->unk_100[idx] < 50) {
                if (state->unk_128 != 0) {
                    table->unk_C0[idx] = -1.25f;
                } else {
                    table->unk_C0[idx] = -0.5f;
                }
            } else {
                table->unk_C0[idx] = -1.5f;
            }
            if (table->unk_A0[idx] == vehicle_camera_fov_default_us) {
                table->unk_100[idx] = 0;
            }
            bias = table->unk_C0[idx];
        }
    } else {
        VehicleCameraMoveDataView *e = (obj->player * 0x460 + camera_transform_tyhrranosis_us);

        target = e->target;
    }
    pos = target->position;
    if (special) {
        func_L01_00445168_004054C8(&table->unk_E0[obj->player], pos.z, &table->unk_F0[obj->player], 0.11111111f, 0.041666668f, 0.0f);
        pos.z = table->unk_E0[obj->player];
    } else {
        table->unk_E0[obj->player] = pos.z;
    }
    off.x += extra + bias;
    m = obj->cam_data;
    v = m + 0x70;
    old = obj->prev_pos;
    if (angle != 0.0f) {
        f32 sn = fast_sin_us(angle);
        f32 cs = fast_cos_us(angle);
        tmp = off;
        off.x = cs * tmp.x - sn * tmp.z;
        off.y = tmp.y;
        off.z = sn * tmp.x + cs * tmp.z;
    }
    vec_scale_us(&mat[0], &target->matrix[0], -1.0f);
    mat[3] = pos;
    mat[2] = dir;
    vec3_cross_us(&mat[1], &mat[0], &dir);
    vec_set_length_us(&mat[1], &mat[1], 1.0f);
    vec3_cross_us(&mat[0], &mat[2], &mat[1]);
    vec4_transform_us(&tmp, &off, mat);
    vec_sub_ab(&d, &tmp, &pos);
    vec3_lerp_us(v, v, &d, 0.045f);
    dir = ((VehicleCameraMoveDataView2 *)m)->dir;
    vec_add_ab(&obj->prev_pos, &pos, &dir);
    qzero(&eye);
    r = moby_damage_record_us(target);
    if (r != 0) {
        vec_scale_us(&eye, &target->matrix[2], r->aim_height);
    }
    vec_add_ab(&eye, &eye, &pos);
    hit = 0;
    if (coll_line_us(&eye, &obj->prev_pos, 4, target, 0)) {
        g = coll_result_tyhrranosis_us;
        if (g->moby == 0 || ((struct Moby *)g->moby)->oclass == 0x1AD6) {
            vec_sub_ba(&tmp, &eye, &g->unk_1C[4]);
            vec_set_length_us(&dir, &tmp, 0.02f);
            hit = 1;
            vec_add_ab(&obj->prev_pos, &g->unk_1C[4], &dir);
        }
    }
    if (!hit && coll_line_us(&old, &obj->prev_pos, 4, 0, 0)) {
        g = coll_result_tyhrranosis_us;
        if (g->moby == 0 || ((struct Moby *)g->moby)->oclass == 0x1AD6) {
            vec_sub_ba(&tmp, &old, &g->unk_1C[4]);
            vec_set_length_us(&dir, &tmp, 0.02f);
            vec_add_ab(&obj->prev_pos, &g->unk_1C[4], &dir);
        }
    }
    if (coll_sphere_push(&obj->prev_pos, 4, 0, 0.25f)) {
        struct VehicleCameraMoveRecord *g2 = coll_result_tyhrranosis_us;

        if (g2->moby == 0) {
            obj->prev_pos = g2->prev_pos;
        }
        if (g2->moby != 0 && ((struct Moby *)g2->moby)->oclass == 0x1AD6) {
            vu0_v4 push;

            vec_set_length_us(&push, &g2->normal, 1.0f);
            vec_scale_us(&push, &push, 0.25f);
            vec_add_ab(&obj->prev_pos, &obj->prev_pos, &push);
        }
    }
    {
        struct Hero *h = &hero_us;
        struct Moby *moby = h->own_moby;

        moby->collision = moby->pclass->collision;
    }
}
/* localdecomp:end func_L09_004054C8 */
