#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/pad.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"


/* localdecomp:start func_L09_00405B60 */
#include "vu0.h"


__asm__(".extern D_L09_001DF904, 16");
extern struct CameraClasses *camera_classes_tyhrranosis_us;

extern VehicleCameraMoveView camera_invert_h_options_us[];
extern u8 camera_setting_us[];
extern u8 camera_transform_tyhrranosis_us[];
__asm__(".extern D_L09_001DF7B8, 4");
extern f32 vehicle_camera_fov_default_us;
extern f32 approach_float_us(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);

extern struct Pad *hero_pad_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0x240];
    /* 0x240 */ u8 *target;
} VehicleCameraAimDataView;


__asm__(".extern D_001D52FC, 16");
/* Aims the vehicle camera: sets the field of view (wider at high speed), picks the point to look
   at above the vehicle, and builds the camera's rotation basis toward it. */
void vehicle_camera_aim_us(struct CameraVehicleAimRecord *a0)
{
    vu0_v4 off;
    vu0_v4 pos;
    vu0_v4 up;
    vu0_v4 dir;
    vu0_v4 t40;
    vu0_v4 t50;
    s32 flag;
    s32 p;
    struct CameraClassesCam *cam;
    struct Moby *tgt;
    struct Moby *obj;
    struct VehicleCameraAimRecord *o;
    struct VehicleCamera2Vars *m;
    f32 *h;
    f32 fov;

    p = a0->player;
    flag = 1;
    cam = camera_classes_tyhrranosis_us[a0->unk_84].cam;
    fov = 80.0f;
    qzero(&off);
    *(vu0_q *)&up = 0;
    *(vu0_q *)&dir = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    dir.z = 1.0f;
    dir.w = 1.0f;
    h = (f32 *)(*(u8 **)&a0->unk_40[48] + 0x90);
    tgt = cam->target[p];
    if (tgt != 0) {
        obj = tgt;
        if (obj->oclass == 0x107E) {
            s32 b = camera_setting_us[0];
            f32 sign;
            f32 x;
            f32 t;
            f32 speed;

            m = obj->pvar;
            speed = 0.012f;
            sign = 1.0f;
            if (camera_invert_h_options_us[b].v != 0) {
                sign = -1.0f;
            }
#ifndef VERSION_ASIA
            if (b == 0) {
                sign = 1.0f;
            }
#endif
            x = hero_pad_us->rx * sign;
            up = m->dir;
            if (x > 0.01f) {
                t = -1.4f;
            } else if (x < -0.01f) {
                t = 1.4f;
            } else {
                t = 0.0f;
                speed = 0.009f;
            }
            game_spring(&cam->unk_40[p], &cam->unk_50[p], t, speed, 0.4f, 0.1f);
            if (m->unk_3BC != 0) {
                f32 a = angle_add_us(tgt->rotation.z, 1.5707964f);
                off.x = fast_cos_us(a) * cam->unk_40[p];
                off.y = fast_sin_us(a) * cam->unk_40[p];
                off.z = 0.0f;
            } else {
                dir = m->dir;
                flag = 0;
                vec_scale_us(&off, &m->unk_2E0, -cam->unk_40[p]);
            }
        } else if (obj->oclass == 0x107C || obj->oclass == 0x1A17) {
            o = ((struct VehicleCameraAimVars *)obj->pvar)->unk_6D0;
            if (((VehicleCameraAimVarsUnk720 *)((struct VehicleCameraAimVars *)((struct Moby *)o->unk_100)->pvar)->unk_720)->unk_0C * NTSC_FRAME_TIME < o->unk_138 &&
                cam->unk_B0[p] <= o->unk_138) {
                approach_float_us(&cam->unk_A0[p], 97.0f, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME);
            } else {
                approach_float_us(&cam->unk_A0[p], vehicle_camera_fov_default_us, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
            }
            fov = cam->unk_A0[p];
            cam->unk_B0[p] = o->unk_138;
        }
    } else {
        VehicleCameraAimDataView *e = (a0->player * 0x460 + camera_transform_tyhrranosis_us);
        obj = e->target;
    }
    camera_fov_set_us(a0->player, 0, 0, fov * DEG_TO_RAD(1.0f), 0.005f, 0.2f, 0.0f);
    t40 = *(vu0_v4 *)&obj->position;
    t40.z = cam->unk_E0[a0->player];
    pos = t40;
    if (flag != 0) {
        pos.z += *h;
    } else {
        vec_scale_us(&t50, &dir, *h);
        vec_add_ab(&pos, &pos, &t50);
    }
    vec_add_ba(&pos, &pos, &off);
    vec_sub_ba(a0, &pos, &a0->unk_30);
    vec_set_length_us(a0, a0, 1.0f);
    vec3_cross_us(&a0->unk_10, a0, &up);
    vec_set_length_us(&a0->unk_10, &a0->unk_10, 1.0f);
    vec3_cross_us(a0->unk_20, &a0->unk_10, a0);
}
/* localdecomp:end func_L09_00405B60 */
