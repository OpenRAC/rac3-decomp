#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L20_003FEBA8 (src/levels/20_final_boss/L20_003FEBA8.c) */
extern s32 soldier_bot_l20_in_thruster_anim(void *);

/* localdecomp:start func_L20_003FC898 */
#include "vu0.h"
typedef struct { u8 p0[0xF8]; u8 xF8[4]; } SoldierBotL20TorsoMoby;
typedef struct {
    u8 p0[0x220]; vu0_v4 v220; u8 p230[0xA0]; u8 x2D0[0xFC]; u8 x3CC[4]; u8 x3D0[4]; u8 x3D4[4];
    u8 p3D8[0x14]; SoldierBotL20TorsoMoby *x3EC;
} SoldierBotL20AimVars;
extern f32 D_L20_001E2E80_003FC898[];
__asm__(".extern D_L20_001E2E80_003FC898, 16");
__asm__(".extern D_L20_001DF630, 4");
__asm__(".extern D_L20_001DF634_003FC898, 4");
__asm__(".extern D_L20_001DF638_003FC898, 4");
extern f32 soldier_bot_l20_aim_gain_us;
extern f32 D_L20_001DF634_003FC898;
extern f32 D_L20_001DF638_003FC898;
extern s32 func_00388398(void *);
extern s32 func_003883C8(void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void matrix_invert_rotation(void *, void *);
extern void func_003888C8(void *, void *, void *);
extern s32 soldier_bot_l20_torso_in_aim_anim(void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388990(f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void soldier_bot_l20_thruster_particles_us(void *);
extern void draw_callback2_add(void *, void *);
extern void soldier_bot_draw_joint_glows(u8 *);
extern void soldier_bot_draw_thruster_glows(u8 *);

void soldier_bot_l20_frame_end_us(u8 *a0) {
    SoldierBotL20AimVars *p = *(SoldierBotL20AimVars **)(a0 + 0x68);
    vu0_v4 v;
    vu0_v4 m[3];
    f32 f;

    func_00388398(p->x3D0);
    func_003883C8(p->x3D4);
    if (*(u16 *)(a0 + 0x96) < 0xFFFF) {
        *(u16 *)(a0 + 0x96) = *(u16 *)(a0 + 0x96) + 1;
    }
    joint_layer_target_scale_by_flag_us(p->x3EC, p->x2D0, 3, 1, 2.5f);
    if (a0[0x31] != 0) {
        if (vec_distance_squared(D_L20_001E2E80_003FC898, a0 + 0x10) < 576.0f) {
            moby_ground_probe(a0);
            a0[0x6F] = 0x16;
        }
    }
    vec_sub_ba(&v, &p->v220, a0 + 0x10);
    matrix_invert_rotation(m, a0 + 0xC0);
    func_003888C8(&v, &v, m);
    if (v.x > 0.0f || soldier_bot_l20_torso_in_aim_anim(p->x3EC) != 0) {
        func_00388830(&v, &v, 1.0f);
        f = func_00388990(v.y);
        angle_spring((s32)p->x3EC->xF8, f, (s32)p->x3CC,
                          soldier_bot_l20_aim_gain_us * 0.017453292f * 0.00027777778450399637f,
                          D_L20_001DF634_003FC898 * 0.017453292f * 0.00027777778450399637f,
                          D_L20_001DF638_003FC898 * 0.017453292f * 0.01666666753590107f, 0);
    } else {
        angle_spring((s32)p->x3EC->xF8, 0.0f, (s32)p->x3CC,
                          soldier_bot_l20_aim_gain_us * 0.017453292f * 0.00027777778450399637f,
                          D_L20_001DF634_003FC898 * 0.017453292f * 0.00027777778450399637f,
                          D_L20_001DF638_003FC898 * 0.017453292f * 0.01666666753590107f, 0);
    }
    if (a0[0x31] != 0) {
        if (soldier_bot_l20_in_thruster_anim(a0) != 0) {
            soldier_bot_l20_thruster_particles_us(a0);
            draw_callback2_add(soldier_bot_draw_thruster_glows, a0);
        }
        draw_callback2_add(soldier_bot_draw_joint_glows, a0);
    }
}
/* localdecomp:end func_L20_003FC898 */
