#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

typedef struct { u8 pad0[0x394]; s32 x394; u8 pad1[0x5C]; s16 x3F4; } SoldierBotL20AnimVars;
typedef struct { u8 pad0[0x68]; SoldierBotL20AnimVars *x68; } SoldierBotL20Moby;

/* declared by functions of L20_003FB630.c, which this file was cut from */
extern s32 soldier_bot_l20_in_thruster_anim(void *);

/* localdecomp:start func_L20_003FEBA8 */
#include "vu0.h"
typedef struct { u8 p0[0xF8]; u8 xF8[4]; } SoldierBotL20TorsoMoby;
typedef struct {
    u8 p0[0x220]; vu0_v4 v220; u8 p230[0xA0]; u8 x2D0[0xFC]; u8 x3CC[4]; u8 x3D0[4]; u8 x3D4[4];
    u8 p3D8[0x14]; SoldierBotL20TorsoMoby *x3EC;
} SoldierBotL20AimVars;
extern f32 final_boss_game_camera[];
__asm__(".extern D_L20_001E2E80, 16");
__asm__(".extern D_L20_001DF5F0, 4");
__asm__(".extern D_L20_001DF5F4, 4");
__asm__(".extern D_L20_001DF5F8, 4");
extern f32 soldier_bot_l20_aim_gain;
extern f32 soldier_bot_l20_aim_damping;
extern f32 soldier_bot_l20_aim_max_speed;
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 soldier_bot_l20_torso_in_aim_anim(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_asin(f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void soldier_bot_l20_thruster_particles(void *);
extern void draw_callback2_add(void *, void *);
extern void soldier_bot_draw_joint_glows(u8 *);
extern void soldier_bot_draw_thruster_glows(u8 *);

/* Per-frame upkeep: ticks two timers and the frame counter, turns a joint of the companion
   toward the target point at pvars +0x220 (or lets it settle back when the target is behind),
   and queues the draw callbacks while the moby is visible. */
void soldier_bot_l20_frame_end(u8 *moby) {
    SoldierBotL20AimVars *pvars = *(SoldierBotL20AimVars **)(moby + 0x68);
    vu0_v4 to_target;
    vu0_v4 inverse_rotation[3];
    f32 angle;

    timer_tick(pvars->x3D0);
    timer_tick_short(pvars->x3D4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    joint_layer_target_scale_by_flag(pvars->x3EC, pvars->x2D0, 3, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(final_boss_game_camera, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    vec_sub_ba(&to_target, &pvars->v220, moby + 0x10);
    matrix_invert_rotation(inverse_rotation, moby + 0xC0);
    vec_rotate_by_matrix(&to_target, &to_target, inverse_rotation);
    if (to_target.x > 0.0f || soldier_bot_l20_torso_in_aim_anim(pvars->x3EC) != 0) {
        vec_set_length(&to_target, &to_target, 1.0f);
        angle = fast_asin(to_target.y);
        angle_spring((s32)pvars->x3EC->xF8, angle, (s32)pvars->x3CC,
                          soldier_bot_l20_aim_gain * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_damping * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_max_speed * 0.017453292f * 0.020000001f, 0);
    } else {
        angle_spring((s32)pvars->x3EC->xF8, 0.0f, (s32)pvars->x3CC,
                          soldier_bot_l20_aim_gain * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_damping * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_max_speed * 0.017453292f * 0.020000001f, 0);
    }
    if (moby[0x31] != 0) {
        if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
            soldier_bot_l20_thruster_particles(moby);
            draw_callback2_add(soldier_bot_draw_thruster_glows, moby);
        }
        draw_callback2_add(soldier_bot_draw_joint_glows, moby);
    }
}
/* localdecomp:end func_L20_003FEBA8 */
