#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "pvars/soldier_bot.h"


/* declared by functions of L20_003FB630.c, which this file was cut from */
extern s32 soldier_bot_l20_in_thruster_anim(void *);

/* localdecomp:start func_L20_003FEBA8 */
#include "vu0.h"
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
void soldier_bot_l20_frame_end(struct Moby *moby) {
    struct SoldierBotVars *pvars = moby->pvar;
    vu0_v4 to_target;
    vu0_v4 inverse_rotation[3];
    f32 angle;

    timer_tick(&*(u8 *)&pvars->lose_timer);
    timer_tick_short(&*(u8 *)&pvars->unk_3D4);
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    joint_layer_target_scale_by_flag(&pvars->torso->bsphere, &pvars->layer[0], 3, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(final_boss_game_camera, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    vec_sub_ba(&to_target, &pvars->aim_point, &moby->position);
    matrix_invert_rotation(inverse_rotation, moby->matrix);
    vec_rotate_by_matrix(&to_target, &to_target, inverse_rotation);
    if (to_target.x > 0.0f || soldier_bot_l20_torso_in_aim_anim(&pvars->torso->bsphere) != 0) {
        vec_set_length(&to_target, &to_target, 1.0f);
        angle = fast_asin(to_target.y);
        angle_spring((s32)&pvars->torso->rotation.z, angle, (s32)&pvars->unk_3CC[0],
                          soldier_bot_l20_aim_gain * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_damping * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_max_speed * 0.017453292f * 0.020000001f, 0);
    } else {
        angle_spring((s32)&pvars->torso->rotation.z, 0.0f, (s32)&pvars->unk_3CC[0],
                          soldier_bot_l20_aim_gain * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_damping * 0.017453292f * 0.00040000002f,
                          soldier_bot_l20_aim_max_speed * 0.017453292f * 0.020000001f, 0);
    }
    if (moby->in_view != 0) {
        if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
            soldier_bot_l20_thruster_particles(moby);
            draw_callback2_add(soldier_bot_draw_thruster_glows, moby);
        }
        draw_callback2_add(soldier_bot_draw_joint_glows, moby);
    }
}
/* localdecomp:end func_L20_003FEBA8 */
