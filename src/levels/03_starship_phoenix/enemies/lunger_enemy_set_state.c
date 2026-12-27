#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/enemies/lunger_enemy_set_state.h"
#include "pvars/starship_phoenix.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_animation_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/enemies_types.h"


typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ struct DamageRecord damage_record;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ struct TargetInfo target_info;
    /* 0x150 */ struct WalkerRecord walker;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ void *squad_moby;
    /* 0x254 */ u8 pad254[0x268 - 0x254];
    /* 0x268 */ s16 fade_frames;
    /* 0x26A */ s16 queue_place;
    /* 0x26C */ u8 pad26C[4];
    /* 0x270 */ u8 layer[0x80];
    /* 0x2F0 */ u8 landing_spot[0x10];
    /* 0x300 */ u8 *weapon;
    /* 0x304 */ u8 pad304[0x30C - 0x304];
    /* 0x30C */ f32 fade_step;
    /* 0x310 */ u8 unk_310[0x10];
} LobberVars;
void mat4_scale_uniform(void *, float);
void fx_ring_fan(void *, int, int, int, int, float);
void lunger_enemy_set_state(void *, s32);


/* localdecomp:start func_L03_0039FEF0 */
#include "vu0.h"


extern void moby_anim_blend(void *, s32, s32, s32);
extern void enemy_group_attack_order_release(void *);
extern void enemy_group_spread_angle(void *);
extern void vec_set_length(void *, void *, f32);
extern void walker_set_params(u8*a0, f32 a, f32 b, f32 c, f32 d);
extern void initialize_moby_transform_history(void *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);

/* Enters a lunger state: sets its animation and movement speeds; state 11 also aims a
   destination 6 units ahead and starts the dash trail. Then stores the state. */
void lunger_enemy_set_state(void *moby_ptr, s32 state) {
    struct Moby *moby = moby_ptr;
    LungerVars *pvars = moby->pvar;
    vu0_v4 offset;
    struct InitializeMobyTransformSound *trail;
    switch (state) {
    case 1:
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 0);
        break;
    case 2:
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 0);
    case 3:
        moby->mode_flags |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        enemy_group_attack_order_release(moby);
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 2);
        break;
    case 6: {
        LungerMoveParams *m = &pvars->move;
        m->speed = 0.016f;
        m->limit = 0.16000001f;
        m->acceleration = 0.016f;
        m->flags &= ~0x10;
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 2);
        break;
    }
    case 7:
        enemy_group_spread_angle(moby);
        if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 2);
        break;
    case 8:
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 2);
        break;
    case 9: {
        LungerMoveParams *m;
        enemy_group_spread_angle(moby);
        m = &pvars->move;
        m->speed = 0.0012f;
        m->limit = 0.060000002f;
        m->acceleration = 0.0012f;
        m->flags |= 0x10;
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    }
    case 10:
        pvars->flag = 0;
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 7);
        break;
    case 11:
        vec_set_length(&offset, &moby->matrix[0], 6.0f);
        trail = pvars->list;
        vec_add_ba(&pvars->destination, &moby->position, &offset);
        walker_set_params(moby, 0.120000005f, 1.0000001f,
                         0.0012566372f, 0.06283186f);
        pvars->move.flags |= 0x10;
        initialize_moby_transform_history(moby, trail);
        moby_trail_add(trail, 0x40, 1, 1.1f);
        moby_trail_add(trail, 0x30, 2, 1.1f);
        moby_trail_add(trail, 0x20, 3, 1.1f);
        moby_trail_add(trail, 0x10, 4, 1.1f);
        if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 2);
        break;
    case 12:
        if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 2);
        break;
    case 13: {
        LungerMoveParams *m = &pvars->move;
        m->speed = 0.0012f;
        m->limit = 0.060000002f;
        m->acceleration = 0.0012f;
        m->flags |= 0x10;
        if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 5, 2);
        break;
    }
    case 14: {
        LungerMoveParams *m = &pvars->move;
        m->speed = 0.00080000004f;
        m->limit = 0.040000003f;
        m->acceleration = 0.00080000004f;
        m->flags |= 0x10;
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 2);
        break;
    }
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L03_0039FEF0 */

/* localdecomp:start func_L03_003A02B0 */
f32 fast_atan2(f32, f32);
f32 angle_sub(f32, f32);
f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
f32 challenge_enemy_steer_around(s32, void *, void *, f32);
void walker_step_weaving(void *, void *, f32);
void enemy_group_spread_angle(void *);

/* Walks the lunger towards a point 'distance' units from the target, facing the target when bit
   0x10 of pvars+0x188 is set, and staying near its squad moby. */
void lunger_enemy_approach(struct Moby *moby, f32 distance) {
    struct LungerEnemyApproachVars *pvars = moby->pvar;
    f32 angle;
    void *yaw;
    if (pvars->walker_flags & 0x10) {
        yaw = &moby->rotation.z;
        angle = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
        angle_approach(yaw, pvars->rate, 0, angle, pvars->accel, pvars->top, pvars->mode);
    }
    vec_offset_by_angle_xy(&pvars->heading.x, &pvars->target_info.position.x, pvars->angle2, distance);
    angle = angle_sub(pvars->angle, pvars->angle2);
    angle = challenge_enemy_steer_around(pvars->unk_250, moby, &pvars->heading, angle * 0.15f);
    walker_step_weaving(moby, &pvars->heading, angle);
    enemy_group_spread_angle(moby);
}
/* localdecomp:end func_L03_003A02B0 */

/* localdecomp:start func_L03_003A0398 */
#include "vu0.h"
extern s32 ball_damage_hit_mobys[];
extern struct Hero hero;
extern void moby_point_position(void *, s32, void *);
extern s32 challenge_enemy_damage_flags(void *);
extern s32 challenge_enemy_damage_type(void *, s32);
extern s32 ball_damage_pushed(void *, void *, s32, s32, f32, f32, f32, s32, s32);
/* Damages whatever is in a sphere just ahead of the moby and returns how many mobys were hit;
   sets pvars+0x45A if the hero's body was one of them. */
s32 lunger_enemy_lunge_damage(struct Moby *moby) {
    struct LungerEnemyLungeVars *pvars = moby->pvar;
    vu0_v4 center;
    vu0_v4 forward;
    s32 damage_flags;
    s32 hit_count;
    s32 i;
    f32 damage;
    moby_point_position(moby, 0, &center);
    vec_set_length(&forward, moby->matrix, 0.25f);
    vec_add_ab(&center, &center, &forward);
    damage_flags = challenge_enemy_damage_flags(moby);
    damage = pvars->damage_record.damage;
    hit_count = ball_damage_pushed(moby, &center, damage_flags, challenge_enemy_damage_type(moby, 7), 0.25f, damage, 1.0f, 1, 0);
    for (i = 0; i < hit_count; i++) {
        if (ball_damage_hit_mobys[i] == (s32)hero.body_moby) {
            pvars->unk_45A = 1;
            break;
        }
    }
    return hit_count;
}
/* localdecomp:end func_L03_003A0398 */

/* localdecomp:start func_L03_003A04D0 */

/* Draw callback: draws a ring on the ground under the lunger, scrolling its texture; opacity
   follows the 0-15 counter at pvars+0x45B. */
void lunger_enemy_draw_ring(struct Moby *moby) {
    LungerGroundRing ring;
    struct LungerEnemyDrawRingVars *pvars = moby->pvar;
    f32 scroll;
    mat4_scale_uniform(&ring, 0.75f);
    ring.position = *(vu0_v4 *)&moby->position;
    ring.unk_28 = -0.85f;
    ring.position.z += 0.85f;
    scroll = pvars->scroll + 0.096f;
    pvars->scroll = scroll;
    if (1.0f < scroll) {
        pvars->scroll = scroll - 1.0f;
    }
    fx_ring_fan(&ring, 0x28,
                  ((s32)((pvars->unk_45B / 15.0f) * 255.0f) << 24) | 0xFF4040, 5, 1, pvars->scroll);
}
/* localdecomp:end func_L03_003A04D0 */

/* localdecomp:start func_L03_003A05D0 */
extern void lobber_enemy_init(struct Moby *);
extern void lobber_enemy_tick();
extern void lobber_enemy_set_state(void *, s32);
extern void lobber_enemy_approach(void *, f32);
extern void lobber_enemy_aim_landing(void *, void *, void *, s32);
extern void lobber_enemy_draw_marker(void *);
extern void lobbed_bomb_spawn(void *, void *, f32, f32, void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 walker_step_in_place_yaw(void *, f32);
extern s32 enemy_l03_group_token_take(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 challenge_enemy_may_attack(void *);
extern s16 enemy_group_attack_order_next(void *);
extern void draw_callback2_add(void *, void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);

/* Update for an enemy that lobs bombs. Fades in, closes on the target, waits for its turn, marks
   the landing spot, throws and waits for the outcome before moving again. */
void lobber_enemy_update(struct Moby *moby) {
    LobberVars *pvars;
    char launch_pos[16];
    f32 damage;
    f32 target_angle;
    u8 *v;
    s32 r;
    s32 t;

    lobber_enemy_init(moby);
    lobber_enemy_tick(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby)) {
            pvars->fade_step = 1.0f / (f32)pvars->fade_frames;
        }
        moby->opacity = (s32)((1.0f - pvars->fade_step * (f32)pvars->fade_frames) * 128.0f);
        if (timer_tick_short(&pvars->fade_frames)) {
            moby->opacity = 0x80;
            lobber_enemy_set_state(moby, 3);
        }
        if (pvars->weapon != 0) {
            pvars->weapon[0x23] = moby->opacity;
        }
        break;
    case 3:
        walker_step_in_place(moby);
        lobber_enemy_set_state(moby, 5);
    case 4:
        if (enemy_knockback_update(moby, &pvars->reaction.pulse.timer) & 2) {
            lobber_enemy_set_state(moby, 5);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            if (dist2_xy(&moby->position.x, &pvars->target_info.position.x) < 64.0f) {
                lobber_enemy_set_state(moby, 9);
            } else {
                lobber_enemy_set_state(moby, 6);
            }
        } else {
            lobber_enemy_set_state(moby, 0xE);
        }
        break;
    case 6:
        pvars->walker.flags &= ~0x10;
        target_angle = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
        walker_step_in_place_yaw(moby, target_angle);
        if (moby->anim_flags & 2) {
            lobber_enemy_set_state(moby, 7);
        }
        break;
    case 7:
        lobber_enemy_approach(moby, 3.0f);
        if (pvars->target_info.valid != 1 || !enemy_l03_group_token_take(pvars->squad_moby, moby) || dist2_xy(&moby->position.x, &pvars->target_info.position.x) < 16.0f) {
            lobber_enemy_set_state(moby, 8);
        }
        break;
    case 8:
        if (moby->anim_flags & 2) {
            if (pvars->target_info.valid != 1) {
                lobber_enemy_set_state(moby, 5);
            } else if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
                if (dist2_xy(&moby->position.x, &pvars->target_info.position.x) < 64.0f) {
                    lobber_enemy_set_state(moby, 9);
                } else {
                    lobber_enemy_set_state(moby, 6);
                }
            } else {
                lobber_enemy_set_state(moby, 0xE);
            }
        }
        break;
    case 9:
        lobber_enemy_approach(moby, 5.0f);
        if (pvars->target_info.valid != 1) {
            pvars->walker.flags &= ~0x10;
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 5);
        } else if (!enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 0xE);
        } else if (dist2_xy(&moby->position.x, &pvars->target_info.position.x) < 64.0f) {
            if (pvars->queue_place == -1) {
                pvars->queue_place = enemy_group_attack_order_next(moby);
            }
            if (challenge_enemy_may_attack(moby)) {
                lobber_enemy_set_state(moby, 0xA);
            }
        } else {
            pvars->walker.flags &= ~0x10;
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 5);
        }
        break;
    case 10: {
        u8 *landing_spot = pvars->landing_spot;
        lobber_enemy_approach(moby, 5.0f);
        r = moby_state_entered(moby);
        lobber_enemy_aim_landing(moby, landing_spot, 0, r & 0xFF);
        draw_callback2_add(lobber_enemy_draw_marker, moby);
        if (timer_tick_short(pvars->unk_310)) {
            lobber_enemy_set_state(moby, 0xB);
        }
        break;
    }
    case 11:
        lobber_enemy_approach(moby, 5.0f);
        if (anim_frame_reached(moby, 15.0f) && pvars->weapon != 0) {
            u8 *landing_point = pvars->landing_spot;
            s32 damage_flags;
            lobber_enemy_aim_landing(moby, landing_point, launch_pos, 0);
            damage = pvars->damage_record.damage;
            damage_flags = challenge_enemy_damage_flags(moby);
            r = challenge_enemy_damage_type(moby, 2);
            lobbed_bomb_spawn(launch_pos, landing_point, 0.120000005f, damage, moby, damage_flags, r);
        } else {
            if (moby_anim_frame_number(moby) < 15.0f) {
                lobber_enemy_aim_landing(moby, pvars->landing_spot, 0, 0);
                draw_callback2_add(lobber_enemy_draw_marker, moby);
            }
        }
        if (moby->anim_flags & 2) {
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 0xC);
        }
        break;
    case 12:
        lobber_enemy_approach(moby, 5.0f);
        switch (moby->class_byte) {
        case 0:
            break;
        case 1:
            lobber_enemy_set_state(moby, 0xD);
            break;
        case 2:
        case -1:
            lobber_enemy_set_state(moby, 5);
            break;
        }
        break;
    case 13:
        if (moby->anim_flags & 2) {
            lobber_enemy_set_state(moby, 5);
        }
        break;
    case 14:
        lobber_enemy_approach(moby, 8.0f);
        if (pvars->target_info.valid != 1) {
            pvars->walker.flags &= ~0x10;
            lobber_enemy_set_state(moby, 5);
        } else if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            pvars->walker.flags &= ~0x10;
            lobber_enemy_set_state(moby, 6);
        }
        break;
    case 1:
        break;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_003A05D0 */

/* localdecomp:start func_L03_003A0BF8 */
void lobber_enemy_reset(struct Moby *);
void lobber_enemy_activate(struct Moby *);
/* On the moby's first frame (state 0), fills in the lobber's pvars: walker settings, activate
   and reset callbacks and movement limits. */
void lobber_enemy_init(struct Moby *moby) {
    struct LobberEnemyVars *pvars;
    if (moby->state == 0) {
        pvars = moby->pvar;
        pvars->reaction.behavior = 0xFF;
        pvars->damage.hit_sound = 0;
        pvars->unk_23C = 0;
        pvars->reaction.state = 4;
        pvars->reaction.light_hit_sequence = 7;
        pvars->reaction.heavy_hit_sequence = 7;
        pvars->reaction.light_hit_key = 5;
        pvars->reaction.heavy_hit_key = 5;
        pvars->reaction.repel = 0.150000006f;
        pvars->reaction.finish_frame = 0xFF;
        pvars->reaction.death_sequence = 0xFF;
        pvars->reaction.hit_speed = 0.300000012f;
        pvars->reaction.hit_up_speed = 0.0200000014f;
        pvars->reaction.hit_acceleration = 0.0100000007f;
        pvars->reaction.hit_fall_acceleration = 0.0140000004f;
        pvars->reaction.damping = 0.000800000038f;
        pvars->damage.look_distance = 0x14;
        pvars->damage.look_height = 0xE;
        pvars->damage.aim_height = 1.0f;
        pvars->max_slope = 1.57079637f;
        pvars->turn_limit = 0.244346097f;
        pvars->gravity = 0.196000025f;
        pvars->reaction.probe_range = 0.5f;
        pvars->reaction.probe_offset = 0.5f;
        pvars->walker_radius = 0.5f;
        pvars->clearance = 0.5f;
        pvars->step_up = 0.5f;
        pvars->step_down = 0.5f;
        pvars->stop_distance = 0.5f;
        pvars->unk_254 = lobber_enemy_activate;
        pvars->unk_258 = lobber_enemy_reset;
        pvars->unk_26D = 2;
        walker_set_params(moby, 0.00120000006f, 0.0600000024f, 0.00125663716f, 0.0628318563f);
        pvars->unk_26A = -1;
        lobber_enemy_reset(moby);
        pvars->weapon = 0;
    }
}
/* localdecomp:end func_L03_003A0BF8 */

/* localdecomp:start func_L03_003A0DA0 */
void draw_callback2_add(void *, void *);
s32 enemy_take_hit(void *, void *, s32, s32, s32);
void enemy_group_attack_order_release(void *);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void moby_play_sound(s32, s32, void *);
void challenge_enemy_think(void *);
void moby_point_position(void *, s32, void *);
void moby_joint_matrix(void *, s32, void *);
void copy_matrix_rows3(void *, void *);
void vec_set_length(void *, void *, f32);
void moby_update_bounds(void *);
f32 fast_atan2(f32, f32);
f32 angle_sub(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
void lobber_enemy_draw_ring(void *);
extern u8 game_camera_position[];
/* Per-frame housekeeping for the lobber: ground ring, hit reactions, death, the held weapon,
   upper-body aim and ground probe. */
void lobber_enemy_tick(struct Moby *moby) {
    LobberTickVars *pvars;
    char joint_matrix[0x40];
    f32 scale;
    f32 aim_angle;
    pvars = moby->pvar;
    if (moby->state == 1) return;
    if (pvars->walker.ground_material == 1) {
        draw_callback2_add(lobber_enemy_draw_ring, moby);
        if (pvars->timer < 15) pvars->timer++;
    } else if (pvars->timer != 0) {
        draw_callback2_add(lobber_enemy_draw_ring, moby);
        pvars->timer--;
    }
    if (enemy_take_hit(moby, &pvars->reaction.pulse.timer, 0, 0, 0)) enemy_group_attack_order_release(moby);
    if (pvars->damage.health <= 0.0f) {
        challenge_enemy_death_burst(moby, 15, 2);
        challenge_enemy_kill(moby);
        moby_play_sound(6, 0, moby);
        return;
    }
    if (pvars->damage.swallowed != 0 || pvars->damage.sucked_in != 0 || pvars->damage.life_state == 2) {
        challenge_enemy_kill(moby);
        return;
    }
    challenge_enemy_think(moby);
    if (pvars->unk_300 != 0) {
        scale = 1.0f;
        moby_point_position(moby, 0, pvars->unk_300 + 0x10);
        moby_joint_matrix(moby, 0, joint_matrix);
        copy_matrix_rows3(pvars->unk_300 + 0xC0, joint_matrix);
        vec_set_length(pvars->unk_300 + 0xC0, pvars->unk_300 + 0xC0, scale);
        vec_set_length(pvars->unk_300 + 0xD0, pvars->unk_300 + 0xD0, scale);
        vec_set_length(pvars->unk_300 + 0xE0, pvars->unk_300 + 0xE0, scale);
        moby_update_bounds(pvars->unk_300);
    }
    if (moby->state >= 6) {
        aim_angle = angle_sub(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), moby->rotation.z);
        pvars->aim_angle = aim_angle;
        if (aim_angle > 1.04719758f) pvars->aim_angle = 1.04719758f; else if (aim_angle < -1.04719758f) pvars->aim_angle = -1.04719758f;
    }
    joint_layer_drive(moby, pvars->layer, 1, 0.0432000011f, 0.432000041f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(game_camera_position, &moby->position.x) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 22;
        }
    }
}
/* localdecomp:end func_L03_003A0DA0 */

/* localdecomp:start func_L03_003A1050 */
void moby_remove(s32);
void challenge_enemy_retire(void *);
void lobber_enemy_set_state(void *, s32);

/* Reset callback for the lobber: removes its weapon moby, resets the shared enemy state and goes
   to state 1. */
void lobber_enemy_reset(struct Moby *moby) {
    s32 weapon;
    struct LobberEnemyVars *pvars;

    pvars = moby->pvar;
    weapon = pvars->weapon;
    if (weapon != 0) {
        moby_remove(weapon);
        pvars->weapon = 0;
    }
    challenge_enemy_retire(moby);
    lobber_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L03_003A1050 */

/* localdecomp:start func_L03_003A10A8 */
void *moby_spawn(s32, s32);
void moby_update_bounds(void *);
void moby_lights_from_hero(u8 *);
s32 class_sound_play(s32, s32, s32, s32);
void challenge_enemy_revive(void *);
void lobber_enemy_set_state(void *, s32);

/* Activate callback for the lobber: spawns its weapon (class 0x18FB) as an attached moby, plays
   a spawn sound and goes to state 2 (fade in). */
void lobber_enemy_activate(struct Moby *moby) {
    struct LobberEnemyActivateVars *pvars;
    struct Moby *weapon;
    void *weapon_moby;

    pvars = moby->pvar;
    weapon = moby_spawn(0x18FB, 0x80);
    pvars->weapon = weapon;
    if (weapon != 0) {
        weapon->mode_flags = (u16) ((weapon->mode_flags) | 0x100);
        ((struct Moby *)pvars->weapon)->draw_dist = (u16) (moby->draw_dist);
        ((struct Moby *)pvars->weapon)->in_view = (u8) (moby->in_view);
        ((struct Moby *)pvars->weapon)->update_dist = 0;
        weapon_moby = pvars->weapon;
        pvars->weapon_moby = weapon_moby;
        moby_lights_from_hero(weapon_moby);
        moby_update_bounds((pvars->weapon));
    }
    class_sound_play(4, 4, moby, 0x197C);
    challenge_enemy_revive(moby);
    lobber_enemy_set_state(moby, 2);
}
/* localdecomp:end func_L03_003A10A8 */
