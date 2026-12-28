#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_U_L07_00350F58 */
#include "vu0.h"
extern void twin_blade_enemy_init_us(struct Moby *);
extern void twin_blade_enemy_upkeep_us(struct Moby *);
extern void twin_blade_enemy_set_state_us(s32, s32);
extern void twin_blade_enemy_close_in(struct Moby *);
extern void twin_blade_enemy_walk_to_range(struct Moby *, f32);
extern void twin_blade_enemy_approach(struct Moby *, f32);
extern void twin_blade_enemy_hop(struct Moby *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void twin_blade_enemy_pick_approach(struct Moby *);
extern s32 twin_blade_enemy_choose_attack(struct Moby *, u8);
extern s32 twin_blade_enemy_try_hop(s32);
extern void twin_blade_enemy_end_swing(struct Moby *, f32);
extern void twin_blade_enemy_end_hop(s32);
extern void twin_blade_enemy_taunt_update(s32);
extern void twin_blade_enemy_swing_hit_a(struct Moby *);
extern void twin_blade_enemy_swing_hit_b(struct Moby *);
extern void twin_blade_enemy_blade_hit(struct Moby *);
extern void enemy_group_kill(struct Moby *);
extern s32 enemy_group_token_take(s32, s32);
extern s32 walker_step_in_place(void *);
extern s32 walker_step_in_place_yaw(struct Moby *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick_short_us(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void moby_point_position_us(struct Moby *, s32, void *);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 zero_vector_l07_us;
__asm__(".extern D_L07_001D66B0, 16");

/* Update of an arena enemy with two blades (class 0x1769, or 0x1D8B in some modes): initializes
   it, handles damage, then runs one frame of its current state: entering the arena, approaching
   the hero, melee swings (13-16), a thrown shot (17), evasive hops (18-20), taunts and holding
   back while it has no attack token. */
void twin_blade_enemy_update_us(struct Moby *self) {
    struct TwinBladeEnemyVars *v;
    vu0_v4 a;
    vu0_v4 b;
    s32 r;
    f32 ang;

    if (self->state == 0) twin_blade_enemy_init_us(self);
    twin_blade_enemy_upkeep_us(self);
    v = self->pvar;
    switch (self->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(self);
        if (timer_tick_short_us(v->unk_24E)) twin_blade_enemy_set_state_us((s32)self, 3);
        break;
    case 3:
        walker_step_in_place(self);
        twin_blade_enemy_set_state_us((s32)self, 4);
        break;
    case 4:
        walker_step_facing_point(self, (u8 *)v->controller + 0x10);
        if (dist2_xy((u8 *)v->controller + 0x10, &self->position) < 484.0f) {
            v->unk_25E = 1;
            twin_blade_enemy_set_state_us((s32)self, 6);
        }
        break;
    case 5:
        walker_step_in_place(self);
        r = enemy_knockback_update(self, &v->reaction);
        if (r & 1) {
            a = self->position;
            a.z += v->damage.aim_height;
            explosion_spawn_us(&a, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            crate_debris_spawn_us(self, 0x3FFF, &zero_vector_l07_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            enemy_group_kill(self);
            moby_play_sound_us(9, 0, self);
        } else if (r & 2) {
            if (v->unk_25E != 0) {
                if (self->prev_state >= 7) {
                    twin_blade_enemy_set_state_us((s32)self, 7);
                } else {
                    twin_blade_enemy_set_state_us((s32)self, 6);
                }
            } else {
                twin_blade_enemy_set_state_us((s32)self, 4);
            }
        }
        break;
    case 6:
        walker_step_in_place(self);
        if (enemy_group_token_take(v->controller, (s32)self) != 0) {
            twin_blade_enemy_set_state_us((s32)self, 7);
        } else {
            twin_blade_enemy_set_state_us((s32)self, 24);
        }
        break;
    case 7:
        walker_step_in_place(self);
        r = twin_blade_enemy_choose_attack(self, 0);
        if (r != -1) {
            v->unk_466 = 0;
            v->next_attack = r;
            v->unk_465 = 1;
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
        if (self->anim_flags & 2) twin_blade_enemy_set_state_us((s32)self, 11);
        break;
    case 11:
        twin_blade_enemy_approach(self, -1.0f);
        break;
    case 12:
        if (self->anim_flags & 2) twin_blade_enemy_set_state_us((s32)self, v->next_attack + 13);
        break;
    case 13:
        walker_step_in_place_yaw(self,
            vec3_scale_in_place_us(v->target_info.position.x - self->position.x,
                          v->target_info.position.y - self->position.y));
        if (v->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 14.0f && t <= 24.0f) twin_blade_enemy_swing_hit_a(self);
        }
        twin_blade_enemy_end_swing(self, 25.0f);
        break;
    case 14:
        walker_step_in_place(self);
        if (v->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 12.0f && t <= 20.0f) twin_blade_enemy_swing_hit_b(self);
        }
        twin_blade_enemy_end_swing(self, 25.0f);
        break;
    case 15:
        walker_step_in_place(self);
        if (v->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 15.0f && t <= 21.0f) twin_blade_enemy_blade_hit(self);
        }
        twin_blade_enemy_end_swing(self, 30.0f);
        break;
    case 16:
        if (v->unk_466 == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 22.0f && t <= 26.0f) twin_blade_enemy_blade_hit(self);
        }
        twin_blade_enemy_hop(self, 13, 0, 1, moby_anim_frame_number(self), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        angle_approach(&self->rotation.z,
                          vec3_scale_in_place_us(v->target_info.position.x - self->position.x,
                                        v->target_info.position.y - self->position.y),
                          &v->walker.turn_speed, v->walker.turn_accel, v->walker.turn_brake, v->walker.max_turn_speed, 0);
        twin_blade_enemy_end_swing(self, 30.0f);
        break;
    case 17:
        walker_step_in_place(self);
        if (anim_frame_reached_us(self, 14.0f) && self->prev_seq == 14) {
            moby_point_position_us(self, 4, &b);
            ang = angle_sub_us(vec3_scale_in_place_us(v->target_info.position.x - b.x, v->target_info.position.y - b.y),
                                self->rotation.z);
            if (ang > DEG_TO_RAD(45.0f)) ang = DEG_TO_RAD(45.0f);
            else if (ang < -DEG_TO_RAD(45.0f)) ang = -DEG_TO_RAD(45.0f);
            ang = angle_add_us(self->rotation.z, ang);
            a.x = fast_cos_us(ang) * 0.8333334f;
            a.y = fast_sin_us(ang) * 0.8333334f;
            a.z = 0.0f;
            ninjabot_throw(self, &a, &b, &self->rotation, 0x10001, 1, 1.0f);
        }
        twin_blade_enemy_end_swing(self, 15.5f);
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
        if (enemy_group_token_take(v->controller, (s32)self) != 0) {
            twin_blade_enemy_set_state_us((s32)self, 6);
        } else if (dist2_xy(&self->position, &v->target_info.position) < 36.0f) {
            twin_blade_enemy_try_hop((s32)self);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_00350F58 */
