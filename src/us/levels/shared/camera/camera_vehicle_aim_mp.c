#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_audio_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_00571DF8 */
#include "vu0.h"




__asm__(".extern D_L39_0024B950, 16");
extern struct LevelCamerasMp *level_cameras_mp_us;

extern struct MpPlayerSettings mp_player_settings_us;
extern s32 net_camera_invert_x_us[][8];
__asm__(".extern D_L39_0024B870, 8");
extern f32 vehicle_camera_fov_mp_us[] __attribute__((section(".sdata")));
extern struct MpHero *hero_local_get_us(s32);
extern u8 *vehicle_find_by_moby(struct Moby *);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x720];
    /* 0x720 */ u8 *unk_720;
} CameraVehicleAimVarsView;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} CameraVehicleAimVarsViewUnk720;



/* Computes the camera's field of view and orientation for the player's target object (80 degrees by
 * default), using game_spring, approach and vec_set_length, and sets the field of view with
 * camera_fov_set. */
void camera_vehicle_aim_mp_us(struct CameraVehicleAimRecord *a0)
{
    vu0_v4 off;
    vu0_v4 pos;
    vu0_v4 up;
    vu0_v4 dir;
    vu0_v4 t40;
    vu0_v4 t50;
    s32 flag;
    s32 p;
    struct LevelCamerasMpInfo *cam;
    struct MpHero *pl;
    struct Moby *tgt;
    struct Moby *obj;
    struct CameraVehicleAimVehicleInfo *o;
    struct CameraVehicleAimVars *m;
    f32 *h;
    f32 fov;

    p = a0->player;
    flag = 1;
    cam = level_cameras_mp_us[a0->unk_84].info;
    fov = 80.0f;
    pl = hero_local_get_us(p);
    qzero(&off);
    *(vu0_q *)&up = 0;
    *(vu0_q *)&dir = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    dir.z = 1.0f;
    dir.w = 1.0f;
    h = (*(u8 **)&a0->unk_40[48] + 0x90);
    tgt = cam->state[p];
    if (tgt != 0) {
        obj = tgt;
        o = vehicle_find_by_moby(obj);
        fov = vehicle_camera_fov_mp_us[o->vehicle_camera_fov_index];
        if (obj->oclass == 0x107E) {
            s32 s = pl->player_index;
            s32 b = mp_player_settings_us.time[s];
            f32 sign;
            f32 x;
            f32 t;
            f32 speed;

            m = obj->pvar;
            speed = 0.012f;
            sign = 1.0f;
            if (net_camera_invert_x_us[b][s] != 0) {
                sign = -1.0f;
            }
#ifndef VERSION_ASIA
            if (b == 0) {
                sign = 1.0f;
            }
#endif
            x = ((struct MenuReadButtonsRepeatRecord *)pl->pad)->unk_100 * sign;
            if ((f32)pl->timer_320 > 0.0f) {
                x = 0.0f;
            }
            up = m->unk_3C0;
            if (x > 0.01f) {
                t = -1.4f;
            } else if (x < -0.01f) {
                t = 1.4f;
            } else {
                t = 0.0f;
                speed = 0.009f;
            }
            game_spring(&cam->height[p], &cam->side_velocity[p], t, speed, 0.4f, 0.1f);
            if (m->unk_3BC != 0) {
                f32 a = angle_add_us(tgt->rotation.z, 1.5707964f);
                off.x = fast_cos_us(a) * cam->height[p];
                off.y = fast_sin_us(a) * cam->height[p];
                off.z = 0.0f;
            } else {
                dir = m->unk_3C0;
                flag = 0;
                vec_scale_us(&off, &m->unk_2E0, -cam->height[p]);
            }
        } else if (obj->oclass == 0x107C || obj->oclass == 0x1A17) {
            if (((CameraVehicleAimVarsViewUnk720 *)((CameraVehicleAimVarsView *)((struct Moby *)o->unk_2D0)->pvar)->unk_720)->unk_0C * NTSC_FRAME_TIME < o->unk_310 &&
                cam->unk_B0[p] <= o->unk_310) {
                approach_float_us(&cam->fov_degrees[p], 97.0f, DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME);
            } else {
                approach_float_us(&cam->fov_degrees[p], vehicle_camera_fov_mp_us[0], DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
            }
            fov = cam->fov_degrees[p];
            cam->unk_B0[p] = o->unk_310;
        }
    } else {
        obj = pl->body_moby;
    }
    camera_fov_set_us(a0->player, 0, 0, fov * DEG_TO_RAD(1.0f), 0.005f, 0.2f, 0.0f);
    t40 = *(vu0_v4 *)&obj->position;
    t40.z = cam->target_z[a0->player];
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
/* localdecomp:end func_L39_00571DF8 */
