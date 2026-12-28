#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/final_boss_records.h"
#include "structs/moby.h"

extern s32 soldier_bot_l20_in_thruster_anim(void *);

/* localdecomp:start func_L20_003FC898 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ u8 angle[4];
} SoldierBotL20TorsoMoby;
typedef struct {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x90];
    /* 0x2D0 */ u8 unk_2D0[0xFC];
    /* 0x3CC */ u8 direction[4];
    /* 0x3D0 */ u8 unk_3D0[4];
    /* 0x3D4 */ u8 unk_3D4[4];
    /* 0x3D8 */ u8 unk_3D8[0x14];
    /* 0x3EC */ SoldierBotL20TorsoMoby *moby;
} SoldierBotL20AimVars;
extern f32 D_L20_001E2E80_003FC898[];
__asm__(".extern D_L20_001E2E80_003FC898, 16");
__asm__(".extern D_L20_001DF630, 4");
__asm__(".extern D_L20_001DF634_003FC898, 4");
__asm__(".extern D_L20_001DF638_003FC898, 4");
extern f32 soldier_bot_l20_aim_gain_us;
extern f32 D_L20_001DF634_003FC898;
extern f32 D_L20_001DF638_003FC898;
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 soldier_bot_l20_torso_in_aim_anim(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_asin_us(f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void soldier_bot_l20_thruster_particles_us(void *);
extern void draw_callback2_add(void *, void *);
extern void soldier_bot_draw_joint_glows(u8 *);
extern void soldier_bot_draw_thruster_glows(u8 *);

/* Per-frame upkeep: ticks two timers and the frame counter, turns a joint of the companion toward
   the target point at pvars +0x220 (or lets it settle back when the target is behind), and queues
   the draw callbacks while the moby is visible. */
void soldier_bot_l20_frame_end_us(struct Moby *a0) {
    SoldierBotL20AimVars *p = a0->pvar;
    vu0_v4 v;
    vu0_v4 m[3];
    f32 f;

    timer_tick_us(p->unk_3D0);
    timer_tick_short_us(p->unk_3D4);
    if (a0->state_time < 0xFFFF) {
        a0->state_time = a0->state_time + 1;
    }
    joint_layer_target_scale_by_flag_us(p->moby, p->unk_2D0, 3, 1, 2.5f);
    if (a0->in_view != 0) {
        if (vec_distance_squared(D_L20_001E2E80_003FC898, &a0->position) < 576.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x16;
        }
    }
    vec_sub_ba(&v, &p->target_info.position, &a0->position);
    matrix_invert_rotation(m, a0->matrix);
    vec_rotate_by_matrix_us(&v, &v, m);
    if (v.x > 0.0f || soldier_bot_l20_torso_in_aim_anim(p->moby) != 0) {
        vec_set_length_us(&v, &v, 1.0f);
        f = fast_asin_us(v.y);
        angle_spring((s32)p->moby->angle, f, (s32)p->direction,
                          soldier_bot_l20_aim_gain_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f,
                          D_L20_001DF634_003FC898 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f,
                          D_L20_001DF638_003FC898 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, 0);
    } else {
        angle_spring((s32)p->moby->angle, 0.0f, (s32)p->direction,
                          soldier_bot_l20_aim_gain_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f,
                          D_L20_001DF634_003FC898 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f,
                          D_L20_001DF638_003FC898 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, 0);
    }
    if (a0->in_view != 0) {
        if (soldier_bot_l20_in_thruster_anim(a0) != 0) {
            soldier_bot_l20_thruster_particles_us(a0);
            draw_callback2_add(soldier_bot_draw_thruster_glows, a0);
        }
        draw_callback2_add(soldier_bot_draw_joint_glows, a0);
    }
}
/* localdecomp:end func_L20_003FC898 */
