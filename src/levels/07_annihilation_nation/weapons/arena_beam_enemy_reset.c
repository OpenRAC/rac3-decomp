#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003AA9C0 */
void arena_enemy_deactivate(void *);
void arena_beam_enemy_set_state(void *, s32);

/* Reset callback of the beam enemy: clears its turning flag and wheel angle, resets the shared
   enemy data and returns it to state 1. */
void arena_beam_enemy_reset(struct Moby *moby) {
    struct ArenaBeamEnemyL07Vars *pvars = moby->pvar;

    pvars->walker.flags &= -0x11;
    pvars->unk_53C = 0;
    arena_enemy_deactivate(moby);
    arena_beam_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L07_003AA9C0 */

/* localdecomp:start func_L07_003AAA08 */
void arena_enemy_activate();
void arena_beam_enemy_set_state(void *, s32);

/* Activate callback of the beam enemy: sets its scale to three quarters of its class's, switches
   it on and puts it in state 2. */
void arena_beam_enemy_activate(struct Moby *moby) {
    moby->scale = (f32) ((moby->pclass->scale) * 0.75f);
    arena_enemy_activate();
    arena_beam_enemy_set_state(moby, 2);
}
/* localdecomp:end func_L07_003AAA08 */

/* localdecomp:start func_L07_003AAA50 */
typedef struct {
    u8 pad_000[0x170];
    f32 accel;
    f32 decel;
    f32 top_speed;
    u8 pad_17C[0xC];
    s32 walk_flags;
    u8 pad_18C[0x3A4];
    s16 attack_timer;
    u8 beam_hit_hero;
    u8 firing_arm;
    s32 beam_scroll;
    s32 beam_extent;
} ArenaBeamEnemyVars;

/* Puts the beam enemy into a state: picks the animation, walking speed and timers that go with
   it. State 9 chooses at random which of the two arms fires. */
void arena_beam_enemy_set_state(void *moby_ptr, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern s32 rand_below(s32);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void arena_beam_enemy_pick_aim(struct Moby *);
    extern void moby_set_state(void *, s32, s32);
    struct Moby *moby = moby_ptr;
    struct ArenaBeamEnemyL07Vars *pvars = moby->pvar;

    switch (state) {
    case 1:
        break;
    case 2:
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 4:
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 4);
        }
        pvars->walker.accel = 6.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->walker.max_speed = 6.5f * 0.016666668f * 1.2f;
        pvars->walker.brake = 6.5f * 0.016666668f * 1.2f * 0.02f;
        moby->mode_flags |= 0x5000;
        break;
    case 6:
        pvars->walker.flags &= ~0x10;
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 4);
        }
        break;
    case 7:
        pvars->walker.flags &= ~0x10;
        pvars->walker.accel = 6.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->walker.brake = 6.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->walker.max_speed = 6.5f * 0.016666668f * 1.2f;
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 4);
        }
        break;
    case 8:
        pvars->walker.flags |= 0x10;
        pvars->walker.accel = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->walker.brake = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->walker.max_speed = 3.5f * 0.016666668f * 1.2f;
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 4);
        }
        break;
    case 9:
        pvars->beam_hit_hero = 0;
        pvars->beam_extent = 0;
        pvars->beam_scroll = 0;
        if (rand_below(2) != 0) {
            pvars->firing_arm = 0;
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
        } else {
            pvars->firing_arm = 1;
            if (moby->cur_seq != 9) {
                moby_anim_blend(moby, 9, 0, 2);
            }
        }
        break;
    case 10:
        class_sound_play(2, 0, moby, 0x19BD);
        pvars->attack_timer = 0x25;
        if (pvars->firing_arm == 0) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 2);
            }
        } else {
            if (moby->cur_seq != 0xA) {
                moby_anim_blend(moby, 0xA, 0, 2);
            }
        }
        break;
    case 11:
        arena_beam_enemy_pick_aim(moby);
        pvars->attack_timer = 0x25;
        if (pvars->firing_arm == 0) {
            if (moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, 2);
            }
        } else {
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 2);
            }
        }
        break;
    case 12:
        pvars->walker.flags |= 0x10;
        if (pvars->firing_arm == 0) {
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 2);
            }
        } else {
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 0, 2);
            }
        }
        break;
    case 13:
        if (moby->cur_seq != 0xE) {
            moby_anim_blend(moby, 0xE, 0, 2);
        }
        break;
    case 14:
        pvars->walker.flags |= 0x10;
        pvars->walker.accel = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->walker.brake = 3.5f * 0.016666668f * 1.2f * 0.02f;
        pvars->walker.max_speed = 3.5f * 0.016666668f * 1.2f;
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 4);
        }
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003AAA50 */

/* localdecomp:start func_L07_003AADB0 */
extern s32 annihilation_frame_counter;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ArenaBeamEnemy2VarsUnk240;

/* Walks the beam enemy towards the point the given radius from its target at its assigned
   bearing, steering round obstacles (refreshed every eighth frame), and turns it to face the way
   it moves or the reverse, whichever keeps it towards the target. */
void arena_beam_enemy_approach(struct Moby *moby, f32 radius) {
    extern void vec_offset_by_angle_xy(void *, void *, f32, f32);
    extern void arena_group_spread_angle(s32, void *, s32, s32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 arena_steer_turn(s32, void *, void *, f32);
    extern void walker_step_weaving(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 angle_add(f32, f32);
    extern f32 dist2_xy(void *, void *);
    extern f32 angle_between(f32, f32);
    extern f32 fast_atan2(f32 x, f32 y);
    extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
    vu0_v4 goal;
    vu0_v4 old_position;
    vu0_v4 movement;
    struct ArenaBeamEnemyVars *pvars = moby->pvar;
    u8 *position;
    f32 angle;

    vec_offset_by_angle_xy(&goal, &pvars->target_info.position, pvars->unk_254, radius);
    if ((annihilation_frame_counter & 7) == (((s32)moby >> 8) & 7)) {
        arena_group_spread_angle((s32)pvars->controller, moby, 0, 0, radius);
        pvars->yaw = arena_steer_turn((s32)pvars->controller, moby, &goal,
            angle_sub(pvars->unk_250, pvars->unk_254) * 0.15f);
    }
    position = &moby->position;
    old_position = moby->position;
    walker_step_weaving(moby, &goal, pvars->yaw);
    vec_sub_ba(&movement, &moby->position, &old_position);
    pvars->target_y = angle_add(pvars->target_y, vec3_dot(&movement, moby->matrix) / 0.3f);
    if ((pvars->walker_flags & 0x10) && dist2_xy(&old_position, position) > 0.0001f) {
        angle = fast_atan2(moby->position.x - old_position.x, moby->position.y - old_position.y);
        if (angle_between(fast_atan2(pvars->target_info.position.x - moby->position.x,
                                        pvars->target_info.position.y - moby->position.y), angle) > DEG_TO_RAD(90.0f)) {
            angle = angle_add(angle, 3.1415927f);
        }
        angle_approach(&moby->rotation.z, pvars->unk_204, 0, angle, pvars->accel, pvars->top, pvars->max_turn_speed);
    }
}
/* localdecomp:end func_L07_003AADB0 */

/* localdecomp:start func_L07_003AAF98 */
/* Chooses where the beam will end: 4 to 12 units from the firing arm towards the target, within
   15 degrees of the torso's facing, pulled back inside 24.8 units of the controller and dropped
   to ground height. Stores it at pvars +0x520. */
void arena_beam_enemy_pick_aim(struct Moby *moby) {
    extern void moby_joint_matrix(struct Moby *, s32, void *);
    extern f32 vec_distance_xy(void *a, void *b);
    extern f32 fast_atan2(f32 x, f32 y);
    extern f32 angle_wrap_front(f32 a);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 dist2_xy(void *, void *);
    extern void segment_clip_vertical_cylinder(void *, void *, f32 *, f32 *, void *, void *, void *, f32);
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    vu0_v4 joint[4];
    vu0_v4 muzzle;
    vu0_v4 offset;
    vu0_v4 aim_point;
    f32 crossing_t[4];
    vu0_v4 crossings[2];
    vu0_v4 center;
    struct ArenaBeamEnemy2Vars *pvars = moby->pvar;
    f32 distance, angle;
    s32 i, best;

    moby_joint_matrix(moby, pvars->unk_533 + 3, joint);
    muzzle = joint[3];
    distance = vec_distance_xy(&muzzle, &pvars->target_info.position);
    if (distance > 12.0f) {
        distance = 12.0f;
    } else if (distance < 4.0f) {
        distance = 4.0f;
    }
    angle = fast_atan2(pvars->target_info.position.x - muzzle.x, pvars->target_info.position.y - muzzle.y);
    angle = angle_wrap_front(angle - pvars->unk_2A8 - moby->rotation.z);
    if (angle > (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
        angle = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
    } else if (angle < -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
        angle = -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
    }
    angle = angle_wrap_front(angle + pvars->unk_2A8 + moby->rotation.z);
    offset.x = fast_cos(angle) * (distance + 1.0f);
    offset.y = fast_sin(angle) * (distance + 1.0f);
    offset.z = 0.0f;
    vec_add_ab(&aim_point, &muzzle, &offset);
    if (dist2_xy(pvars->unk_240 + 0x10, &aim_point) > 615.04f) {
        *(vu0_q *)&center = ((ArenaBeamEnemy2VarsUnk240 *)pvars->unk_240)->unk_10;
        segment_clip_vertical_cylinder(&crossings[0], &crossings[1], &crossing_t[0], &crossing_t[1], &muzzle, &aim_point, &center, 24.8f);
        best = -1;
        for (i = 0; i < 2; i++) {
            if (crossing_t[i] > 0.0f) {
                best = i;
            }
        }
        if (best != -1) {
            *(vu0_q *)&aim_point = *(vu0_q *)&crossings[best];
        }
    }
    aim_point.z = raycast_down_height_front(&aim_point, 0, 0, 0.5f);
    pvars->unk_520 = aim_point;
}
/* localdecomp:end func_L07_003AAF98 */

/* localdecomp:start func_L07_003AB200 */
extern void moby_point_position(struct Moby *a, s32 b, f32 *out);
extern f32 vec_distance_xy(void *a, void *b);
extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_wrap_front(f32 a);

typedef struct {
    /* 0x000 */ u8 pad_00[0x3C8];
    /* 0x3C8 */ f32 unk_3C8;
} ArenaBeamEnemyResetArmLayer;


/* Points the firing arm's joint layer at the beam's end point, setting its yaw relative to the
   torso and its pitch. */
void arena_beam_enemy_aim_arm(struct Moby *moby) {
    struct ArenaBeamEnemyVars *pvars;
    ArenaBeamEnemyResetArmLayer *arm_layer;
    f32 muzzle[3];
    f32 d;

    pvars = moby->pvar;
    moby_point_position(moby, pvars->unk_533 + 3, muzzle);
    d = fast_atan2(pvars->unk_520.x - muzzle[0], pvars->unk_520.y - muzzle[1]);
    d = angle_wrap_front((d - pvars->layer_260.rotation.z) - moby->rotation.z);
    arm_layer = (u8 *)pvars + pvars->unk_533 * 128;
    arm_layer->unk_3C8 = d;
    d = vec_distance_xy(muzzle, &pvars->unk_520);
    d = fast_atan2(d, pvars->unk_520.z - muzzle[2]);
    pvars = (u8 *)pvars + pvars->unk_533 * 128;
    pvars->layer_360.target.y = -d;
}
/* localdecomp:end func_L07_003AB200 */
