#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003EA6E8 (src/levels/shared/L01_003E5700.c). */
#include "common.h"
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

/* localdecomp:start func_L01_003E8850 */
#include "vu0.h"

typedef struct {
    vu0_q pos;
    u8 pad10[0x30];
    vu0_q pos2;
    u8 pad50[0x20];
    u8 *unk70;
    u8 pad74[0x20];
    s32 idx;
    f32 unk98;
} FollowCameraObject;

typedef struct {
    u8 pad0[0x1C0];
    vu0_v4 unk1C0;
    u8 pad1D0[0x410 - 0x1D0];
    vu0_v4 unk410;
    u8 pad420[0x460 - 0x420];
} Cam_003EA6E8;

typedef struct {
    u8 pad0[0xA4];
    u8 unkA4[1];
} G_003EA6E8;

extern G_003EA6E8 display_is_50hz_us;
extern s32 camera_speed_options[][8];
extern f32 camera_stick_turn_speeds[] __attribute__((section(".sdata")));
extern Cam_003EA6E8 camera_transform_us[];
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern s32 D_L01_001DF698;
__asm__(".extern D_L01_001DF698, 4");
extern f32 D_L01_001DF69C;
__asm__(".extern D_L01_001DF69C, 4");
extern f32 D_L01_001DF704;
__asm__(".extern D_L01_001DF704, 4");

extern void func_003BF2A0_003E8850(void *, FollowCameraObject *);
extern f32 func_00389380(f32, f32);
extern void camera_platform_ride_us(FollowCameraObject *, void *);
extern void camera_follow_params_us(FollowCameraObject *);
extern void camera_follow_motion(FollowCameraObject *);
extern void camera_follow_arm_update(FollowCameraObject *);
extern void func_L01_003E4008_003E8850(FollowCameraObject *);
extern void func_00388F90(void *, void *, void *, f32);
extern void func_003890F8(void *, void *);
extern void func_00388E58(FollowCameraObject *, void *);

void camera_follow_update_us(FollowCameraObject *m)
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

    p = m->unk70 + 0x60;
    func_003BF2A0_003E8850(&q0, m);
    camera_stick_turn_speeds[m->idx] =
        ((f32)camera_speed_options[display_is_50hz_us.unkA4[0]][0] / 100.0f) * 0.0567232035f + 0.021816615f;
    src = &camera_transform_us[m->idx].unk1C0;
    pos = *src;
    d = pos.z - m->unk98;
    if (d > 0.0f) {
        if (d > D_L01_001DF704 * 0.0166666675f) {
            d = D_L01_001DF704 * 0.0166666675f;
        }
    } else if (d < 0.0f) {
        if (d < -(D_L01_001DF704 * 0.0166666675f)) {
            d = -(D_L01_001DF704 * 0.0166666675f);
        }
    }
    m->unk98 = m->unk98 + d;
    if (pos.z == 0.0f) {
        if (__builtin_fabsf(m->unk98) <= D_L01_001DF704 * 0.0166666675f) {
            m->unk98 = 0.0f;
        }
    }
    pos.z = m->unk98;
    vec_add_ab(&v, &pos, &camera_transform_us[m->idx].unk410);
    f = camera_transform_us[m->idx].unk1C0.w;
    if (level_custom_gravity_us != 0) {
        f = 0.0f;
    }
    v.w = func_00389380(f, camera_transform_us[m->idx].unk410.w);
    camera_platform_ride_us(m, &v);
    camera_follow_params_us(m);
    camera_follow_motion(m);
    camera_follow_arm_update(m);
    func_L01_003E4008_003E8850(m);
    if ((s8)p[0x10F] > 0) {
        p[0x10F]--;
        func_003BF2A0_003E8850(&q2, m);
        func_00388F90(&q1, &q0, &q2,
            D_L01_001DF69C + (1.0f - D_L01_001DF69C) * (1.0f - (f32)(s8)p[0x10F] / (f32)D_L01_001DF698));
        func_003890F8(&q1, mat);
        func_00388E58(m, mat);
        m->pos2 = m->pos;
    } else {
        p[0x10E] = 0;
    }
}
/* localdecomp:end func_L01_003E8850 */
