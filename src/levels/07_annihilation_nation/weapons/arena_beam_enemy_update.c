#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003A9DB0 */
extern void arena_beam_enemy_init(u8 *);
extern void arena_beam_enemy_common(u8 *);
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
void arena_beam_enemy_update(u8 *moby) {
    u8 *pvars;
    f32 distance;

    if (moby[0x20] == 0) {
        arena_beam_enemy_init(moby);
    }
    arena_beam_enemy_common(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(pvars + 0x24E) != 0) {
            arena_beam_enemy_set_state(moby, 3);
        }
        break;
    case 3:
        walker_step_in_place(moby);
        arena_beam_enemy_set_state(moby, 4);
        break;
    case 4:
        walker_step_facing_point(moby, *(u8 **)(pvars + 0x240) + 0x10);
        if (dist2_xy(*(u8 **)(pvars + 0x240) + 0x10, moby + 0x10) < 484.0f) {
            pvars[0x25E] = 1;
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        if (enemy_knockback_update(moby, pvars + 0x70) & 2) {
            if (pvars[0x25E] != 0) {
                arena_beam_enemy_set_state(moby, 6);
            } else {
                arena_beam_enemy_set_state(moby, 4);
            }
        }
        break;
    case 6:
        walker_step_in_place(moby);
        if (enemy_group_token_take(*(u8 **)(pvars + 0x240), moby) != 0) {
            if (dist2_xy(moby + 0x10, pvars + 0x130) < 196.0f) {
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
        if (enemy_group_token_take(*(u8 **)(pvars + 0x240), moby) != 0) {
            if (dist2_xy(moby + 0x10, pvars + 0x130) < 100.0f) {
                arena_beam_enemy_set_state(moby, 8);
            }
        } else {
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    case 8:
        arena_beam_enemy_approach(moby, 8.0f);
        if (enemy_group_token_take(*(u8 **)(pvars + 0x240), moby) != 0) {
            distance = vec_distance_xy(moby + 0x10, pvars + 0x130);
            if (14.0f < distance) {
                arena_beam_enemy_set_state(moby, 7);
            } else if (timer_tick_short(pvars + 0x530) != 0) {
                if (distance < 10.0f) {
                    *(s16 *)(pvars + 0x24C) = arena_group_attack_order_next(moby);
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
        if (moby[0x60] & 2) {
            arena_beam_enemy_set_state(moby, 0xA);
        }
        break;
    case 10:
        walker_step_in_place(moby);
        arena_beam_enemy_pick_aim(moby);
        arena_beam_enemy_aim_arm(moby);
        arena_beam_enemy_charge_sparks(moby);
        if (timer_tick_short(pvars + 0x530) != 0) {
            arena_beam_enemy_set_state(moby, 0xB);
        }
        break;
    case 11:
        walker_step_in_place(moby);
        arena_beam_enemy_aim_arm(moby);
        *(f32 *)(pvars + 0x538) += 0.12000000476837158f;
        if (*(f32 *)(pvars + 0x538) > 1.0f) {
            *(f32 *)(pvars + 0x538) = 1.0f;
        }
        *(f32 *)(pvars + 0x534) += 0.19200000166893005f;
        if (*(f32 *)(pvars + 0x534) > 1.0f) {
            *(f32 *)(pvars + 0x534) -= 1.0f;
        }
        arena_beam_enemy_beam_hit(moby);
        arena_beam_enemy_tip_flames(moby);
        draw_callback2_add((void *)arena_beam_enemy_beam_draw, moby);
        if (timer_tick_short(pvars + 0x530) != 0) {
            arena_beam_enemy_set_state(moby, 0xC);
        }
        break;
    case 12:
        arena_beam_enemy_approach(moby, 8.0f);
        if (moby[0x60] & 2) {
            arena_group_attack_order_release(moby);
            if (pvars[0x532] != 0) {
                arena_beam_enemy_set_state(moby, 0xD);
            } else {
                *(s16 *)(pvars + 0x530) = 0x32;
                arena_beam_enemy_set_state(moby, 6);
            }
        }
        break;
    case 13:
        arena_beam_enemy_approach(moby, 8.0f);
        if (moby[0x60] & 2) {
            arena_beam_enemy_set_state(moby, 6);
        }
        break;
    case 14:
        arena_beam_enemy_approach(moby, 12.0f);
        if (enemy_group_token_take(*(u8 **)(pvars + 0x240), moby) != 0) {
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
void arena_beam_enemy_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 mode = arena_get_mode();
    u8 *health_block = pvars + 0x30;
    f32 scale = annihilation_mode_scale(mode);
    *(s16 *)(health_block + 4) = *(s16 *)(pvars + 0x34) * scale;
    *(f32 *)(pvars + 0x30) = *(s16 *)(health_block + 4);
    health_block[0x14] = pvars[0x44] * scale;
    health_block[0x15] = pvars[0x45] * scale;
    health_block[0x16] = pvars[0x46] * scale;
    if (mode == 1 || mode == 3) moby_class_change(moby, 0x1D8A, 0x19BD);
    health_block[0x28] = 20;
    health_block[0x2A] = 14;
    *(f32 *)(health_block + 0x10) = 1.0f;
    health_block[0xF] = 0;
    health_block[9] = 0;
    *(f32 *)(pvars + 0xA0) = 1.0f;
    *(f32 *)(pvars + 0xA4) = 0.5f;
    *(f32 *)(pvars + 0xAC) = 0.15f;
    *(f32 *)(pvars + 0x158) = 0.5f;
    pvars[0xB8] = 255;
    pvars[0x80] = 5;
    *(f32 *)(pvars + 0x120) = 1.0f;
    *(s32 *)(pvars + 0x124) |= 1;
    *(f32 *)(pvars + 0x150) = 0.9749999642372131f;
    *(f32 *)(pvars + 0x154) = 0.15f;
    *(f32 *)(pvars + 0x15C) = 0.5f;
    *(f32 *)(pvars + 0x160) = 3.1415927f;
    *(f32 *)(pvars + 0x180) = 0.7853982f;
    *(f32 *)(pvars + 0x17C) = 0.003920000046491623f;
    *(s32 *)(pvars + 0x23C) = 0;
    *(void (**)(void *))(pvars + 0x244) = arena_beam_enemy_activate;
    *(void (**)(void *))(pvars + 0x248) = arena_beam_enemy_reset;
    pvars[0x25D] = 1;
    *(s16 *)(pvars + 0x24C) = -1;
    pvars[0x25F] = 7;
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
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void enemy_group_kill(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void arena_record_damage(s32, f32, f32);
extern void arena_group_attack_order_release(void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void arena_enemy_targeting_update(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_wrap_front(f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Per-frame upkeep of the beam enemy: explodes it when its health is gone, reports damage to the
   controller, turns the torso towards the target, rolls the lower joint, turns the head to watch
   its look target and applies contact damage. */
void arena_beam_enemy_common(u8 *moby) {
    f32 point[4] __attribute__((aligned(16)));
    u8 *pvars;
    u8 *target;
    f32 health_before;
    f32 angle;
    f32 yaw;
    f32 distance;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1) {
        return;
    }
    health_before = *(f32 *)(pvars + 0x30);
    if (health_before <= 0.0f) {
        *(vu0_q *)point = *(vu0_q *)(moby + 0x10);
        point[2] = point[2] + *(f32 *)(pvars + 0x40);
        explosion_spawn(point, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L01_00451FE0(moby, 0x3FF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        enemy_group_kill(moby);
        moby_play_sound(8, 0, moby);
        return;
    }
    if (func_L01_00452FB0(moby, pvars + 0x70, 0, 0, 0) != 0) {
        arena_record_damage(*(s32 *)(pvars + 0x240), health_before, *(f32 *)(pvars + 0x30));
        *(s32 *)(pvars + 0x188) = *(s32 *)(pvars + 0x188) & ~0x10;
        arena_group_attack_order_release(moby);
    }
    if (*(s32 *)(pvars + 0x228) == 1) {
        qzero(point);
        damage_queue_add(moby, moby, 0x10000, point, point, (f32)*(s16 *)(pvars + 0x34));
    } else if (pvars[0x5E] != 0 || pvars[0x60] != 0 || pvars[0x3E] == 2) {
        enemy_group_kill(moby);
        return;
    }
    arena_enemy_targeting_update(moby);
    if ((*(s32 *)(pvars + 0x188) & 0x10) != 0) {
        if (moby[0x20] == 0xB) {
            yaw = fast_atan2(*(f32 *)(pvars + 0x520) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x524) - *(f32 *)(moby + 0x14));
        } else {
            yaw = fast_atan2(*(f32 *)(pvars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)(moby + 0x14));
        }
        angle = angle_sub(yaw, *(f32 *)(moby + 0xF8));
        *(f32 *)(pvars + 0x2C8) = angle;
        if (angle > 1.5707964f) {
            *(f32 *)(pvars + 0x2C8) = 1.5707964f;
        } else if (angle < -1.5707964f) {
            *(f32 *)(pvars + 0x2C8) = -1.5707964f;
        }
    }
    joint_layer_drive(moby, pvars + 0x260, 2, 0.01f * 1.44f, 0.3f * 1.44f);
    *(f32 *)(pvars + 0x344) = *(f32 *)(pvars + 0x53C);
    joint_layer_drive(moby, pvars + 0x2E0, 5, 0.03f * 1.44f, 0.3f * 1.44f);
    joint_layer_drive(moby, pvars + 0x360, 3, 0.03f * 1.44f, 0.3f * 1.44f);
    joint_layer_drive(moby, pvars + 0x3E0, 4, 0.03f * 1.44f, 0.3f * 1.44f);
    if (*(s16 *)(pvars + 0x144) == 1) {
        moby_point_position(moby, 7, point);
        target = *(u8 **)(pvars + 0x140);
        yaw = fast_atan2(*(f32 *)(target + 0x10) - point[0], *(f32 *)(target + 0x14) - point[1]);
        angle = angle_wrap_front(yaw - *(f32 *)(pvars + 0x2A8) - *(f32 *)(moby + 0xF8));
        *(f32 *)(pvars + 0x4C8) = angle;
        if (angle > 0.7853982f) {
            *(f32 *)(pvars + 0x4C8) = 0.7853982f;
        } else if (angle < -0.7853982f) {
            *(f32 *)(pvars + 0x4C8) = -0.7853982f;
        }
        distance = vec_distance_xy(point, *(u8 **)(pvars + 0x140) + 0x10);
        target = *(u8 **)(pvars + 0x140);
        angle = -fast_atan2(distance, *(f32 *)(target + 0x18) - point[2]);
        *(f32 *)(pvars + 0x4C4) = angle;
        if (angle > 0.2617994f) {
            *(f32 *)(pvars + 0x4C4) = 0.2617994f;
        } else if (angle < -0.2617994f) {
            *(f32 *)(pvars + 0x4C4) = -0.2617994f;
        }
    }
    joint_layer_drive(moby, pvars + 0x460, 7, 0.03f * 1.44f, 0.3f * 1.44f);
    joint_layer_scale_by_flag(moby, 8, pvars + 0x4E0, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(annihilation_camera, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    ball_damage_pushed(moby, 1.2f, moby + 0x10, 0x8000000, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003AA458 */
