#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003A9DB0 */
extern void arena_beam_enemy_init(struct Moby *);
extern void arena_beam_enemy_common(struct Moby *);
extern s32 walker_step_in_place(void *);
extern s32 timer_tick_short(void *);
extern void arena_beam_enemy_set_state(void *, s32);
extern void walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 enemy_group_token_take(void *, void *);
extern void arena_beam_enemy_approach(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s16 arena_group_attack_order_next(void *);
extern s32 arena_group_may_attack(void *);
extern void arena_group_attack_order_release(void *);
extern void arena_beam_enemy_pick_aim(void *);
extern void arena_beam_enemy_aim_arm(void *);
extern void arena_beam_enemy_charge_sparks(void *);
extern void arena_beam_enemy_beam_hit(void *);
extern void arena_beam_enemy_tip_flames(void *);
extern void arena_beam_enemy_beam_draw(void);
extern void draw_callback2_add(void *, void *);

/* Update of the arena's beam-firing enemy. It runs the state machine: walk into the arena, wait
   for the group's attack token, close in on the target, take a place in the attack queue, wind
   up, aim, fire the beam and recover. */
void arena_beam_enemy_update(struct Moby *moby) {
    struct ArenaBeamEnemyVars *pvars;
    f32 distance;

    if (moby->state == 0) {
        arena_beam_enemy_init(moby);
    }
    arena_beam_enemy_common(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(pvars->unk_24E) != 0) {
            arena_beam_enemy_set_state(moby, 3);
        }
        break;
    case 3:
        walker_step_in_place(moby);
        arena_beam_enemy_set_state(moby, 4);
        break;
    case 4:
        walker_step_facing_point(moby, (u8 *)pvars->controller + 0x10);
        if (dist2_xy((u8 *)pvars->controller + 0x10, &moby->position) < 484.0f) {
            pvars->unk_25E = 1;
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, &pvars->reaction) & 2) {
            if (pvars->unk_25E != 0) {
                arena_beam_enemy_set_state(moby, 6);
            } else {
                arena_beam_enemy_set_state(moby, 4);
            }
        }
        break;
    case 6:
        walker_step_in_place(moby);
        if (enemy_group_token_take(pvars->controller, moby) != 0) {
            if (dist2_xy(&moby->position, &pvars->target_info.position) < 196.0f) {
                arena_beam_enemy_set_state(moby, 8);
            } else {
                arena_beam_enemy_set_state(moby, 7);
            }
        } else {
            arena_beam_enemy_set_state(moby, 0xE);
        }
        break;
    case 7:
        arena_beam_enemy_approach(moby, 5.0f);
        if (enemy_group_token_take(pvars->controller, moby) != 0) {
            if (dist2_xy(&moby->position, &pvars->target_info.position) < 100.0f) {
                arena_beam_enemy_set_state(moby, 8);
            }
        } else {
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    case 8:
        arena_beam_enemy_approach(moby, 8.0f);
        if (enemy_group_token_take(pvars->controller, moby) != 0) {
            distance = vec_distance_xy(&moby->position, &pvars->target_info.position);
            if (14.0f < distance) {
                arena_beam_enemy_set_state(moby, 7);
            } else if (timer_tick_short(&pvars->timer) != 0) {
                if (distance < 10.0f) {
                    pvars->unk_24C = arena_group_attack_order_next(moby);
                    if (arena_group_may_attack(moby) != 0) {
                        arena_beam_enemy_set_state(moby, 9);
                    }
                }
            }
        } else {
            arena_group_attack_order_release(moby);
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    case 9:
        walker_step_in_place(moby);
        if (moby->anim_flags & 2) {
            arena_beam_enemy_set_state(moby, 0xA);
        }
        break;
    case 10:
        walker_step_in_place(moby);
        arena_beam_enemy_pick_aim(moby);
        arena_beam_enemy_aim_arm(moby);
        arena_beam_enemy_charge_sparks(moby);
        if (timer_tick_short(&pvars->timer) != 0) {
            arena_beam_enemy_set_state(moby, 0xB);
        }
        break;
    case 11:
        walker_step_in_place(moby);
        arena_beam_enemy_aim_arm(moby);
        pvars->fraction += 0.12000000476837158f;
        if (pvars->fraction > 1.0f) {
            pvars->fraction = 1.0f;
        }
        pvars->unk_534 += 0.19200000166893005f;
        if (pvars->unk_534 > 1.0f) {
            pvars->unk_534 -= 1.0f;
        }
        arena_beam_enemy_beam_hit(moby);
        arena_beam_enemy_tip_flames(moby);
        draw_callback2_add(arena_beam_enemy_beam_draw, moby);
        if (timer_tick_short(&pvars->timer) != 0) {
            arena_beam_enemy_set_state(moby, 0xC);
        }
        break;
    case 12:
        arena_beam_enemy_approach(moby, 8.0f);
        if (moby->anim_flags & 2) {
            arena_group_attack_order_release(moby);
            if (pvars->unk_532 != 0) {
                arena_beam_enemy_set_state(moby, 0xD);
            } else {
                pvars->timer = 0x32;
                arena_beam_enemy_set_state(moby, 6);
            }
        }
        break;
    case 13:
        arena_beam_enemy_approach(moby, 8.0f);
        if (moby->anim_flags & 2) {
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    case 14:
        arena_beam_enemy_approach(moby, 12.0f);
        if (enemy_group_token_take(pvars->controller, moby) != 0) {
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    }
}
/* localdecomp:end func_L07_003A9DB0 */

/* localdecomp:start func_L07_003AA228 */
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
void arena_beam_enemy_reset(void *);
void arena_beam_enemy_activate(void *);

/* Initializes the beam enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement and reaction tuning and its activate and reset callbacks,
   then resets it. */
void arena_beam_enemy_init(struct Moby *moby) {
    struct ArenaBeamEnemyVars *pvars = moby->pvar;
    s32 mode = arena_get_mode();
    struct ArenaBeamEnemyHealthBlock *health_block = &pvars->damage;
    f32 scale = annihilation_mode_scale(mode);
    health_block->health = pvars->damage.max_health * scale;
    pvars->damage.health = health_block->health;
    health_block->unk_14 = pvars->damage.damage * scale;
    health_block->unk_15 = pvars->damage.damage2 * scale;
    health_block->unk_16 = pvars->damage.damage3 * scale;
    if (mode == 1 || mode == 3) moby_class_change(moby, 0x1D8A, 0x19BD);
    health_block->unk_28 = 20;
    health_block->unk_2A = 14;
    health_block->unk_10 = 1.0f;
    health_block->unk_0F = 0;
    health_block->unk_09 = 0;
    pvars->reaction.probe_range = 1.0f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->step_up = 0.5f;
    pvars->reaction.behavior = 255;
    pvars->reaction.state = 5;
    pvars->reaction.ground_snap = 1.0f;
    pvars->reaction.guard_flags |= 1;
    pvars->walker_radius = 0.9749999642372131f;
    pvars->clearance = 0.15f;
    pvars->step_down = 0.5f;
    pvars->max_slope = 3.1415927f;
    pvars->turn_limit = 0.7853982f;
    pvars->gravity = 0.003920000046491623f;
    pvars->unk_23C = 0;
    pvars->unk_244 = arena_beam_enemy_activate;
    pvars->unk_248 = arena_beam_enemy_reset;
    pvars->unk_25D = 1;
    pvars->unk_24C = -1;
    pvars->unk_25F = 7;
    walker_set_params(moby, 0.0014000000664964318f, 0.07000000774860382f, 0.005026548635214567f, 0.12566371262073517f);
    arena_beam_enemy_reset(moby);
}
/* localdecomp:end func_L07_003AA228 */

/* localdecomp:start func_L07_003AA458 */
#include "vu0.h"

extern u8 zero_vector[8];
__asm__(".extern D_L07_001D66B0, 16");
extern u8 annihilation_camera[];
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void enemy_group_kill(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void arena_record_damage(s32, f32, f32);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void arena_enemy_targeting_update(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_front(f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Per-frame upkeep of the beam enemy: explodes it when its health is gone, reports damage to the
   controller, turns the torso towards the target, rolls the lower joint, turns the head to watch
   its look target and applies contact damage. */
void arena_beam_enemy_common(struct Moby *moby) {
    f32 point[4] __attribute__((aligned(16)));
    struct ArenaBeamEnemyVars *pvars;
    struct Moby *target;
    f32 health_before;
    f32 angle;
    f32 yaw;
    f32 distance;

    pvars = moby->pvar;
    if (moby->state == 1) {
        return;
    }
    health_before = pvars->damage.health;
    if (health_before <= 0.0f) {
        *(vu0_q *)point = *(vu0_q *)&moby->position;
        point[2] = point[2] + pvars->damage.aim_height;
        explosion_spawn(point, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        crate_debris_spawn(moby, 0x3FF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        enemy_group_kill(moby);
        moby_play_sound(8, 0, moby);
        return;
    }
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        arena_record_damage((s32)pvars->controller, health_before, pvars->damage.health);
        pvars->walker_flags = pvars->walker_flags & ~0x10;
        arena_group_attack_order_release(moby);
    }
    if (pvars->ground_material == 1) {
        qzero(point);
        damage_queue_add(moby, moby, 0x10000, point, point, (f32)pvars->damage.max_health);
    } else if (pvars->damage.swallowed != 0 || pvars->damage.sucked_in != 0 || pvars->damage.life_state == 2) {
        enemy_group_kill(moby);
        return;
    }
    arena_enemy_targeting_update(moby);
    if ((pvars->walker_flags & 0x10) != 0) {
        if (moby->state == 0xB) {
            yaw = fast_atan2(pvars->unk_520.x - moby->position.x, pvars->unk_520.y - moby->position.y);
        } else {
            yaw = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
        }
        angle = angle_sub(yaw, moby->rotation.z);
        pvars->layer_260.target.z = angle;
        if (angle > 1.5707964f) {
            pvars->layer_260.target.z = 1.5707964f;
        } else if (angle < -1.5707964f) {
            pvars->layer_260.target.z = -1.5707964f;
        }
    }
    joint_layer_drive(moby, &pvars->layer_260, 2, 0.01f * 1.44f, 0.3f * 1.44f);
    pvars->layer_2E0.target.y = pvars->target_y;
    joint_layer_drive(moby, &pvars->layer_2E0, 5, 0.03f * 1.44f, 0.3f * 1.44f);
    joint_layer_drive(moby, &pvars->layer_360, 3, 0.03f * 1.44f, 0.3f * 1.44f);
    joint_layer_drive(moby, &pvars->layer_3E0, 4, 0.03f * 1.44f, 0.3f * 1.44f);
    if (pvars->target_info.valid == 1) {
        moby_point_position(moby, 7, point);
        target = pvars->target_info.target;
        yaw = fast_atan2(target->position.x - point[0], target->position.y - point[1]);
        angle = angle_wrap_front(yaw - pvars->layer_260.rotation.z - moby->rotation.z);
        pvars->layer_460.target.z = angle;
        if (angle > 0.7853982f) {
            pvars->layer_460.target.z = 0.7853982f;
        } else if (angle < -0.7853982f) {
            pvars->layer_460.target.z = -0.7853982f;
        }
        distance = vec_distance_xy(point, (u8 *)pvars->target_info.target + 0x10);
        target = pvars->target_info.target;
        angle = -fast_atan2(distance, target->position.z - point[2]);
        pvars->layer_460.target.y = angle;
        if (angle > 0.2617994f) {
            pvars->layer_460.target.y = 0.2617994f;
        } else if (angle < -0.2617994f) {
            pvars->layer_460.target.y = -0.2617994f;
        }
    }
    joint_layer_drive(moby, &pvars->layer_460, 7, 0.03f * 1.44f, 0.3f * 1.44f);
    joint_layer_scale_by_flag(moby, 8, pvars->unk_4E0, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(annihilation_camera, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    ball_damage_pushed(moby, 1.2f, &moby->position, 0x8000000, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003AA458 */
