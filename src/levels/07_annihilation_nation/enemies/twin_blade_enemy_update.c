#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/twin_blade_enemy_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L07_00351C58 */
#include "vu0.h"
extern void twin_blade_enemy_init(struct Moby *);
extern void twin_blade_enemy_upkeep(struct Moby *);
extern void twin_blade_enemy_set_state(s32, s32);
extern void twin_blade_enemy_close_in(struct Moby *);
extern void twin_blade_enemy_walk_to_range(struct Moby *, f32);
extern void twin_blade_enemy_approach(struct Moby *, f32);
extern void twin_blade_enemy_hop(struct Moby *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void twin_blade_enemy_pick_approach(struct Moby *);
extern s32 twin_blade_enemy_choose_attack(struct Moby *, u8);
extern s32 twin_blade_enemy_try_hop(s32);
extern void twin_blade_enemy_end_swing(struct Moby *);
extern void twin_blade_enemy_end_hop(s32);
extern void twin_blade_enemy_taunt_update(s32);
extern void twin_blade_enemy_swing_hit_a(struct Moby *);
extern void twin_blade_enemy_swing_hit_b(struct Moby *);
extern void twin_blade_enemy_blade_hit(struct Moby *);
extern void enemy_group_kill(struct Moby *);
extern s32 enemy_group_token_take(s32, s32);
extern s32 walker_step_in_place(void *);
extern void walker_step_in_place_yaw(u8 *);
extern void walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick_short(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void moby_point_position(struct Moby *, s32, void *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 zero_vector;
__asm__(".extern D_L07_001D66B0, 16");

/* Update of an arena enemy with two blades (class 0x1769, or 0x1D8B in some modes): initializes
   it, handles damage, then runs one frame of its current state: entering the arena, approaching
   the hero, melee swings (13-16), a thrown shot (17), evasive hops (18-20), taunts and holding
   back while it has no attack token. */
void twin_blade_enemy_update(struct Moby *self) {
    struct TwinBladeEnemyVars *vars;
    vu0_v4 pos;
    vu0_v4 muzzle;
    s32 result;
    f32 aim;

    if (self->state == 0) twin_blade_enemy_init(self);
    twin_blade_enemy_upkeep(self);
    vars = self->pvar;
    switch (self->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(self);
        if (timer_tick_short(vars->unk_24E)) twin_blade_enemy_set_state((s32)self, 3);
        break;
    case 3:
        walker_step_in_place(self);
        twin_blade_enemy_set_state((s32)self, 4);
        break;
    case 4:
        walker_step_facing_point(self, (u8 *)vars->controller + 0x10);
        if (dist2_xy((u8 *)vars->controller + 0x10, &self->position) < 484.0f) {
            vars->unk_25E = 1;
            twin_blade_enemy_set_state((s32)self, 6);
        }
        break;
    case 5:
        walker_step_in_place(self);
        result = enemy_knockback_update(self, &vars->reaction);
        if (result & 1) {
            pos = self->position;
            pos.z += vars->damage.aim_height;
            explosion_spawn(&pos, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            crate_debris_spawn(self, 0x3FFF, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            enemy_group_kill(self);
            moby_play_sound(9, 0, self);
        } else if (result & 2) {
            if (vars->unk_25E != 0) {
                if (self->prev_state >= 7) {
                    twin_blade_enemy_set_state((s32)self, 7);
                } else {
                    twin_blade_enemy_set_state((s32)self, 6);
                }
            } else {
                twin_blade_enemy_set_state((s32)self, 4);
            }
        }
        break;
    case 6:
        walker_step_in_place(self);
        if (enemy_group_token_take(vars->controller, (s32)self) != 0) {
            twin_blade_enemy_set_state((s32)self, 7);
        } else {
            twin_blade_enemy_set_state((s32)self, 24);
        }
        break;
    case 7:
        walker_step_in_place(self);
        result = twin_blade_enemy_choose_attack(self, 0);
        if (result != -1) {
            vars->unk_466 = 0;
            vars->next_attack = result;
            vars->unk_465 = 1;
            twin_blade_enemy_pick_approach(self);
        }
        break;
    case 8:
        twin_blade_enemy_approach(self, 6.0f);
        break;
    case 9:
        twin_blade_enemy_approach(self, 10.0f);
        break;
    case 10:
        twin_blade_enemy_close_in(self);
        if (self->anim_flags & 2) twin_blade_enemy_set_state((s32)self, 11);
        break;
    case 11:
        twin_blade_enemy_approach(self, -1.0f);
        break;
    case 12:
        if (self->anim_flags & 2) twin_blade_enemy_set_state((s32)self, vars->next_attack + 13);
        break;
    case 13:
        ((s32 (*)(u8 *, f32))walker_step_in_place_yaw)(self,
            fast_atan2(vars->target_info.position.x - self->position.x,
                          vars->target_info.position.y - self->position.y));
        if (vars->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 14.0f && t <= 24.0f) twin_blade_enemy_swing_hit_a(self);
        }
        ((void (*)(u8 *, f32))twin_blade_enemy_end_swing)(self, 25.0f);
        break;
    case 14:
        walker_step_in_place(self);
        if (vars->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 12.0f && t <= 20.0f) twin_blade_enemy_swing_hit_b(self);
        }
        ((void (*)(u8 *, f32))twin_blade_enemy_end_swing)(self, 25.0f);
        break;
    case 15:
        walker_step_in_place(self);
        if (vars->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 15.0f && t <= 21.0f) twin_blade_enemy_blade_hit(self);
        }
        ((void (*)(u8 *, f32))twin_blade_enemy_end_swing)(self, 30.0f);
        break;
    case 16:
        if (vars->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 22.0f && t <= 26.0f) twin_blade_enemy_blade_hit(self);
        }
        twin_blade_enemy_hop(self, 13, 0, 1, moby_anim_frame_number(self), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        angle_approach(&self->rotation.z,
                          fast_atan2(vars->target_info.position.x - self->position.x,
                                        vars->target_info.position.y - self->position.y),
                          &vars->walker.turn_speed, vars->walker.turn_accel, vars->walker.turn_brake, vars->walker.max_turn_speed, 0);
        ((void (*)(u8 *, f32))twin_blade_enemy_end_swing)(self, 30.0f);
        break;
    case 17:
        walker_step_in_place(self);
        if (anim_frame_reached(self, 14.0f) && self->prev_seq == 14) {
            moby_point_position(self, 4, &muzzle);
            aim = angle_sub(fast_atan2(vars->target_info.position.x - muzzle.x, vars->target_info.position.y - muzzle.y),
                                self->rotation.z);
            if (aim > 0.7853982f) aim = 0.7853982f;
            else if (aim < -0.7853982f) aim = -0.7853982f;
            aim = angle_add(self->rotation.z, aim);
            pos.x = fast_cos(aim) * 1.0000001f;
            pos.y = fast_sin(aim) * 1.0000001f;
            pos.z = 0.0f;
            ninjabot_throw(self, &pos, &muzzle, &self->rotation, 0x10001, 1, 1.0f);
        }
        ((void (*)(u8 *, f32))twin_blade_enemy_end_swing)(self, 15.5f);
        break;
    case 18:
        twin_blade_enemy_hop(self, 8, 1, 1, moby_anim_frame_number(self), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        twin_blade_enemy_end_hop((s32)self);
        break;
    case 19:
        twin_blade_enemy_hop(self, 7, 1, -1, moby_anim_frame_number(self), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        twin_blade_enemy_end_hop((s32)self);
        break;
    case 20:
        twin_blade_enemy_hop(self, 9, 0, -1, moby_anim_frame_number(self), 1.5f, 3.0f, 8.0f, 24.0f, 16.0f);
        twin_blade_enemy_end_hop((s32)self);
        break;
    case 21:
    case 22:
    case 23:
        twin_blade_enemy_taunt_update((s32)self);
        break;
    case 24:
        twin_blade_enemy_walk_to_range(self, 5.5f);
        if (enemy_group_token_take(vars->controller, (s32)self) != 0) {
            twin_blade_enemy_set_state((s32)self, 6);
        } else if (dist2_xy(&self->position, &vars->target_info.position) < 36.0f) {
            twin_blade_enemy_try_hop((s32)self);
        }
        break;
    }
}
/* localdecomp:end func_L07_00351C58 */

/* localdecomp:start func_L07_00352510 */
/* Sets up the two-bladed enemy's pvars: scales health and the three attack damages by the arena
   mode's multiplier, switches to class 0x1D8B in modes 1 and 3, sets movement limits and the
   spawn and reset callbacks, then resets it. */
void twin_blade_enemy_init(struct Moby *self) {
    extern s32 arena_get_mode(void);
    extern f32 annihilation_mode_scale(s32);
    extern void moby_class_change(void *, s32, s32);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern void twin_blade_enemy_activate(s32);
    extern void twin_blade_enemy_spawn(s32);
    struct TwinBladeEnemyVars *vars = self->pvar;
    s32 arena_mode = arena_get_mode();
    struct TwinBladeEnemyRecord *block = &vars->damage;
    f32 scale = annihilation_mode_scale(arena_mode);
    block->health = vars->damage.max_health * scale;
    vars->damage.health = block->health;
    block->unk_14 = vars->damage.damage * scale;
    block->unk_15 = vars->damage.damage2 * scale;
    block->unk_16 = vars->damage.damage3 * scale;
    if (arena_mode == 1 || arena_mode == 3) moby_class_change(self, 0x1D8B, 0x1769);
    block->unk_28 = 20;
    block->unk_2A = 14;
    block->unk_10 = 1.25f;
    block->unk_0F = 0;
    block->unk_09 = 0;
    vars->reaction.behavior = 255;
    vars->reaction.state = 5;
    vars->reaction.ground_snap = 1.0f;
    vars->reaction.guard_flags |= 1;
    vars->walker.radius = 0.65f;
    vars->reaction.probe_offset = vars->reaction.probe_range = 0.5f;
    vars->walker.clearance = vars->reaction.repel = 0.15f;
    vars->walker.step_down = vars->walker.step_up = 0.5f;
    vars->walker.max_slope = 3.1415927f;
    vars->walker.turn_limit = 0.7853982f;
    vars->walker.gravity = 0.003920000046491623f;
    vars->walker.stop_distance = 0.2f;
    walker_set_params(self, 0.003200000151991844f, 0.05000000447034836f, 0.005026548635214567f, 0.12566371262073517f);
    { void (*on_reset)(s32) = twin_blade_enemy_activate;
    void (*on_spawn)(s32) = twin_blade_enemy_spawn;
    vars->unk_460 = 0;
    vars->on_spawn = on_spawn;
    vars->unk_25D = 2;
    vars->unk_24C = -1;
    vars->unk_25F = 7;
    vars->on_reset = on_reset; }
    twin_blade_enemy_spawn((s32)self);
}
/* localdecomp:end func_L07_00352510 */

/* localdecomp:start func_L07_00352758 */
#include "vu0.h"
/* Per-frame upkeep of the two-bladed enemy: takes hits and reports lost health to its group
   controller, dies if flagged, advances the blade texture scroll, queues the blade draw
   callback, aims a body joint at its target and damages whatever touches its body. */
void twin_blade_enemy_upkeep(struct Moby *self)
{
    extern u8 annihilation_camera[];
    extern s32 enemy_take_hit(struct Moby *, u8 *, s32, s32, s32);
    extern void arena_record_damage(s32, f32, f32);
    extern void arena_group_attack_order_release(void *);
    extern void damage_queue_add(struct Moby *, struct Moby *, s32, void *, void *, f32);
    extern void enemy_group_kill(struct Moby *);
    extern void arena_enemy_targeting_update(struct Moby *);
    extern void draw_callback2_add(void *, void *);
    extern void twin_blade_enemy_draw_blades(struct Moby *);
    extern void moby_point_position(struct Moby *, s32, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void joint_layer_drive(struct Moby *, u8 *, s32, f32, f32);
    extern void joint_layer_scale_by_flag(struct Moby *, s32, u8 *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(struct Moby *);
    extern void ball_damage_pushed(struct Moby *, u8 *, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 point;
    struct TwinBladeEnemyL07Vars *vars = self->pvar;
    f32 old_health, yaw_to_target;
    if (self->state == 1) return;
    old_health = vars->damage.health;
    if (enemy_take_hit(self, &vars->reaction, 0, 0, 0)) {
        arena_record_damage(vars->controller, old_health, vars->damage.health);
        vars->unk_467 = 0;
        arena_group_attack_order_release(self);
    }
    if (vars->walker.ground_material == 1) {
        qzero(&point);
        damage_queue_add(self, self, 0x10000, &point, &point, vars->damage.max_health);
    } else if (vars->damage.swallowed || vars->damage.sucked_in || vars->damage.life_state == 2) {
        enemy_group_kill(self);
        return;
    }
    arena_enemy_targeting_update(self);
    vars->unk_460 -= -0.120000005f;
    if (vars->unk_460 < 0.0f) vars->unk_460 += 1.0f;
    draw_callback2_add(twin_blade_enemy_draw_blades, self);
    if (vars->target_valid == 1) {
        moby_point_position(self, 9, &point);
        yaw_to_target = fast_atan2(((struct TwinBladeEnemyUpkeepRecord *)*(u8 **)&vars->unk_130[16])->unk_10 - point.x,
                             ((struct TwinBladeEnemyUpkeepRecord *)*(u8 **)&vars->unk_130[16])->unk_14 - point.y);
        vars->layer.target.z = angle_sub(yaw_to_target, self->rotation.z);
        if (vars->layer.target.z > 0.78539819f) vars->layer.target.z = 0.78539819f;
        else if (vars->layer.target.z < -0.78539819f) vars->layer.target.z = -0.78539819f;
        yaw_to_target = vec_distance_xy(&point, *(u8 **)&vars->unk_130[16] + 0x10);
        vars->layer.target.y = -fast_atan2(yaw_to_target, ((struct TwinBladeEnemyUpkeepRecord *)*(u8 **)&vars->unk_130[16])->unk_18 - point.z);
        if (vars->layer.target.y > 0.52359879f) vars->layer.target.y = 0.52359879f;
        else if (vars->layer.target.y < -0.52359879f) vars->layer.target.y = -0.52359879f;
    }
    joint_layer_drive(self, &vars->layer, 9, 0.0432f, 0.43200004f);
    joint_layer_scale_by_flag(self, 10, vars->node, 2.5f);
    if (self->in_view && vec_distance_squared(annihilation_camera, &self->position) < 576.0f) {
        moby_ground_probe(self);
        self->shadow_range = 22;
    }
    ball_damage_pushed(self, &self->position, 0x8000000, 0.8f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_00352758 */

/* localdecomp:start func_L07_00352A58 */
void arena_enemy_deactivate();
void twin_blade_enemy_set_state(s32, s32);

/* Spawn callback of the two-bladed enemy: resets the common enemy fields and puts it in state 1. */
void twin_blade_enemy_spawn(s32 moby) {
    arena_enemy_deactivate();
    twin_blade_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L07_00352A58 */

/* localdecomp:start func_L07_00352A88 */
void twin_blade_enemy_set_state(s32, s32);
void arena_enemy_activate();

/* Activation callback of the two-bladed enemy: restores its class scale, wakes the common enemy
   fields and puts it in state 2. */
void twin_blade_enemy_activate(s32 moby) {
    ((struct Moby *)moby)->scale = ((struct MobyClass *)(s32)((struct Moby *)moby)->pclass)->scale;
    arena_enemy_activate();
    twin_blade_enemy_set_state(moby, 2);
}
/* localdecomp:end func_L07_00352A88 */

/* localdecomp:start func_L07_00352AC8 */
/* Puts the two-bladed enemy into a state: sets the walker's speed limits and starts the
   animation that goes with it, then records the state. */
void twin_blade_enemy_set_state(s32 moby_addr, s32 state)
{
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void twin_blade_enemy_trail_reset();
    struct Moby *moby = (struct Moby *)moby_addr;
    struct TwinBladeEnemy2Vars *vars = moby->pvar;
    switch (state) {
    case 1: case 3: case 5: break;
    case 2:
        if (moby->cur_seq) moby_anim_blend(moby, 0, 0, 0);
        break;
    case 4:
        moby->mode_flags |= 0x5000;
        vars->unk_174 = vars->unk_170 = 0.0048f;
        vars->unk_178 = 0.100000009f;
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 7);
        break;
    case 6: case 7:
        if (moby->cur_seq) moby_anim_blend(moby, 0, 0, 4);
        break;
    case 8: case 24:
        vars->unk_178 = 0.050000004f;
        vars->unk_174 = vars->unk_170 = 0.0032000002f;
        if (vars->unk_200 > vars->unk_178) {
            vec_set_length(&vars->unk_1F0, &vars->unk_1F0, vars->unk_178);
            vars->unk_200 = vars->unk_178;
        }
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 2);
        break;
    case 9:
        vars->unk_178 = 0.100000009f;
        vars->unk_174 = vars->unk_170 = 0.0048f;
        if (vars->unk_200 > vars->unk_178) {
            vec_set_length(&vars->unk_1F0, &vars->unk_1F0, vars->unk_178);
            vars->unk_200 = vars->unk_178;
        }
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 2);
        break;
    case 10:
        vars->unk_174 = vars->unk_170 = 0.0072000003f;
        vars->unk_178 = 0.16000001f;
        if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 2);
        break;
    case 11:
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 2);
        break;
    case 12:
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 7);
        break;
    case 13:
        if (moby->cur_seq != 10) moby_anim_blend(moby, 10, 8, 7);
        break;
    case 14:
        if (moby->cur_seq != 11) moby_anim_blend(moby, 11, 8, 7);
        break;
    case 15:
        twin_blade_enemy_trail_reset(moby);
        vars->unk_467 = 1;
        if (moby->cur_seq != 12) moby_anim_blend(moby, 12, 10, 7);
        break;
    case 16:
        twin_blade_enemy_trail_reset(moby);
        vars->unk_467 = 1;
        if (moby->cur_seq != 13) moby_anim_blend(moby, 13, 4, 2);
        break;
    case 17:
        if (moby->cur_seq != 14) moby_anim_blend(moby, 14, 0, 2);
        break;
    case 18:
        if (moby->cur_seq != 8) moby_anim_blend(moby, 8, 0, 2);
        break;
    case 19:
        if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, 2);
        break;
    case 20:
        if (moby->cur_seq != 9) moby_anim_blend(moby, 9, 5, 5);
        break;
    case 21:
        twin_blade_enemy_trail_reset(moby);
        vars->unk_467 = 1;
        if (moby->cur_seq != 15) moby_anim_blend(moby, 15, 10, 5);
        break;
    case 22:
        if (moby->cur_seq != 16) moby_anim_blend(moby, 16, 9, 6);
        break;
    case 23:
        if (moby->cur_seq != 17) moby_anim_blend(moby, 17, 0, 2);
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_00352AC8 */

/* localdecomp:start func_L07_00352E88 */
extern f32 twin_blade_target_distance(struct Moby *);
extern u8 twin_blade_attack_max_range[];

/* Closes in for the chosen attack: if already just inside its maximum range, stops (state 8) and
   faces the target, otherwise walks towards a point at that range. */
void twin_blade_enemy_close_in(struct Moby *moby) {
    struct TwinBladeEnemyVars *vars;
    f32 reach;
    f32 distance;
    f32 *max_range;

    vars = moby->pvar;
    distance = twin_blade_target_distance(moby);
    max_range = (f32 *)(twin_blade_attack_max_range + vars->next_attack * 8);
    reach = *max_range - 0.5f;
    if (reach > distance) {
        f32 yaw;
        twin_blade_enemy_set_state((s32)moby, 8);
        yaw = fast_atan2(vars->target_info.position.x - moby->position.x,
                          vars->target_info.position.y - moby->position.y);
        ((void (*)(u8 *, f32))walker_step_in_place_yaw)(moby, yaw);
    } else {
        twin_blade_enemy_walk_to_range(moby, reach);
    }
}
/* localdecomp:end func_L07_00352E88 */

/* localdecomp:start func_L07_00352F30 */
extern s32 annihilation_frame_counter[1];
extern void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
extern f32 arena_steer_turn(s32, void *, f32 *, f32);
extern void arena_group_spread_angle(s32, void *, s32, s32, f32);
extern s32 walker_step_weaving(void *, f32 *, f32);

/* Walks the enemy towards the point at the given distance from its target, on its assigned
   bearing; every eighth frame it recalculates the weave around others in its group. */
void twin_blade_enemy_walk_to_range(struct Moby *moby, f32 range) {
    struct TwinBladeEnemyVars *vars = moby->pvar;
    f32 goal[4];
    f32 turn;
    s32 frame_slot;
    s32 moby_slot;

    vec_offset_by_angle_xy(goal, &vars->target_info.position.x, vars->unk_254, range);
    frame_slot = annihilation_frame_counter[0] & 7;
    moby_slot = ((s32)moby >> 8) & 7;
    if (frame_slot == moby_slot) {
        turn = angle_sub(vars->unk_250, vars->unk_254);
        vars->yaw = arena_steer_turn(vars->controller, moby, goal,
                                               turn * 0.15f);
        arena_group_spread_angle(vars->controller, moby, 0, 0, range);
    }
    walker_step_weaving(moby, goal, vars->yaw);
}
/* localdecomp:end func_L07_00352F30 */

/* localdecomp:start func_L07_00352FF0 */
void twin_blade_enemy_close_in(struct Moby *);
s32 enemy_group_token_take(s32, s32);
void twin_blade_enemy_set_state(s32, s32);
s32 arena_group_attack_order_next(struct Moby *);
s32 arena_group_may_attack(struct Moby *);
f32 twin_blade_target_distance(struct Moby *);
extern f32 angle_between(f32, f32);
extern u8 D_L07_001DD604_sdata[] __attribute__((section(".sdata")));

/* Approach state: keeps closing in and, once facing the target within 45 degrees and inside the
   attack's range with its turn to attack, starts the swing (at once when the leeway is positive,
   via state 12 otherwise). A positive leeway also makes it switch to state 10 when the target
   gets that far beyond range. */
void twin_blade_enemy_approach(struct Moby *moby, f32 leeway) {
    struct TwinBladeEnemyVars *vars = moby->pvar;
    f32 max_range;
    f32 facing_error;
    f32 distance;

    twin_blade_enemy_close_in(moby);
    if (enemy_group_token_take(vars->controller, (s32)moby) == 0) {
        twin_blade_enemy_set_state((s32)moby, 6);
        return;
    }
    facing_error = angle_between(fast_atan2(vars->target_info.position.x - moby->position.x,
                                    vars->target_info.position.y - moby->position.y),
                      moby->rotation.z);
    if (facing_error < DEG_TO_RAD(45.0f)) {
        distance = twin_blade_target_distance(moby);
        if (0.0f < leeway) {
            max_range = *(f32 *)(D_L07_001DD604_sdata + vars->next_attack * 8);
            if (distance < max_range) {
                vars->unk_24C = arena_group_attack_order_next(moby);
                if (arena_group_may_attack(moby) != 0) {
                    twin_blade_enemy_set_state((s32)moby, vars->next_attack + 0xD);
                }
            } else if (leeway + max_range < distance) {
                twin_blade_enemy_set_state((s32)moby, 0xA);
            }
        } else {
            max_range = *(f32 *)(D_L07_001DD604_sdata + vars->next_attack * 8);
            if (distance < max_range) {
                vars->unk_24C = arena_group_attack_order_next(moby);
                if (arena_group_may_attack(moby) != 0) {
                    twin_blade_enemy_set_state((s32)moby, 0xC);
                }
            }
        }
    }
}
/* localdecomp:end func_L07_00352FF0 */

/* localdecomp:start func_L07_00353178 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 cosine_ease(f32, f32, f32);
extern void walker_move_by(void *, void *);
/* During the given animation and frame window, moves the enemy along one of its own axes
   (forwards or sideways, sign gives the direction) through a hop that rises to the given height
   at the peak frame. */
void twin_blade_enemy_hop(struct Moby *self, s32 sequence, s32 axis, s32 direction,
                       f32 time, f32 distance, f32 height, f32 start, f32 end, f32 peak) {
    vu0_v4 position, step, delta;
    f32 arc;
    f32 ground_z;
    if (self->prev_seq != sequence) return;
    if (!(start <= time && time < end)) return;
    position = self->position;
    vec_set_length(&step, (u8 *)self + 0xC0 + axis * 16, (direction * distance) / (end - start));
    vec_add_ab(&position, &position, &step);
    if (time < 16.0f) arc = (time - start) / (peak - start);
    else arc = 1.0f - (time - peak) / (end - peak);
    ground_z = raycast_down_height_front(&position, 0, 0, 0.5f);
    position.z = cosine_ease(ground_z, ground_z + height, arc);
    vec_sub_ba(&delta, &position, &self->position);
    walker_move_by(self, &delta);
}
/* localdecomp:end func_L07_00353178 */

/* localdecomp:start func_L07_003532D0 */

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
} TwinBladeAttackMaxRangeEntry;

void twin_blade_enemy_set_state(s32, s32);

/* Picks how to move into the chosen attack from how far beyond its maximum range the target is:
   state 8 under 4 units, 9 under 8, otherwise 10. */
void twin_blade_enemy_pick_approach(struct Moby *moby) {
    struct TwinBladeEnemyVars *vars;
    f32 excess;

    vars = moby->pvar;
    excess = twin_blade_target_distance(moby) - ((TwinBladeAttackMaxRangeEntry *)twin_blade_attack_max_range)[vars->next_attack].unk_00;
    if (excess < 4.0f) {
        twin_blade_enemy_set_state((s32)moby, 8);
    } else if (excess < 8.0f) {
        twin_blade_enemy_set_state((s32)moby, 9);
    } else {
        twin_blade_enemy_set_state((s32)moby, 10);
    }
}
/* localdecomp:end func_L07_003532D0 */

/* localdecomp:start func_L07_00353378 */
extern s32 rand_int(s32, s32);
extern f32 twin_blade_attack_min_range;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
} SdataEntry;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
} TwinBladeAttackMinRangeEntry;


__asm__(".extern D_L07_001DD600, 4");

/* Picks one of the four melee attacks at random among those whose minimum range the target is
   beyond; when the flag is set it must also differ from the current one and be within maximum
   range. Returns the attack index or -1. */
s32 twin_blade_enemy_choose_attack(struct Moby *moby, u8 in_range_only) {
    u8 tried;
    struct TwinBladeEnemyVars *vars;
    f32 distance;
    s32 i;

    vars = moby->pvar;
    distance = twin_blade_target_distance(moby);
    tried = 0;
    i = 4;
    do {
        u8 attack = rand_int(0, --i);
        s32 k;

        do {
            for (k = 0; k < 4; k++) {
                if (attack < k)
                    continue;
                if ((tried >> k) & 1)
                    attack = attack + 1;
            }
        } while (0);
        if (((TwinBladeAttackMinRangeEntry *)(&twin_blade_attack_min_range))[attack].unk_00 <= distance) {
            if (in_range_only == 0)
                return attack;
            if (attack != vars->next_attack && distance <= ((SdataEntry *)D_L07_001DD604_sdata)[attack].unk_00)
                return attack;
        }
        tried |= 1 << attack;
    } while (i > 0);
    return -1;
}
/* localdecomp:end func_L07_00353378 */

/* localdecomp:start func_L07_00353498 */
extern s32 twin_blade_enemy_spot_clear(s32, s32, s32, f32);

/* Tries the three evasive hops (two sideways, one backwards) in random order and starts the
   first whose landing spot is clear. Returns 1 if one started, else 0. */
s32 twin_blade_enemy_try_hop(s32 moby) {
    u8 tried = 0;
    s32 count;
    s32 hop;
    s32 i;
    s32 axis;
    s32 direction;
    f32 distance;

    for (count = 3; count > 0; count--) {
        hop = rand_int(0, count - 1);
        for (i = 0; i < 3; i++) {
            if (hop < i) continue;
            hop += (tried >> i) & 1;
        }
        if (hop == 2) {
            distance = 1.5f;
            axis = 0;
            direction = -1;
        } else {
            direction = hop == 1 ? -1 : 1;
            distance = 1.8f;
            axis = 1;
        }
        if (twin_blade_enemy_spot_clear(moby, axis, direction, distance) != 0) {
            twin_blade_enemy_set_state(moby, hop + 0x12);
            return 1;
        }
        tried = (tried | (1 << hop)) & 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L07_00353498 */

/* localdecomp:start func_L07_003535B0 */

/* Starts one of two taunts at random (state 21 or 22). */
void twin_blade_enemy_taunt(s32 moby) {
    twin_blade_enemy_set_state(moby, rand_int(0, 1) + 0x15);
}
/* localdecomp:end func_L07_003535B0 */

/* localdecomp:start func_L07_003535E8 */
extern s32 anim_frame_reached_003535E8(void *);
extern f32 rand_range(f32, f32);
extern void arena_group_attack_order_release(s32);

/* Handles the end of a swing: at the given animation frame it counts the attack and picks what
   follows: another attack in a combo, a hop, a retreat when it has lost its attack token, or a
   new attack choice. The frame is passed in f12. */
void twin_blade_enemy_end_swing(struct Moby *moby) {
    struct TwinBladeEnemyVars *vars = moby->pvar;
    s32 next_attack;

    if (moby->prev_seq == moby->cur_seq) {
        if (anim_frame_reached_003535E8(moby) != 0) {
            next_attack = -1;
            vars->unk_465 = vars->unk_465 + 1;
            vars->unk_467 = 0;
            if (vars->unk_466 == 0) {
                if (rand_range(0.0f, 1.0f) < 0.7f) {
                    next_attack = twin_blade_enemy_choose_attack(moby, 1);
                }
            }
            if (enemy_group_token_take(vars->controller, moby) == 0) {
                arena_group_attack_order_release((s32)moby);
                if (twin_blade_enemy_spot_clear((s32)moby, 0, -1, 3.0f) != 0) {
                    twin_blade_enemy_set_state((s32)moby, 0x14);
                } else {
                    twin_blade_enemy_set_state((s32)moby, 6);
                }
            } else {
                if (next_attack == -1) {
                    arena_group_attack_order_release((s32)moby);
                    if (twin_blade_enemy_try_hop((s32)moby) == 0) {
                        twin_blade_enemy_set_state((s32)moby, 7);
                    }
                } else {
                    vars->next_attack = next_attack;
                    twin_blade_enemy_set_state((s32)moby, next_attack + 13);
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003535E8 */

/* localdecomp:start func_L07_00353730 */
s32 enemy_group_token_take(s32, s32);
void twin_blade_enemy_taunt(s32);
void twin_blade_enemy_set_state(s32, s32);

/* When a hop's animation finishes: taunts if a hit landed, otherwise returns to state 7 (may
   attack) or 6. */
void twin_blade_enemy_end_hop(s32 moby) {
    struct TwinBladeEnemyVars *vars = ((struct Moby *)moby)->pvar;

    if (((struct Moby *)moby)->anim_flags & 2) {
        if (vars->unk_466 != 0) {
            twin_blade_enemy_taunt(moby);
            vars->unk_466 = 0;
        } else {
            if (enemy_group_token_take(vars->controller, moby) == 0) {
                twin_blade_enemy_set_state(moby, 6);
            } else {
                twin_blade_enemy_set_state(moby, 7);
            }
        }
    }
}
/* localdecomp:end func_L07_00353730 */

/* localdecomp:start func_L07_003537B0 */

/* Stands still through a taunt and, when its animation ends, stops the blade trail and returns
   to state 7 (may attack) or 6. */
void twin_blade_enemy_taunt_update(s32 moby) {
    struct TwinBladeEnemyVars *vars = ((struct Moby *)moby)->pvar;

    walker_step_in_place((void *)moby);
    if (((struct Moby *)moby)->anim_flags & 2) {
        vars->unk_467 = 0;
        if (enemy_group_token_take(vars->controller, moby) == 0) {
            twin_blade_enemy_set_state(moby, 6);
        } else {
            twin_blade_enemy_set_state(moby, 7);
        }
    }
}
/* localdecomp:end func_L07_003537B0 */

/* localdecomp:start func_L07_00353820 */
#include "vu0.h"
extern s32 arena_path_is_clear(u8 *, struct Moby *, u8 *);

/* Asks the group controller whether the enemy can reach a point offset along the selected axis
   by direction times scale times 2.2. */
s32 twin_blade_enemy_spot_clear(s32 moby_addr, s32 axis, s32 direction, f32 scale) {
    struct Moby *self = (struct Moby *)moby_addr;
    struct TwinBladeEnemyVars *vars = self->pvar;
    vu0_v4 spot;

    vec_set_length(&spot, (u8 *)self + (axis * 16 + 0xC0), scale * (f32)direction * 2.2f);
    vec_add_ba(&spot, &self->position, &spot);
    return arena_path_is_clear((u8 *)vars->controller, self, (u8 *)&spot);
}
/* localdecomp:end func_L07_00353820 */

/* localdecomp:start func_L07_003538A0 */
extern s32 ball_damage_pushed_at_joint(struct Moby *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 hero_in_hit_list(s32);

/* Damages around joints 4 and 5 for the first swing and counts a hit if the hero was among those
   caught. */
void twin_blade_enemy_swing_hit_a(struct Moby *moby) {
    struct TwinBladeEnemyVars *vars = moby->pvar;

    if (hero_in_hit_list(ball_damage_pushed_at_joint(moby, 4, 0.3f, 0x10001, (f32)vars->damage.damage, 1.0f, 0, 1, 0)) != 0) {
        vars->unk_466++;
    } else if (hero_in_hit_list(ball_damage_pushed_at_joint(moby, 5, 0.5f, 0x10001, (f32)vars->damage.damage, 1.0f, 0, 1, 0)) != 0) {
        vars->unk_466++;
    }
}
/* localdecomp:end func_L07_003538A0 */

/* localdecomp:start func_L07_00353980 */

/* Damages around joints 8, 7 and 6 for the second swing and counts a hit if the hero was among
   those caught. */
void twin_blade_enemy_swing_hit_b(struct Moby *moby) {
    struct TwinBladeEnemyVars *vars = moby->pvar;

    if (hero_in_hit_list(ball_damage_pushed_at_joint(moby, 8, 0.75f, 0x10001, (f32)vars->damage.damage2, 1.0f, 0, 1, 0)) != 0) {
        vars->unk_466++;
    } else if (hero_in_hit_list(ball_damage_pushed_at_joint(moby, 7, 0.45f, 0x10001, (f32)vars->damage.damage2, 1.0f, 0, 1, 0)) != 0) {
        vars->unk_466++;
    } else if (hero_in_hit_list(ball_damage_pushed_at_joint(moby, 6, 0.25f, 0x10001, (f32)vars->damage.damage2, 1.0f, 0, 1, 0)) != 0) {
        vars->unk_466++;
    }
}
/* localdecomp:end func_L07_00353980 */

/* localdecomp:start func_L07_00353AB0 */
#include "vu0.h"
extern struct CollLineResult coll_line_result;
extern struct Hero hero;
extern s32 hero_moby[];
extern void dir_turn_towards(void *, void *, void *, f32, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Blade hit test for a swing: traces damaging lines along the blade and, while a trail is
   recorded, along points swept from the previous blade position, counting a hit when the hero is
   struck. */
void twin_blade_enemy_blade_hit(struct Moby *moby) {
    extern s32 ball_damage_pushed(struct Moby *, f32, void *, s32, f32, f32, s32, s32, s32);
    vu0_v4 blade_base, blade_tip, blade, last_blade, sweep_point;
    struct TwinBladeEnemyVars *vars = moby->pvar;
    s32 newest;
    f32 share;

    moby_point_position(moby, 4, &blade_base);
    moby_point_position(moby, 1, &blade_tip);
    if (vars->unk_467 && vars->unk_469) {
        newest = (vars->unk_468 + vars->unk_469 - 1) % 10;
        vec_sub_ba(&last_blade, (u8 *)&vars->unk_260[352] + newest * 16, (u8 *)&vars->unk_260[192] + newest * 16);
        vec_sub_ab(&blade, &blade_tip, &blade_base);
        share = 1.0f;
        while ((share -= 0.34f) > 0.0f) {
            dir_turn_towards(&sweep_point, &last_blade, &blade, share, 0);
            vec_add_ab(&sweep_point, &blade_base, &sweep_point);
            if (coll_line_damage(moby, &blade_base, &sweep_point, 0x10001, 0, 1, 0, (f32)vars->damage.damage3, 1.0f) &&
                coll_line_result.moby == hero.body_moby) {
                vars->unk_466++;
                return;
            }
        }
    }
    if (coll_line_damage(moby, &blade_base, &blade_tip, 0x10001, 0, 1, 0, (f32)vars->damage.damage3, 1.0f) && coll_line_result.moby == (void *)hero_moby[0]) {
        vars->unk_466++;
    } else if (ball_damage_pushed(moby, 0.3f, &blade_base, 0x10001, (f32)vars->damage.damage3, 1.0f, 0, 1, 0)) {
        vars->unk_466++;
    }
}
/* localdecomp:end func_L07_00353AB0 */

/* localdecomp:start func_L07_00353D20 */
extern s32 sphere_hit_mobys_l07[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ s32 unk_68;
} TwinBladeEnemyUpdateData;


/* Returns 1 if the hero's body moby is among the first n mobys in the last damage hit list, else
   0. */
s32 hero_in_hit_list(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (sphere_hit_mobys_l07[i] == hero_moby[0]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_00353D20 */

/* localdecomp:start func_L07_00353D60 */
void vec_distance_xy(void *, s32);

void twin_blade_target_distance_00353D60(void *arg0) __asm__("func_L07_00353D60");
/* Returns the horizontal distance from the moby to its target. */
void twin_blade_target_distance_00353D60(void *arg0) {
    vec_distance_xy(arg0 + 0x10, (((TwinBladeEnemyUpdateData *)arg0)->unk_68) + 0x130);
}
/* localdecomp:end func_L07_00353D60 */

/* localdecomp:start func_L07_00353D88 */

/* Empties the blade trail's history. */
void twin_blade_enemy_trail_reset(struct Moby *moby) {
    struct TwinBladeEnemyVars *vars = *(u8 **)&moby->pvar;

    vars->unk_468 = 0;
    vars->unk_469 = 0;
}
/* localdecomp:end func_L07_00353D88 */

/* localdecomp:start func_L07_00353D98 */

static __inline__ void copy_00353D98(vu0_q *d, vu0_q *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x320];
    vu0_q a[10];
    vu0_q b[10];
    u8 pad460[0x8];
    u8 head;
    u8 count;
} TwinBladeTrailVars;

/* Appends a blade base and tip to the trail's 10-entry ring, dropping the oldest when full. */
void twin_blade_enemy_trail_push(struct Moby *moby, void *base, void *tip) {
    TwinBladeTrailVars *vars = moby->pvar;
    int i;

    vars->count++;
    if (vars->count > 10) {
        vars->head = (vars->head + 1) % 10;
        vars->count = 10;
    }
    i = (vars->head + vars->count - 1) % 10;
    copy_00353D98(&vars->a[i], base);
    copy_00353D98(&vars->b[i], tip);
}
/* localdecomp:end func_L07_00353D98 */

/* localdecomp:start func_L07_00353E10 */
/* Draw callback: draws both blades as two layered beams and, while swinging, records the first
   blade in the trail and draws the trail. */
void twin_blade_enemy_draw_blades(struct Moby *moby) {
    extern void moby_point_position(struct Moby *, s32, void *);
    extern void fx_beam(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, f32);
    extern void twin_blade_enemy_trail_push(struct Moby *, void *, void *);
    extern void twin_blade_enemy_draw_trail(void *, void *, s32, s32, s32);
    f32 base[4] __attribute__((aligned(16)));
    f32 tip[4] __attribute__((aligned(16)));
    struct TwinBladeEnemyL07Vars *vars = moby->pvar;
    moby_point_position(moby,0,base);
    moby_point_position(moby,1,tip);
    fx_beam(base,tip,14,1,0.08f,0.75f,0x7F000080,0x7F000080,0x7F000080,0x7F000080,vars->unk_460);
    fx_beam(base,tip,14,1,0.018f,0.75f,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,vars->unk_460);
    if (vars->unk_467) {
        twin_blade_enemy_trail_push(moby,base,tip);
        twin_blade_enemy_draw_trail(vars->bases,vars->tips,vars->count,vars->unk_468,vars->unk_46A+100);
    }
    moby_point_position(moby,2,base);
    moby_point_position(moby,3,tip);
    fx_beam(base,tip,14,1,0.08f,0.75f,0x7F000080,0x7F000080,0x7F000080,0x7F000080,vars->unk_460);
    fx_beam(base,tip,14,1,0.018f,0.75f,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,vars->unk_460);
}
/* localdecomp:end func_L07_00353E10 */

/* localdecomp:start func_L07_00353FF0 */
extern void fx_strip_vu1_setup(void);
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, long);
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern f32 twin_blade_trail_vertices[10][6];
extern s32 twin_blade_trail_colors[10][2];
extern f32 twin_blade_trail_texcoords[10][4];
extern f32 twin_blade_trail_segment_lengths[10] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} TwinBladeEnemyUpdateTipEntry;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} TwinBladeEnemyUpdateBaseEntry;


/* Draws the blade trail as a textured strip from two point rings (bases and tips), with color
   and texture coordinate running by distance along the trail. */
void twin_blade_enemy_draw_trail(void *bases, void *tips, s32 count, s32 start, s32 texture)
{
    s32 i, j, next, color, k;
    f32 length, along, inv_length;
    struct TwinBladeTrailVertice *vertex;
    if (count < 2) return;
    fx_strip_vu1_setup();
    length = 0.0f;
    packet_set_gs_register(6, fx_tex0(texture));
    packet_set_gs_register(0x14, 0xFF9000000260L);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x4000000044L);
    for (i = 0; i < count; i++) {
        j = (i + start) % count;
        next = (j + 1) % count;
        if (i != count - 1) {
            f32 d = vec_distance((u8 *)bases + j * 16, (u8 *)bases + next * 16);
            length += d;
            twin_blade_trail_segment_lengths[i] = d;
        }
        vertex = twin_blade_trail_vertices[i];
        vertex->unk_00 = ((TwinBladeEnemyUpdateBaseEntry *)bases)[j].unk_00;
        vertex->unk_04 = ((TwinBladeEnemyUpdateBaseEntry *)bases)[j].unk_04;
        vertex->unk_08 = ((TwinBladeEnemyUpdateBaseEntry *)bases)[j].unk_08;
        vertex->unk_0C = ((TwinBladeEnemyUpdateTipEntry *)tips)[j].unk_00;
        vertex->unk_10 = ((TwinBladeEnemyUpdateTipEntry *)tips)[j].unk_04;
        vertex->unk_14 = ((TwinBladeEnemyUpdateTipEntry *)tips)[j].unk_08;
    }
    inv_length = 1.0f / length;
    along = 0.0f;
    for (k = 0; k < count; k++) {
        color = colour_lerp(0x804020, 0x30202080, along);
        twin_blade_trail_colors[k][0] = twin_blade_trail_colors[k][1] = color;
        twin_blade_trail_texcoords[k][0] = along;
        twin_blade_trail_texcoords[k][2] = along;
        twin_blade_trail_texcoords[k][1] = 0.0f;
        along += twin_blade_trail_segment_lengths[k] * inv_length;
        twin_blade_trail_texcoords[k][3] = 1.0f;
    }
    fx_strip(count * 2, twin_blade_trail_vertices, twin_blade_trail_colors, twin_blade_trail_texcoords, 1);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L07_00353FF0 */
