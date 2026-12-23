#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/green_gladiator_update.h"

/* localdecomp:start func_L07_003A46C8 */
extern void green_gladiator_init(u8 *);
extern void green_gladiator_upkeep(u8 *);
extern void walker_step_in_place(void *);
extern s32 timer_tick_short(void *);
extern void green_gladiator_set_state(void *, s32);
extern void walker_step_facing_point(u8 *, f32 *);
extern f32 dist2_xy(void *, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(s32);
extern void death_list_add(void *, s32, void *);
extern void enemy_group_kill(u8 *);
extern s32 enemy_group_token_take(s32, void *);
extern u8 green_gladiator_choose_weapon(u8 *);
extern void green_gladiator_walk_to(void *, f32 *, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 green_gladiator_try_attack(u8 *);
extern void green_gladiator_start_strafe(void *, u8);
extern void arena_group_attack_order_release(u8 *);
extern void green_gladiator_strafe(u8 *, u8);
extern f32 angle_sub(f32, f32);
extern s32 green_gladiator_side_clear(void *, s32);
extern f32 moby_anim_frame_number(void *);
extern void green_gladiator_hit(void *);
extern void green_gladiator_draw_trail(u8 *);
extern void draw_callback2_add(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 rand_below(s32);
extern f32 green_gladiator_attack_distance[2];
__asm__(".extern D_L07_001DE348, 8");

/* Update of the Green Gladiator (and its base class): initializes it, handles damage, then runs
   one frame of its state: entering, approaching, strafing round the target, either of two
   attacks, and keeping back while it has no attack token. */
void green_gladiator_update(u8 *self) {
    u8 *vars;
    s32 result;

    if (self[0x20] == 0) green_gladiator_init(self);
    green_gladiator_upkeep(self);
    vars = *(u8 **)(self + 0x68);
    switch (self[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place(self);
        if (timer_tick_short(vars + 0x27E)) green_gladiator_set_state(self, 3);
        break;
    case 3:
        walker_step_in_place(self);
        green_gladiator_set_state(self, 4);
        break;
    case 4:
        walker_step_facing_point(self, (f32 *)(*(u8 **)(vars + 0x270) + 0x10));
        if (dist2_xy(*(u8 **)(vars + 0x270) + 0x10, self + 0x10) < 484.0f) {
            vars[0x28E] = 1;
            green_gladiator_set_state(self, 6);
        }
        break;
    case 5:
        walker_step_in_place(self);
        result = enemy_knockback_update(self, vars + 0x70);
        if (self[0x42] == 0x13 && anim_frame_reached(self, 5.0f)) {
            if (*(s32 *)(vars + 0x494)) {
                func_L01_00451FE0(*(void **)(vars + 0x494), 1, vars + 0xF0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF,
                                  -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                moby_remove(*(s32 *)(vars + 0x494));
                *(s32 *)(vars + 0x494) = 0;
                *(s32 *)(vars + 0x260) = 0;
            }
        }
        if (result & 1) {
            death_list_add(self, 0, enemy_group_kill);
        } else if (result & 2) {
            if (vars[0x28E]) green_gladiator_set_state(self, 6);
            else green_gladiator_set_state(self, 4);
        }
        break;
    case 6: {
        f32 f;
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self) == 0) {
            green_gladiator_set_state(self, 0x12);
        } else {
            vars[0x4A5] = green_gladiator_choose_weapon(self);
            f = green_gladiator_attack_distance[vars[0x4A5]] + 5.0f;
            if (dist2_xy(self + 0x10, vars + 0x130) < f * f) green_gladiator_set_state(self, 8);
            else green_gladiator_set_state(self, 7);
        }
        break;
    }
    case 7: {
        f32 f;
        green_gladiator_walk_to(self, (f32 *)(vars + 0x130), green_gladiator_attack_distance[vars[0x4A5]] + 1.5f);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self) == 0) {
            green_gladiator_set_state(self, 6);
        } else {
            f = green_gladiator_attack_distance[vars[0x4A5]] + 2.0f;
            if (dist2_xy(self + 0x10, vars + 0x130) < f * f) green_gladiator_set_state(self, 8);
        }
        break;
    }
    case 8: {
        f32 d, f;
        green_gladiator_walk_to(self, (f32 *)(vars + 0x130), green_gladiator_attack_distance[vars[0x4A5]]);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self) == 0) {
            green_gladiator_set_state(self, 6);
        } else {
            d = vec_distance_xy(self + 0x10, vars + 0x130);
            f = green_gladiator_attack_distance[vars[0x4A5]];
            if (f + 5.0f < d) green_gladiator_set_state(self, 7);
            else if (d < f + 1.0f) green_gladiator_set_state(self, 9);
        }
        break;
    }
    case 9: {
        f32 d, f;
        f = fast_atan2(*(f32 *)(vars + 0x130) - *(f32 *)(self + 0x10),
                          *(f32 *)(vars + 0x134) - *(f32 *)(self + 0x14));
        walker_step_in_place_yaw(self, f);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self)) {
            d = vec_distance_xy(self + 0x10, vars + 0x130);
            if (green_gladiator_attack_distance[vars[0x4A5]] + 1.5f < d) {
                arena_group_attack_order_release(self);
                green_gladiator_set_state(self, 8);
            } else if (!green_gladiator_try_attack(self) && timer_tick_short(vars + 0x492)) {
                green_gladiator_start_strafe(self, 10);
            }
        } else {
            arena_group_attack_order_release(self);
            green_gladiator_set_state(self, 6);
        }
        break;
    }
    case 10: {
        f32 d;
        green_gladiator_strafe(self, 0);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self)) {
            d = vec_distance_xy(self + 0x10, vars + 0x130);
            if (green_gladiator_attack_distance[vars[0x4A5]] + 2.0f < d) {
                arena_group_attack_order_release(self);
                green_gladiator_set_state(self, 8);
            } else if (!green_gladiator_try_attack(self) && (self[0x60] & 2)) {
                if (0.2617994f < angle_sub(*(f32 *)(vars + 0x284), *(f32 *)(vars + 0x280))) {
                    green_gladiator_set_state(self, 9);
                } else if (green_gladiator_side_clear(self, 0) == 0) {
                    green_gladiator_set_state(self, 9);
                }
            }
        } else {
            arena_group_attack_order_release(self);
            green_gladiator_set_state(self, 6);
        }
        break;
    }
    case 11: {
        f32 d;
        green_gladiator_strafe(self, 1);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self)) {
            d = vec_distance_xy(self + 0x10, vars + 0x130);
            if (green_gladiator_attack_distance[vars[0x4A5]] + 2.0f < d) {
                arena_group_attack_order_release(self);
                green_gladiator_set_state(self, 8);
            } else if (!green_gladiator_try_attack(self) && (self[0x60] & 2)) {
                if (0.2617994f < angle_sub(*(f32 *)(vars + 0x280), *(f32 *)(vars + 0x284))) {
                    green_gladiator_set_state(self, 9);
                } else if (green_gladiator_side_clear(self, 1) == 0) {
                    green_gladiator_set_state(self, 9);
                }
            }
        } else {
            arena_group_attack_order_release(self);
            green_gladiator_set_state(self, 6);
        }
        break;
    }
    case 12:
        if (self[0x60] & 2) green_gladiator_set_state(self, 13);
        break;
    case 13:
        if (timer_tick_short(vars + 0x492)) green_gladiator_set_state(self, 14);
        break;
    case 14:
        if (self[0x60] & 2) {
            arena_group_attack_order_release(self);
            green_gladiator_set_state(self, 6);
        }
        break;
    case 15:
        if (self[0x60] & 2) green_gladiator_set_state(self, 16);
        break;
    case 16:
        if (timer_tick_short(vars + 0x492)) green_gladiator_set_state(self, 17);
        break;
    case 17: {
        f32 f;
        f = moby_anim_frame_number(self);
        if (17.0f <= f && f < 23.0f) {
            green_gladiator_hit(self);
            draw_callback2_add(green_gladiator_draw_trail, self);
        }
        if (self[0x60] & 2) {
            arena_group_attack_order_release(self);
            green_gladiator_set_state(self, 6);
        }
        break;
    }
    case 18: {
        f32 d, f;
        green_gladiator_walk_to(self, (f32 *)(vars + 0x130), *(f32 *)(vars + 0x49C) + -0.5f);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self)) {
            green_gladiator_set_state(self, 6);
        } else {
            d = vec_distance_squared(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C);
            if (d < f * f) {
                green_gladiator_start_strafe(self, 0x14);
            } else if ((f + f) * (f + f) < d && !rand_below(0xF0)) {
                green_gladiator_set_state(self, 0x13);
            }
        }
        break;
    }
    case 19: {
        f32 d, f;
        green_gladiator_walk_to(self, (f32 *)(vars + 0x130), *(f32 *)(vars + 0x49C) + -0.5f);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self)) {
            green_gladiator_set_state(self, 6);
        } else {
            d = vec_distance_squared(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C);
            if (d < f * f) {
                green_gladiator_start_strafe(self, 0x14);
            } else if (d < (f * 1.3f) * (f * 1.3f) && !rand_below(0xF0)) {
                green_gladiator_set_state(self, 0x12);
            }
        }
        break;
    }
    case 20: {
        f32 d, f;
        green_gladiator_strafe(self, 0);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self)) {
            green_gladiator_set_state(self, 6);
        } else if (self[0x60] & 2) {
            d = dist2_xy(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C) + 2.0f;
            if (f * f < d) {
                green_gladiator_set_state(self, 0x12);
            } else if (*(f32 *)(vars + 0x4A0) < 0.4363323152065277f) {
                green_gladiator_set_state(self, 0x15);
            }
        }
        break;
    }
    case 21: {
        f32 d, f;
        green_gladiator_strafe(self, 1);
        if (enemy_group_token_take(*(s32 *)(vars + 0x270), self)) {
            green_gladiator_set_state(self, 6);
        } else if (self[0x60] & 2) {
            d = dist2_xy(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C) + 2.0f;
            if (f * f < d) {
                green_gladiator_set_state(self, 0x12);
            } else if (*(f32 *)(vars + 0x4A0) < 0.4363323152065277f) {
                green_gladiator_set_state(self, 0x14);
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L07_003A46C8 */

/* localdecomp:start func_L07_003A5078 */
/* after `twin_blade_enemy_init` (L07_00351C58.c), the same init shape */
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void green_gladiator_spawn(void *);
extern void green_gladiator_activate(void *);

/* Sets up the gladiator's pvars: scales health and damages by the arena mode's multiplier,
   switches to class 0x1D8C in modes 1 and 3, sets movement limits and callbacks, then resets it. */
void green_gladiator_init(u8 *self) {
    u8 *vars = *(u8 **)(self + 0x68);
    s32 arena_mode = arena_get_mode();
    u8 *block = vars + 0x30;
    f32 scale = annihilation_mode_scale(arena_mode);
    *(s16 *)(block + 4) = *(s16 *)(vars + 0x34) * scale;
    *(f32 *)(vars + 0x30) = *(s16 *)(block + 4);
    block[0x14] = vars[0x44] * scale;
    block[0x15] = vars[0x45] * scale;
    block[0x16] = vars[0x46] * scale;
    if (arena_mode == 1 || arena_mode == 3) moby_class_change(self, 0x1D8C, 0x195E);
    block[0x28] = 20;
    block[0x2A] = 14;
    *(f32 *)(block + 0x10) = 1.25f;
    block[0xF] = 0;
    block[9] = 1;
    vars[0x80] = 5;
    vars[0x240] = 0xB0;
    vars[0x241] = 0x50;
    vars[0x242] = 0x80;
    vars[0x244] = vars[0x243] = 0xE0;
    vars[0xB8] = 255;
    *(f32 *)(vars + 0x120) = 1.0f;
    *(s32 *)(vars + 0x124) |= 1;
    *(f32 *)(vars + 0x150) = 0.65f;
    *(f32 *)(vars + 0xA4) = *(f32 *)(vars + 0xA0) = 0.5f;
    *(f32 *)(vars + 0x154) = *(f32 *)(vars + 0xAC) = 0.15f;
    *(f32 *)(vars + 0x15C) = *(f32 *)(vars + 0x158) = 0.5f;
    *(f32 *)(vars + 0x160) = 3.1415927f;
    *(f32 *)(vars + 0x180) = 0.7853982f;
    *(f32 *)(vars + 0x17C) = 0.003920000046491623f;
    *(f32 *)(vars + 0x184) = 0.2f;
    walker_set_params(self, 0.002f, 0.04400000348687172f, 0.005026548635214567f, 0.12566371262073517f);
    vars[0x28D] = 5;
    *(s32 *)(vars + 0x498) = 0;
    *(s32 *)(vars + 0x264) = 0;
    *(s32 *)(vars + 0x494) = 0;
    *(void **)(vars + 0x274) = green_gladiator_activate;
    *(void **)(vars + 0x278) = green_gladiator_spawn;
    *(s16 *)(vars + 0x27C) = -1;
    vars[0x28F] = 7;
    *(s32 *)(vars + 0x260) = 0;
    green_gladiator_spawn(self);
}
/* localdecomp:end func_L07_003A5078 */

/* localdecomp:start func_L07_003A52F0 */
#include "vu0.h"
extern u8 annihilation_camera[];
/* Per-frame upkeep of the gladiator: takes hits, dies if flagged, keeps its held item attached,
   aims a body joint at its target and damages whatever touches its body. */
void green_gladiator_upkeep(u8 *self) {
    extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
    extern void arena_record_damage(s32, f32, f32);
    extern void arena_group_attack_order_release(u8 *);
    extern void rope_set_state(s32, s32);
    extern void damage_queue_add(u8 *, u8 *, s32, void *, void *, f32);
    extern void enemy_group_kill(u8 *);
    extern void arena_enemy_targeting_update(u8 *);
    extern void moby_attach_to_joint(u8 *, s32, s32, s32);
    extern void moby_point_position(u8 *, s32, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void joint_layer_drive(u8 *, u8 *, s32, f32, f32);
    extern void joint_layer_scale_by_flag(u8 *, s32, u8 *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(u8 *);
    extern void ball_damage_pushed(u8 *, u8 *, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 point;
    u8 *vars = *(u8 **)(self + 0x68);
    f32 old_health;
    f32 yaw_to_target;
    if (self[0x20] == 1) return;
    old_health = *(f32 *)(vars + 0x30);
    if (func_L01_00452FB0(self, vars + 0x70, 0, 0, 0)) {
        arena_record_damage(*(s32 *)(vars + 0x270), old_health, *(f32 *)(vars + 0x30));
        arena_group_attack_order_release(self);
        *(s32 *)(vars + 0x188) &= ~0x10;
        if (*(s32 *)(vars + 0x498)) rope_set_state(*(s32 *)(vars + 0x498), 0);
    }
    if (*(s32 *)(vars + 0x228) == 1) {
        qzero(&point);
        damage_queue_add(self, self, 0x10000, &point, &point, *(s16 *)(vars + 0x34));
    } else if (vars[0x5E] || vars[0x60] || vars[0x3E] == 2) {
        enemy_group_kill(self);
        return;
    }
    arena_enemy_targeting_update(self);
    if (*(s32 *)(vars + 0x494)) moby_attach_to_joint(self, *(s32 *)(vars + 0x494), 0, 0);
    if (*(s16 *)(vars + 0x144) == 1) {
        moby_point_position(self, 2, &point);
        yaw_to_target = fast_atan2(*(f32 *)(*(u8 **)(vars + 0x140) + 0x10) - point.x,
                             *(f32 *)(*(u8 **)(vars + 0x140) + 0x14) - point.y);
        *(f32 *)(vars + 0x2F8) = angle_sub(yaw_to_target, *(f32 *)(self + 0xF8));
        if (*(f32 *)(vars + 0x2F8) > 0.5235987901687622f) *(f32 *)(vars + 0x2F8) = 0.5235987901687622f;
        else if (*(f32 *)(vars + 0x2F8) < -0.5235987901687622f) *(f32 *)(vars + 0x2F8) = -0.5235987901687622f;
        yaw_to_target = vec_distance_xy(&point, *(u8 **)(vars + 0x140) + 0x10);
        *(f32 *)(vars + 0x2F4) = -fast_atan2(yaw_to_target, *(f32 *)(*(u8 **)(vars + 0x140) + 0x18) - point.z);
        if (*(f32 *)(vars + 0x2F4) > 0.4363323152065277f) *(f32 *)(vars + 0x2F4) = 0.4363323152065277f;
        else if (*(f32 *)(vars + 0x2F4) < -0.4363323152065277f) *(f32 *)(vars + 0x2F4) = -0.4363323152065277f;
    }
    joint_layer_drive(self, vars + 0x290, 2, 0.0432f, 0.4320000410079956f);
    joint_layer_scale_by_flag(self, 3, vars + 0x310, 2.5f);
    if (self[0x31] && vec_distance_squared(annihilation_camera, self + 0x10) < 576.0f) {
        moby_ground_probe(self);
        self[0x6F] = 22;
    }
    ball_damage_pushed(self, self + 0x10, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003A52F0 */

/* localdecomp:start func_L07_003A55D8 */
void moby_remove(s32);
void arena_enemy_deactivate(void *);
void green_gladiator_set_state(void *, s32);

/* Spawn callback: removes both attachments, restores health, resets the common enemy fields and
   enters state 1. */
void green_gladiator_spawn(void *moby) {
    s32 attachment;
    s32 item_in_hand;
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    attachment = *(s32 *)((u8 *)vars + 0x498);
    if (attachment != 0) {
        moby_remove(attachment);
        *(s32 *)((u8 *)vars + 0x498) = 0;
        *(s32 *)((u8 *)vars + 0x264) = 0;
    }
    item_in_hand = *(s32 *)((u8 *)vars + 0x494);
    if (item_in_hand != 0) {
        moby_remove(item_in_hand);
        *(s32 *)((u8 *)vars + 0x494) = 0;
        *(s32 *)((u8 *)vars + 0x260) = 0;
    }
    *(s16 *)((u8 *)moby + 0x7C) = 0x1F;
    *(f32 *)((u8 *)vars + 0x250) = (f32) (*(s16 *)((u8 *)vars + 0x34));
    arena_enemy_deactivate(moby);
    green_gladiator_set_state(moby, 1);
}
/* localdecomp:end func_L07_003A55D8 */

/* localdecomp:start func_L07_003A5670 */
typedef int Quad_003A5670 __attribute__((mode(TI)));
extern s32 rope_spawn(void *, s32, void *, f32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_lights_from_hero(void *);
extern void moby_update_bounds(void *);
extern void arena_enemy_activate(void *);
extern void green_gladiator_set_state(void *, s32);
/* Activation callback: gives the gladiator whichever of its two attachments the pvars allow
   (+0x28D), restores its class scale and enters state 2. */
void green_gladiator_activate(void *moby) {
    Quad_003A5670 offset;
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    u8 *item_in_hand;
    if (vars[0x28D] != 3) {
        offset = 0;
        ((f32 *)&offset)[2] = 1.6f;
        *(s32 *)(vars + 0x498) = rope_spawn(moby, 1, &offset,
            *(f32 *)(*(u8 **)(vars + 0x270) + 0x18), (f32)vars[0x45]);
    }
    if (vars[0x28D] != 4) {
        item_in_hand = moby_spawn(0x1B3F, 0x80);
        *(u8 **)(vars + 0x494) = item_in_hand;
        if (item_in_hand != 0) {
            *(u16 *)(item_in_hand + 0x34) |= 0x100;
            *(u16 *)(*(u8 **)(vars + 0x494) + 0x32) = *(u16 *)((u8 *)moby + 0x32);
            (*(u8 **)(vars + 0x494))[0x31] = ((u8 *)moby)[0x31];
            (*(u8 **)(vars + 0x494))[0x30] = 0;
            moby_lights_from_hero(*(u8 **)(vars + 0x494));
            moby_update_bounds(*(u8 **)(vars + 0x494));
        }
    }
    *(s32 *)(vars + 0x260) = *(s32 *)(vars + 0x494);
    *(s32 *)(vars + 0x264) = *(s32 *)(vars + 0x498);
    vars[0x28D] = 5;
    *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(*(u8 **)((u8 *)moby + 0x24) + 0x24);
    arena_enemy_activate(moby);
    green_gladiator_set_state(moby, 2);
}
/* localdecomp:end func_L07_003A5670 */

/* localdecomp:start func_L07_003A5780 */
/* Puts the gladiator into a state: sets walker limits, the strafing flag, state timers and the
   animation, then records the state. */
void green_gladiator_set_state(void *moby_ptr, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void green_gladiator_set_speed(void *, f32, f32);
    extern void rope_set_state(s32, s32);
    extern void green_gladiator_trail_reset(void *);
    extern f32 rand_range(f32, f32);
    extern void moby_set_state(u8 *, s32, s32);
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    switch (state) {
    case 1: case 3: case 5: break;
    case 2:
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 0);
        break;
    case 4:
        *(u16 *)(moby + 0x34) |= 0x5000;
        green_gladiator_set_speed(moby, 0.12000000476837158f, 0.0036000001709908247f);
        if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 3);
        break;
    case 6:
        *(s32 *)(vars + 0x188) &= ~0x10;
        if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 7);
        rope_set_state(*(s32 *)(vars + 0x498), 0);
        break;
    case 7:
        green_gladiator_set_speed(moby, 0.12000000476837158f, 0.0036000001709908247f);
        *(f32 *)(vars + 0x170) = 0.0036000001709908247f;
        *(f32 *)(vars + 0x174) = 0.0036000001709908247f;
        *(f32 *)(vars + 0x178) = 0.12000000476837158f;
        if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 7);
        break;
    case 8:
        *(s32 *)(vars + 0x188) &= ~0x10;
        green_gladiator_set_speed(moby, 0.04400000348687172f, 0.0020000000949949026f);
        if (moby[0x43] != 4) moby_anim_blend(moby, 4, 0, 7);
        break;
    case 9:
        *(s16 *)(vars + 0x492) = 17;
        if (moby[0x43] != 3) moby_anim_blend(moby, 3, 0, 10);
        break;
    case 10:
        *(s32 *)(vars + 0x188) |= 0x10;
        *(f32 *)(vars + 0x170) = 0.00800000037997961f;
        *(f32 *)(vars + 0x174) = 0.00800000037997961f;
        *(f32 *)(vars + 0x178) = 0.04000000283122063f;
        if (moby[0x43] != 7) moby_anim_blend(moby, 7, 0, 5);
        break;
    case 11:
        *(s32 *)(vars + 0x188) |= 0x10;
        *(f32 *)(vars + 0x170) = 0.00800000037997961f;
        *(f32 *)(vars + 0x174) = 0.00800000037997961f;
        *(f32 *)(vars + 0x178) = 0.04000000283122063f;
        if (moby[0x43] != 6) moby_anim_blend(moby, 6, 0, 5);
        break;
    case 12:
        if (moby[0x43] != 12) moby_anim_blend(moby, 12, 0, 4);
        break;
    case 13:
        *(s16 *)(vars + 0x492) = 4;
        if (moby[0x43] != 13) moby_anim_blend(moby, 13, 0, 2);
        break;
    case 14:
        green_gladiator_set_speed(moby, 0.015000000596046448f, 0.0004000000189989805f);
        *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
        rope_set_state(*(s32 *)(vars + 0x498), 1);
        if (moby[0x43] != 15) moby_anim_blend(moby, 15, 0, 2);
        *(f32 *)(moby + 0x48) = 0.75f;
        break;
    case 15:
        if (moby[0x43] != 8) moby_anim_blend(moby, 8, 0, 4);
        break;
    case 16:
        *(s16 *)(vars + 0x492) = 4;
        if (moby[0x43] != 9) moby_anim_blend(moby, 9, 0, 2);
        break;
    case 17:
        green_gladiator_set_speed(moby, 0.015000000596046448f, 0.0004000000189989805f);
        *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
        green_gladiator_trail_reset(moby);
        if (moby[0x43] != 10) moby_anim_blend(moby, 10, 0, 2);
        break;
    case 18:
        *(f32 *)(vars + 0x49C) = rand_range(6.0f, 7.5f);
        *(s32 *)(vars + 0x188) &= ~0x10;
        green_gladiator_set_speed(moby, 0.04400000348687172f, 0.0020000000949949026f);
        if (moby[0x43] != 4) moby_anim_blend(moby, 4, 0, 5);
        break;
    case 19:
        *(f32 *)(vars + 0x49C) = rand_range(6.0f, 7.5f);
        *(s32 *)(vars + 0x188) &= ~0x10;
        green_gladiator_set_speed(moby, 0.12000000476837158f, 0.0036000001709908247f);
        if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 7);
        break;
    case 20:
        *(s32 *)(vars + 0x188) |= 0x10;
        green_gladiator_set_speed(moby, 0.04000000283122063f, 0.00800000037997961f);
        if (moby[0x43] != 7) moby_anim_blend(moby, 7, 0, 5);
        break;
    case 21:
        *(s32 *)(vars + 0x188) |= 0x10;
        green_gladiator_set_speed(moby, 0.04000000283122063f, 0.00800000037997961f);
        if (moby[0x43] != 6) moby_anim_blend(moby, 6, 0, 5);
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003A5780 */

/* localdecomp:start func_L07_003A5CA8 */
typedef int Q_003A5CA8 __attribute__((mode(TI)));
/* Walks towards a point, or the spot at the given distance from it on the gladiator's bearing
   when the distance is not zero, weaving round others and updating its group position every
   eighth frame. */
void green_gladiator_walk_to(void *moby, f32 *target, f32 range) {
    extern void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 arena_steer_turn(s32, void *, void *, f32);
    extern s32 walker_step_weaving(void *, void *, f32);
    extern void arena_group_spread_angle(s32, void *, s32, s32, f32);
    f32 goal[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    f32 offset;
    if (range != 0.0f) {
        vec_offset_by_angle_xy(goal, target, *(f32 *)(vars + 0x280), range);
    } else {
        *(Q_003A5CA8 *)goal = *(Q_003A5CA8 *)target;
    }
    offset = angle_sub(*(f32 *)(vars + 0x280), *(f32 *)(vars + 0x284));
    offset = arena_steer_turn(*(s32 *)(vars + 0x270), moby, goal, offset * 0.15f);
    walker_step_weaving(moby, goal, offset);
    if ((*(u16 *)((u8 *)moby + 0x96) & 7) == 0) {
        arena_group_spread_angle(*(s32 *)(vars + 0x270), moby, 0, 0, range);
    }
    (*(u16 *)((u8 *)moby + 0x96))++;
}
/* localdecomp:end func_L07_003A5CA8 */

/* localdecomp:start func_L07_003A5D80 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern void walker_step_facing_point(u8 *, f32 *);
extern f32 fast_atan2(f32, f32);
extern void angle_approach(u8 *, u8 *, s32, f32, f32, f32, f32);
extern f32 vec_distance_xy_003A5D80(u8 *, u8 *);
extern void arena_group_spread_angle_003A5D80(s32, f32, u8 *, u8 *, u8 *);

/* One frame of sidestepping (side 0 or 1) while turning to face the target; every eighth frame
   records how much room there is on that side. */
void green_gladiator_strafe(u8 *moby, u8 side) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *yaw_ptr;
    u8 *position;
    f32 goal[4];
    f32 sign;
    f32 yaw;

    sign = -1.0f;
    if (side == 0) {
        sign = 1.0f;
    }
    position = moby + 0x10;
    yaw_ptr = moby + 0xF8;
    vec_set_length(goal, moby + 0xD0, sign * 50.0f * 0.040000003f);
    vec_add_ba(goal, position, goal);
    walker_step_facing_point(moby, goal);
    yaw = fast_atan2(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14));
    angle_approach(yaw_ptr, vars + 0x204, 0, yaw, *(f32 *)(vars + 0x164), *(f32 *)(vars + 0x168), *(f32 *)(vars + 0x16C));
    if ((*(u16 *)(moby + 0x96) & 7) == 0) {
        if (side == 0) {
            arena_group_spread_angle_003A5D80(*(s32 *)(vars + 0x270), vec_distance_xy_003A5D80(position, vars + 0x130), moby, vars + 0x4A0, 0);
        } else {
            arena_group_spread_angle_003A5D80(*(s32 *)(vars + 0x270), vec_distance_xy_003A5D80(position, vars + 0x130), moby, 0, vars + 0x4A0);
        }
    }
    *(u16 *)(moby + 0x96) += 1;
}
/* localdecomp:end func_L07_003A5D80 */

/* localdecomp:start func_L07_003A5ED0 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 arena_group_attack_order_next(void *);
extern s32 arena_group_may_attack(u8 *);
void green_gladiator_set_state(void *, s32);

/* If facing the target within 45 degrees and allowed to attack, starts the attack for the chosen
   weapon. Returns 1 if it did. */
s32 green_gladiator_try_attack(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 dx;
    f32 dy;
    f32 yaw;
    f32 facing_error;

    dx = *(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10);
    dy = *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14);
    yaw = fast_atan2(dx, dy);
    facing_error = angle_between(*(f32 *)(moby + 0xF8), yaw);
    if (facing_error < 0.78539816f) {
        *(s16 *)(vars + 0x27C) = arena_group_attack_order_next(moby);
        if (arena_group_may_attack(moby) != 0) {
            *(s32 *)(vars + 0x188) &= ~0x10;
            if (*(u8 *)(vars + 0x4A5) == 0) {
                green_gladiator_set_state(moby, 0xF);
            } else {
                green_gladiator_set_state(moby, 0xC);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003A5ED0 */

/* localdecomp:start func_L07_003A5FA0 */
extern s32 rand_below(s32);
/* Chooses which attack to use: 0 without the second attachment, 1 without the held item,
   otherwise either at random. */
u8 green_gladiator_choose_weapon(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x498) == 0) {
        return 0;
    }
    if (*(s32 *)(vars + 0x494) == 0) {
        return 1;
    }
    return rand_below(2);
}
/* localdecomp:end func_L07_003A5FA0 */

/* localdecomp:start func_L07_003A5FE0 */
void green_gladiator_set_state(void *, s32);
s32 green_gladiator_side_clear(void *, s32);
extern f32 angle_sub(f32, f32);
extern s32 rand_below(s32);

/* Starts a strafe (state base + side) towards the side the target bearing suggests, or the other
   side if that one is blocked. */
void green_gladiator_start_strafe(void *moby, u8 base_state) {
    u8 side;
    void *vars;
    f32 turn;

    vars = *(void **)((u8 *)moby + 0x68);
    turn = angle_sub(*(f32 *)((u8 *)vars + 0x284), *(f32 *)((u8 *)vars + 0x280));
    if (0.0f < turn) {
        side = 1;
    } else if (turn < 0.0f) {
        side = 0;
    } else {
        side = rand_below(2);
    }
    if (green_gladiator_side_clear(moby, side) != 0) {
        green_gladiator_set_state(moby, base_state + side);
        return;
    }
    if (side != 0) {
        side = 0;
    } else {
        side = 1;
    }
    if (green_gladiator_side_clear(moby, side) != 0) {
        green_gladiator_set_state(moby, base_state + side);
    }
}
/* localdecomp:end func_L07_003A5FE0 */

/* localdecomp:start func_L07_003A60A8 */
extern f32 lensq_cc2e8(void *);
extern void vec_set_length(void *, void *, f32);

/* Sets the walker's top speed and acceleration, and cuts the current velocity down to the new
   top speed. */
void green_gladiator_set_speed(void *moby, f32 top_speed, f32 acceleration) {
    u8 *vars;
    void *velocity;
    f32 speed_squared;

    vars = *(u8 **)((u8 *)moby + 0x68);
    velocity = vars + 0x1F0;
    *(f32 *)(vars + 0x178) = top_speed;
    *(f32 *)(vars + 0x170) = acceleration;
    *(f32 *)(vars + 0x174) = acceleration;
    speed_squared = lensq_cc2e8(velocity);
    if (*(f32 *)(vars + 0x178) * *(f32 *)(vars + 0x178) < speed_squared) {
        vec_set_length(velocity, velocity, *(f32 *)(vars + 0x178));
        *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
    }
}
/* localdecomp:end func_L07_003A60A8 */

/* localdecomp:start func_L07_003A6110 */
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
extern s32 arena_path_is_clear(s32, void *, void *);

/* Returns whether the next step round the target to the given side (about 1.8 units of arc) is
   reachable. */
s32 green_gladiator_side_clear(void *moby, s32 side) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    f32 spot[4];
    f32 distance;
    f32 step = 1.8133334f;
    f32 step_angle;
    f32 bearing;

    distance = vec_distance_xy((u8 *)moby + 0x10, vars + 0x130);
    step_angle = step / distance;
    if (step_angle > 3.14159274f) {
        step_angle = 3.14159274f;
    }
    if (side == 0) {
        bearing = angle_sub(*(f32 *)(vars + 0x280), step_angle);
    } else {
        bearing = angle_add(*(f32 *)(vars + 0x280), step_angle);
    }
    vec_offset_by_angle_xy(spot, (f32 *)(vars + 0x130), bearing, distance);
    return arena_path_is_clear(*(s32 *)(vars + 0x270), moby, spot);
}
/* localdecomp:end func_L07_003A6110 */

/* localdecomp:start func_L07_003A61E8 */
#include "vu0.h"
/* The gladiator's swing hit: traces damaging lines ahead from joint 0 and along points between
   it and the previous blade position, then adds the current blade to the trail. */
void green_gladiator_hit(void *moby) {
    extern void moby_joint_matrix(void *, s32, void *);
    extern void dir_turn_towards(void *, void *, void *, s32, f32);
    extern s32 coll_line_damage(u8 *, void *, void *, s32, f32, f32, s32, s32, s32);
    extern void green_gladiator_trail_push(u8 *, vu0_q *, vu0_q *);
    struct { vu0_q pos, endpoint, matrix[4], delta, interp, point, tangent; } v;
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    s32 index;
    f32 t;
    moby_joint_matrix(moby, 0, v.matrix);
    v.pos = v.matrix[3];
    vec_set_length(&v.endpoint, v.matrix, 1.5f);
    vec_add_ab(&v.endpoint, &v.pos, &v.endpoint);
    if (vars[0x491] != 0) {
        vec_sub_ba(&v.delta, &v.endpoint, &v.pos);
        index = (vars[0x490] + vars[0x491] - 1) % 10;
        vec_sub_ba(&v.tangent, vars + 0x3F0 + index * 16, vars + 0x350 + index * 16);
        t = 0.25f;
        do {
            dir_turn_towards(&v.interp, &v.delta, &v.tangent, 0, t);
            vec_add_ab(&v.point, &v.pos, &v.interp);
            t += 0.35f;
            coll_line_damage(moby, &v.pos, &v.point, 0x10001, (f32)vars[0x44], 1.0f, 0, 1, 0);
        } while (t < 1.0f);
    }
    coll_line_damage(moby, &v.pos, &v.endpoint, 0x10001, (f32)vars[0x44], 1.0f, 0, 1, 0);
    green_gladiator_trail_push(moby, &v.pos, &v.endpoint);
}
/* localdecomp:end func_L07_003A61E8 */

/* localdecomp:start func_L07_003A63D8 */
/* Empties the gladiator's blade trail history. */
void green_gladiator_trail_reset(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    vars[0x490] = 0;
    vars[0x491] = 0;
}
/* localdecomp:end func_L07_003A63D8 */

/* localdecomp:start func_L07_003A63E8 */
typedef int Q_003A63E8 __attribute__((mode(TI)));

static __inline__ void copy_003A63E8(Q_003A63E8 *d, Q_003A63E8 *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x350];
    Q_003A63E8 a[10];
    Q_003A63E8 b[10];

    u8 head;
    u8 count;
} GladiatorTrailVars;

/* Appends a blade base and tip to the gladiator's 10-entry trail ring, dropping the oldest when
   full. */
void green_gladiator_trail_push(u8 *moby, Q_003A63E8 *base, Q_003A63E8 *tip) {
    GladiatorTrailVars *vars = *(GladiatorTrailVars **)(moby + 0x68);
    int i;

    vars->count++;
    if (vars->count > 10) {
        vars->head = (vars->head + 1) % 10;
        vars->count = 10;
    }
    i = (vars->head + vars->count - 1) % 10;
    copy_003A63E8(&vars->a[i], base);
    copy_003A63E8(&vars->b[i], tip);
}
/* localdecomp:end func_L07_003A63E8 */

/* localdecomp:start func_L07_003A6460 */
extern void green_gladiator_draw_trail_strip(u8 *, u8 *, s32, s32, s32);
/* Draw callback that draws the gladiator's blade trail. */
void green_gladiator_draw_trail(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    green_gladiator_draw_trail_strip(vars + 0x350, vars + 0x3F0, vars[0x491], vars[0x490], vars[0x4A4] + 100);
}
/* localdecomp:end func_L07_003A6460 */

/* localdecomp:start func_L07_003A6498 */
/* from `ribbon_l07_trail_draw` (L07_003CE2B8.c), the same strip drawer */
typedef struct { f32 x, y, z, w; } GladiatorTrailTexCoord;
extern f32 green_gladiator_trail_vertices[][6];
extern u32 green_gladiator_trail_colors[][2];
extern GladiatorTrailTexCoord green_gladiator_trail_tex_coords[];
extern f32 green_gladiator_trail_lengths[] __attribute__((section(".sdata")));
extern void fx_strip_vu1_setup(void);
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);

static __inline__ void copy_003A6498(f32 *d, f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

/* Draws a blade trail as a textured strip from two point rings (bases and tips), with color and
   texture coordinate running by distance along it. */
void green_gladiator_draw_trail_strip(u8 *bases, u8 *tips, s32 count, s32 start, s32 texture) {
    s32 i;
    s32 j;
    s32 index;
    s32 next;
    f32 length;
    f32 along;
    s32 color;
    if (count < 2) return;
    fx_strip_vu1_setup();
    length = 0.0f;
    packet_set_gs_register(6, fx_tex0(texture));
    packet_set_gs_register(20, 0x0000FF9000000260UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x4000000044UL);
    for (i = 0; i < count; i++) {
        index = (i + start) % count;
        next = (index + 1) % count;
        if (i != count - 1) {
            f32 distance = vec_distance(bases + index * 16, bases + next * 16);
            length += distance;
            green_gladiator_trail_lengths[i] = distance;
        }
        copy_003A6498(green_gladiator_trail_vertices[i], (f32 *)(bases + index * 16));
        copy_003A6498(green_gladiator_trail_vertices[i] + 3, (f32 *)(tips + index * 16));
    }
    length = 1.0f / length;
    along = 0.0f;
    for (j = 0; j < count; j++) {
        color = colour_lerp(0x408020, 0x30802020, along);
        green_gladiator_trail_colors[j][1] = color;
        green_gladiator_trail_colors[j][0] = color;
        green_gladiator_trail_tex_coords[j].x = along;
        green_gladiator_trail_tex_coords[j].y = 0.0f;
        green_gladiator_trail_tex_coords[j].z = along;
        green_gladiator_trail_tex_coords[j].w = 1.0f;
        along += green_gladiator_trail_lengths[j] * length;
    }
    fx_strip(count * 2, green_gladiator_trail_vertices, green_gladiator_trail_colors, green_gladiator_trail_tex_coords, 1);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L07_003A6498 */

/* localdecomp:start func_L07_003A66E8 */
#include "vu0.h"
extern s32 annihilation_frame_counter;
extern u8 *sphere_hit_mobys_l07[];
extern s32 player_bolts[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern s32 arena_controller_hero_in_area(s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void fire_hazard_emit_smoke(void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void class_sounds_stop(s32, void *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern f32 vec3_dot(void *, void *);
extern void damage_queue_add(u8 *, u8 *, s32, void *, void *, f32);
extern s32 rand_below(s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, f32);
extern void fire_hazard_glow(u8 *, s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Update of an arena fire hazard: once triggered it cycles through a smoking warning, a burst of
   flames that damages what stands in it, and a cool-down. */
void fire_hazard_update(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 count;
    f32 size;
    f32 step;

    if (moby[0x20] != 0 && *(s32 *)(vars + 0x74) != 0 && !arena_controller_hero_in_area(*(s32 *)(vars + 0x74), *(s32 *)(vars + 0x70))) return;
    if (moby[0x20] == 3 && *(s16 *)(vars + 0x7C) == 0) moby_set_state(moby, 2, -1);
    if (moby[0x20] == 2 && *(s16 *)(vars + 0x78) == 0) moby_set_state(moby, 4, -1);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x40;
        moby[0x31] = 0;
        *(s32 *)(vars + 0x74) = 0;
        *(s32 *)(vars + 0x70) = -1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (*(s32 *)(vars + 0x70) != -1) moby_set_state(moby, 2, -1);
        break;
    /* Waiting to erupt; smoke in the last 32 frames. */
    case 2:
        if (moby_state_entered(moby)) *(s32 *)(vars + 0x84) = *(s16 *)(vars + 0x78);
        if (timer_tick(vars + 0x84)) moby_set_state(moby, 4, -1);
        else if (*(s32 *)(vars + 0x84) < 33 && (annihilation_frame_counter & 3) == (((s32)moby >> 8) & 3)) fire_hazard_emit_smoke(moby);
        break;
    /* Burning. */
    case 4:
        if (moby_state_entered(moby)) {
            *(s32 *)(vars + 0x84) = *(s16 *)(vars + 0x7A);
            class_sound_play(0, 4, moby, 0x197E);
        }
        if (*(s32 *)(vars + 0x84) < 3) fire_hazard_emit_smoke(moby);
        if (timer_tick(vars + 0x84)) {
            class_sounds_stop(0, moby);
            moby_set_state(moby, 3, -1);
            break;
        }
        *(vu0_q *)&offset = 0;
        offset.x = rand_range_signed(0.0f, 0.02f);
        offset.y = rand_range_signed(0.0f, 0.02f);
        offset.z = rand_range(0.08000000566244125f, 0.12000000476837158f);
        *(vu0_q *)&velocity = *(vu0_q *)&offset;
        size = rand_range(0.6f, 1.2f) * 210000.0f;
        step = size * 0.25f;
        for (i = 0; i < 9; i++) {
            particle_spawn_flame(vars + 0xA0 + i * 16, &velocity, (rand_int(8, 16) * 5 + 2) / 6, 0x7F7F7F, 1, 0x7F, 0,
                              size, step, 0, -0.003f);
        }
        count = ball_damage(moby + 0x10, 0, moby, 0, 2.9f);
        for (i = 0; i < count; i++) {
            __asm__ __volatile__(
                "lqc2 $vf2, 16(%1)\n"
                "lqc2 $vf1, 16(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, %0\n"
                : "=m"(offset) : "r"(moby), "r"(sphere_hit_mobys_l07[i]) : "memory");
            if (offset.z >= 0.0f && offset.z < 1.0f && fabs_asm(vec3_dot(&offset, moby + 0xC0)) < 2.0f &&
                fabs_asm(vec3_dot(&offset, moby + 0xD0)) < 2.0f) {
                damage_queue_add(sphere_hit_mobys_l07[i], moby, 0x10001, sphere_hit_mobys_l07[i] + 0x10, zero_vector,
                                  (f32)player_bolts[2] * 0.25f);
            }
        }
        if (rand_below(4) == 0) particle_spawn_spark(vars + 0xA0 + rand_below(9) * 16, &velocity, 0, -1.0f, 0.0f);
        for (i = 0; i < 9; i++) {
            particle_spawn_on_moby(vars + 0xA0 + i * 16, 0, 0x20204080, -1, 1, 315000.0f, 1.0f, 2, 0, -1, 0, 0, 1.0f);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            *(s32 *)(vars + 0x84) = *(s16 *)(vars + 0x7C);
            if (*(s32 *)(vars + 0x84) < 0) *(s32 *)(vars + 0x84) = 0;
            fire_hazard_glow(moby, 1);
        }
        if (timer_tick(vars + 0x84)) moby_set_state(moby, 2, -1);
        else if (*(s32 *)(vars + 0x84) + *(s16 *)(vars + 0x78) < 33 && (annihilation_frame_counter & 3) == (((s32)moby >> 8) & 3)) fire_hazard_emit_smoke(moby);
        break;
    case 5:
        break;
    }
    if (moby[0x31]) moby_colour_pulse(moby, vars + 0x154, 0x80A0A0A0, 0x80202020, 0.14660767f);
    fire_hazard_glow(moby, 0);
}
/* localdecomp:end func_L07_003A66E8 */

/* localdecomp:start func_L07_003A6EA8 */
typedef int Q_003A6EA8 __attribute__((mode(TI)));
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern void moby_set_state(u8 *, s32, s32);
/* Switches the fire hazard off: moves it back to its saved position, clears the trigger key and
   returns it to state 0. */
void fire_hazard_deactivate(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x70) != -1) {
        *(Q_003A6EA8 *)(moby + 0x10) = *(Q_003A6EA8 *)(vars + 0x90);
        *(Q_003A6EA8 *)(vars + 0x90) = *(Q_003A6EA8 *)zero_vector;
        *(s32 *)(vars + 0x70) = -1;
        moby_set_state(moby, 0, -1);
    }
}
/* localdecomp:end func_L07_003A6EA8 */

/* localdecomp:start func_L07_003A6EF8 */
extern f32 D_L07_001DEF50;
extern void random_vector_xy(void *, f32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_darkening_smoke(void *, void *, s32, f32);

/* Puffs smoke, at random, from each of the hazard's nine points. */
void fire_hazard_emit_smoke(void *moby) {
    u8 *point = *(u8 **)((u8 *)moby + 0x68) + 0xA0;
    f32 velocity[4];
    f32 threshold = 0.95f;
    s32 i;

    for (i = 8; i >= 0; i--) {
        if (D_L07_001DEF50 < threshold) {
            random_vector_xy(velocity, 0.0030000003f);
            velocity[2] = rand_range(0.0050000004f, 0.020000001f);
            particle_spawn_darkening_smoke(point, velocity, 0x44, rand_range(0.05f, 0.1f));
        }
        point += 0x10;
    }
}
/* localdecomp:end func_L07_003A6EF8 */

/* localdecomp:start func_L07_003A6FC8 */
extern s32 timer_tick(void *);
extern f32 quad_ease_out(f32);

/* With the flag set, starts the hazard's 67-frame afterglow timer; otherwise counts it down and
   sizes the nine glow sprites by what is left. */
void fire_hazard_glow(u8 *moby, s32 restart) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 **sprites;
    s32 i;
    f32 strength;
    u8 *sprite;

    if (restart != 0) {
        *(s32 *)(vars + 0x158) = 0x43;
        return;
    }
    timer_tick(vars + 0x158);
    strength = (f32) * (s32 *)(vars + 0x158) / 33.0f;
    if (1.0f < strength) {
        strength = 1.0f;
    } else if (strength < 0.0f) {
        strength = 0.0f;
    }
    quad_ease_out(strength);
    sprites = (u8 **)(vars + 0x130);
    for (i = 8; i >= 0; i--) {
        sprite = *sprites;
        if (sprite != 0) {
            *(f32 *)(sprite + 0xC) = strength * 210000.0f * 0.75f;
        }
        sprites++;
    }
}
/* localdecomp:end func_L07_003A6FC8 */
