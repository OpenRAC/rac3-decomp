#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0056F368 (src/levels/shared/L39_0056F368.c). */
/* localdecomp:start func_L39_0056E670 */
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
} MpFollowCameraObject;

typedef struct {
    u8 pad0[0x1C0];
    vu0_v4 unk1C0;
    u8 pad1D0[0x410 - 0x1D0];
    vu0_v4 unk410;
    u8 pad420[0x460 - 0x420];
} MpFollowCameraCarryView;

typedef struct {
    u8 pad0[0xA4];
    u8 unkA4[1];
} CameraSpeedSelections;

extern CameraSpeedSelections mp_player_settings_us;
extern s32 net_camera_speeds_us[][8];
extern f32 D_L39_00242518_0056F368[] __attribute__((section(".sdata")));
extern MpFollowCameraCarryView D_L39_0024DF80_0056F368[];
extern s32 D_L39_00242B3C_0056F368;
__asm__(".extern D_L39_00242B3C_0056F368, 16");
extern s32 D_L39_0024B790_0056F368;
__asm__(".extern D_L39_0024B790_0056F368, 4");
extern f32 D_L39_0024B794_0056F368;
__asm__(".extern D_L39_0024B794_0056F368, 4");
extern f32 D_L39_0024B7FC_0056F368;
__asm__(".extern D_L39_0024B7FC_0056F368, 4");

extern void func_003BF2A0(void *, MpFollowCameraObject *);
extern u8 *hero_local_get(s32);
extern f32 func_00389380(f32, f32);
extern void camera_platform_ride_us(MpFollowCameraObject *, void *);
extern void camera_follow_settings_mp(MpFollowCameraObject *);
extern void camera_follow_update_mp(MpFollowCameraObject *);
extern void camera_follow_arm_update(MpFollowCameraObject *);
extern void func_U_L01_003E4008(MpFollowCameraObject *);
extern void func_00388F90(void *, void *, void *, f32);
extern void func_003890F8(void *, void *);
extern void func_00388E58(MpFollowCameraObject *, void *);

void func_L39_0056E670(MpFollowCameraObject *m)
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

    p = m->unk70 + 0x60;
    func_003BF2A0(&q0, m);
    i = *(s32 *)(hero_local_get(m->idx) + 0x2544);
    D_L39_00242518_0056F368[m->idx] =
        ((f32)net_camera_speeds_us[mp_player_settings_us.unkA4[i]][i] / 100.0f) * 0.0567232035f + 0.021816615f;
    src = &D_L39_0024DF80_0056F368[m->idx].unk1C0;
    pos = *src;
    d = pos.z - m->unk98;
    if (d > 0.0f) {
        if (d > D_L39_0024B7FC_0056F368 * 0.016666668f) {
            d = D_L39_0024B7FC_0056F368 * 0.016666668f;
        }
    } else if (d < 0.0f) {
        if (d < -(D_L39_0024B7FC_0056F368 * 0.016666668f)) {
            d = -(D_L39_0024B7FC_0056F368 * 0.016666668f);
        }
    }
    m->unk98 = m->unk98 + d;
    if (pos.z == 0.0f) {
        if (fabsf(m->unk98) <= D_L39_0024B7FC_0056F368 * 0.016666668f) {
            m->unk98 = 0.0f;
        }
    }
    pos.z = m->unk98;
    vec_add_ab(&v, &pos, &D_L39_0024DF80_0056F368[m->idx].unk410);
    f = D_L39_0024DF80_0056F368[m->idx].unk1C0.w;
    if (D_L39_00242B3C_0056F368 != 0) {
        f = 0.0f;
    }
    v.w = func_00389380(f, D_L39_0024DF80_0056F368[m->idx].unk410.w);
    camera_platform_ride_us(m, &v);
    camera_follow_settings_mp(m);
    camera_follow_update_mp(m);
    camera_follow_arm_update(m);
    func_U_L01_003E4008(m);
    if ((s8)p[0x10F] > 0) {
        p[0x10F]--;
        func_003BF2A0(&q2, m);
        func_00388F90(&q1, &q0, &q2,
            D_L39_0024B794_0056F368 + (1.0f - D_L39_0024B794_0056F368) * (1.0f - (f32)(s8)p[0x10F] / (f32)D_L39_0024B790_0056F368));
        func_003890F8(&q1, mat);
        func_00388E58(m, mat);
        m->pos2 = m->pos;
    } else {
        p[0x10E] = 0;
    }
}
/* localdecomp:end func_L39_0056E670 */
