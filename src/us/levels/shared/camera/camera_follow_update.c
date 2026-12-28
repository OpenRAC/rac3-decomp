#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/globals_ui.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L01_003E8850 */
#include "vu0.h"


extern struct DisplayIs50hz display_is_50hz_us;
extern s32 camera_speed_options[][8];
extern f32 camera_stick_turn_speeds[] __attribute__((section(".sdata")));
extern struct CameraTransform camera_transform_us[];
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern s32 D_L01_001DF698;
__asm__(".extern D_L01_001DF698, 4");
extern f32 D_L01_001DF69C;
__asm__(".extern D_L01_001DF69C, 4");
extern f32 D_L01_001DF704;
__asm__(".extern D_L01_001DF704, 4");

extern void func_003BF2A0_003E8850(void *, CameraL39FollowUpdateFollowCameraObject *);
extern f32 angle_add_us(f32, f32);
extern void camera_platform_ride_us(CameraL39FollowUpdateFollowCameraObject *, void *);
extern void camera_follow_params_us(CameraL39FollowUpdateFollowCameraObject *);
extern void camera_follow_motion(CameraL39FollowUpdateFollowCameraObject *);
extern void camera_follow_arm_update(CameraL39FollowUpdateFollowCameraObject *);
extern void func_L01_003E4008_003E8850(CameraL39FollowUpdateFollowCameraObject *);
extern void quat_nlerp_shortest_us(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin_us(void *, void *);
extern void copy_matrix_rows3_us(CameraL39FollowUpdateFollowCameraObject *, void *);

/* The follow camera's per-frame update: sets stick speed from the options, applies the platform
   carry (limiting how fast its height changes), then runs the parameter, motion, arm and
   end-of-frame steps. While a blend count remains it interpolates the orientation from the
   previous one. */
void camera_follow_update_us(CameraL39FollowUpdateFollowCameraObject *m)
{
    vu0_v4 q0;
    vu0_v4 q1;
    vu0_v4 q2;
    vu0_v4 v;
    vu0_v4 pos;
    vu0_v4 *src;
    f32 mat[16];
    u8 *p;
    f32 d;
    f32 f;

    p = m->unk_70 + 0x60;
    func_003BF2A0_003E8850(&q0, m);
    camera_stick_turn_speeds[m->idx] =
        ((f32)camera_speed_options[display_is_50hz_us.view_setting][0] / 100.0f) * (DEG_TO_RAD(BY_VERSION(195.0f, 120.0f, 195.0f)) * NTSC_FRAME_TIME) + DEG_TO_RAD(BY_VERSION(1.25f, 1.0f, 1.25f));
    src = &camera_transform_us[m->idx].hero_carry;
    pos = *src;
    d = pos.z - m->platform_z;
    if (d > 0.0f) {
        if (d > D_L01_001DF704 * NTSC_FRAME_TIME) {
            d = D_L01_001DF704 * NTSC_FRAME_TIME;
        }
    } else if (d < 0.0f) {
        if (d < -(D_L01_001DF704 * NTSC_FRAME_TIME)) {
            d = -(D_L01_001DF704 * NTSC_FRAME_TIME);
        }
    }
    m->platform_z = m->platform_z + d;
    if (pos.z == 0.0f) {
        if (__builtin_fabsf(m->platform_z) <= D_L01_001DF704 * NTSC_FRAME_TIME) {
            m->platform_z = 0.0f;
        }
    }
    pos.z = m->platform_z;
    vec_add_ab(&v, &pos, &camera_transform_us[m->idx].unk_410);
    f = camera_transform_us[m->idx].hero_carry.w;
    if (level_custom_gravity_us != 0) {
        f = 0.0f;
    }
    v.w = angle_add_us(f, camera_transform_us[m->idx].unk_410.w);
    camera_platform_ride_us(m, &v);
    camera_follow_params_us(m);
    camera_follow_motion(m);
    camera_follow_arm_update(m);
    func_L01_003E4008_003E8850(m);
    if ((s8)p[0x10F] > 0) {
        p[0x10F]--;
        func_003BF2A0_003E8850(&q2, m);
        quat_nlerp_shortest_us(&q1, &q0, &q2,
            D_L01_001DF69C + (1.0f - D_L01_001DF69C) * (1.0f - (f32)(s8)p[0x10F] / (f32)D_L01_001DF698));
        mat4_from_quat_frontbin_us(&q1, mat);
        copy_matrix_rows3_us(m, mat);
        m->pos2 = m->pos;
    } else {
        p[0x10E] = 0;
    }
}
/* localdecomp:end func_L01_003E8850 */
