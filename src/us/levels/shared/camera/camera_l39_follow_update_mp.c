#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/camera_types.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_0056E670 */
#include "vu0.h"


extern struct MpPlayerSettings mp_player_settings_us;
extern s32 net_camera_speeds_us[][8];
extern f32 D_L39_00242518_0056F368[] __attribute__((section(".sdata")));
extern struct GameCamera D_L39_0024DF80_0056F368[];
extern s32 D_L39_00242B3C_0056F368;
__asm__(".extern D_L39_00242B3C_0056F368, 16");
extern s32 D_L39_0024B790_0056F368;
__asm__(".extern D_L39_0024B790_0056F368, 4");
extern f32 D_L39_0024B794_0056F368;
__asm__(".extern D_L39_0024B794_0056F368, 4");
extern f32 D_L39_0024B7FC_0056F368;
__asm__(".extern D_L39_0024B7FC_0056F368, 4");

extern void matrix_rotation_to_quaternion_us(void *, CameraL39FollowUpdateFollowCameraObject *);
extern u8 *hero_local_get_us(s32);
extern f32 angle_add_us(f32, f32);
extern void camera_platform_ride_us(CameraL39FollowUpdateFollowCameraObject *, void *);
extern void camera_follow_settings_mp_us(CameraL39FollowUpdateFollowCameraObject *);
extern void camera_follow_update_mp(CameraL39FollowUpdateFollowCameraObject *);
extern void camera_follow_arm_update(CameraL39FollowUpdateFollowCameraObject *);
extern void camera_end_of_frame_us(CameraL39FollowUpdateFollowCameraObject *);
extern void quat_nlerp_shortest_us(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin_us(void *, void *);
extern void copy_matrix_rows3_us(CameraL39FollowUpdateFollowCameraObject *, void *);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} CameraL39FollowUpdateMpIdx;


/* Per-frame update of the follow camera: looks up the player's camera speed setting, moves the
   camera's platform height towards the carry height by a limited step, runs the follow-camera
   stages, then eases the orientation from the old one while a blend counter is running. */
void camera_l39_follow_update_mp_us(CameraL39FollowUpdateFollowCameraObject *m)
{
    vu0_v4 q0;
    vu0_v4 q1;
    vu0_v4 q2;
    vu0_v4 v;
    vu0_v4 pos;
    vu0_v4 *src;
    f32 mat[16];
    u8 *p;
    s32 i;
    f32 d;
    f32 f;

    p = m->unk_70 + 0x60;
    matrix_rotation_to_quaternion_us(&q0, m);
    i = ((CameraL39FollowUpdateMpIdx *)hero_local_get_us(m->idx))->unk_2544;
    D_L39_00242518_0056F368[m->idx] =
        ((f32)net_camera_speeds_us[mp_player_settings_us.time[i]][i] / 100.0f) * (DEG_TO_RAD(BY_VERSION(195.0f, 120.0f, 195.0f)) * NTSC_FRAME_TIME) + DEG_TO_RAD(BY_VERSION(1.25f, 1.0f, 1.25f));
    src = &*(vu0_v4 *)&D_L39_0024DF80_0056F368[m->idx].hero_carry.x;
    pos = *src;
    d = pos.z - m->platform_z;
    if (d > 0.0f) {
        if (d > D_L39_0024B7FC_0056F368 * NTSC_FRAME_TIME) {
            d = D_L39_0024B7FC_0056F368 * NTSC_FRAME_TIME;
        }
    } else if (d < 0.0f) {
        if (d < -(D_L39_0024B7FC_0056F368 * NTSC_FRAME_TIME)) {
            d = -(D_L39_0024B7FC_0056F368 * NTSC_FRAME_TIME);
        }
    }
    m->platform_z = m->platform_z + d;
    if (pos.z == 0.0f) {
        if (fabsf(m->platform_z) <= D_L39_0024B7FC_0056F368 * NTSC_FRAME_TIME) {
            m->platform_z = 0.0f;
        }
    }
    pos.z = m->platform_z;
    vec_add_ab(&v, &pos, &D_L39_0024DF80_0056F368[m->idx].unk_410);
    f = D_L39_0024DF80_0056F368[m->idx].hero_carry.w;
    if (D_L39_00242B3C_0056F368 != 0) {
        f = 0.0f;
    }
    v.w = angle_add_us(f, D_L39_0024DF80_0056F368[m->idx].unk_410.w);
    camera_platform_ride_us(m, &v);
    camera_follow_settings_mp_us(m);
    camera_follow_update_mp(m);
    camera_follow_arm_update(m);
    camera_end_of_frame_us(m);
    if ((s8)p[0x10F] > 0) {
        p[0x10F]--;
        matrix_rotation_to_quaternion_us(&q2, m);
        quat_nlerp_shortest_us(&q1, &q0, &q2,
            D_L39_0024B794_0056F368 + (1.0f - D_L39_0024B794_0056F368) * (1.0f - (f32)(s8)p[0x10F] / (f32)D_L39_0024B790_0056F368));
        mat4_from_quat_frontbin_us(&q1, mat);
        copy_matrix_rows3_us(m, mat);
        m->pos2 = m->pos;
    } else {
        p[0x10E] = 0;
    }
}
/* localdecomp:end func_L39_0056E670 */
