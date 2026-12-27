#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/florana_flyer_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L02_003A3988 */
#include "vu0.h"


extern s32 flying_enemy_damage_step(void *);
extern void flying_enemy_report_killed(s32);
extern void flying_enemy_end_frame(void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void particle_spawn_cold_splash(void *, void *, f32, s32, s32, s16, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern f32 angle_add(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void nav_goal_set_moby(void *, s32, void *);
extern void nav_goal_update(void *, void *, s32, s32);
extern void walker_step_weaving(void *, void *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void walker_turn_towards(void *, f32);
extern void ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);

__asm__(".extern D_L02_001D6694, 4");
__asm__(".extern D_L02_001DDCF0, 4");
__asm__(".extern D_L02_001DDD00, 4");
__asm__(".extern D_L02_001DDD04, 4");
__asm__(".extern D_L02_001DDD14, 4");
__asm__(".extern D_L02_001DDCF4, 4");
__asm__(".extern D_L02_001DDD10, 4");
__asm__(".extern D_L02_001DDD08, 4");
__asm__(".extern D_L02_001DDD0C, 4");
__asm__(".extern D_L02_001DDCF8, 4");
__asm__(".extern D_L02_001DDCFC, 4");
__asm__(".extern D_L02_001DDCA4, 4");
__asm__(".extern D_L02_001DDCAC, 4");
__asm__(".extern D_L02_001DDCB8, 4");
__asm__(".extern D_L02_001DDCBC, 4");
__asm__(".extern D_L02_001DDCC0, 4");
__asm__(".extern D_L02_001DDCC4, 4");
__asm__(".extern D_L02_001DDCE8, 4");
__asm__(".extern D_L02_001DDCC8, 4");
__asm__(".extern D_L02_001DDCA8, 4");
__asm__(".extern D_L02_001DDCCC, 4");
__asm__(".extern D_L02_001DDCD0, 4");
__asm__(".extern D_L02_001DDCB0, 4");
__asm__(".extern D_L02_001DDCB4, 4");
__asm__(".extern D_L02_001DDCD4, 4");
__asm__(".extern D_L02_001DDCDC, 4");
__asm__(".extern D_L02_001DDCE0, 4");
__asm__(".extern D_L02_001DDCD8, 4");
__asm__(".extern D_L02_001DDCEC, 4");
__asm__(".extern D_L02_001DDCE4, 4");
extern struct Hero hero;
extern s32 game_mode_current;
extern s32 flying_enemy_death_splash_count;
extern f32 flying_enemy_death_splash_speed_min;
extern f32 flying_enemy_death_splash_speed_max;
extern f32 flying_enemy_death_splash_velocity_jitter;
extern f32 flying_enemy_death_splash_height_offset;
extern f32 flying_enemy_death_splash_position_jitter;
extern f32 flying_enemy_death_splash_size_min;
extern f32 flying_enemy_death_splash_size_max;
extern s32 D_L02_001DDCF8;
extern s32 D_L02_001DDCFC;
extern s32 flying_enemy_death_chunk_count;
extern f32 flying_enemy_death_chunk_position_jitter;
extern f32 flying_enemy_death_chunk_spread_speed_min;
extern f32 flying_enemy_death_chunk_spread_speed_max;
extern f32 flying_enemy_death_chunk_rise_speed_min;
extern f32 flying_enemy_death_chunk_rise_speed_max;
extern s32 flying_enemy_death_chunk_blend_frames;
extern f32 flying_enemy_death_chunk_fall_accel;
extern s32 flying_enemy_death_chunk_particle_count;
extern f32 flying_enemy_death_chunk_start_size;
extern f32 flying_enemy_death_chunk_end_size;
extern f32 flying_enemy_death_chunk_particle_position_jitter;
extern f32 flying_enemy_death_chunk_end_velocity_jitter;
extern s32 flying_enemy_death_chunk_start_color_a;
extern s32 flying_enemy_death_chunk_start_color_b;
extern s32 flying_enemy_death_chunk_end_color_b;
extern s32 flying_enemy_death_chunk_end_color_a;
extern s32 flying_enemy_death_chunk_fade_out_frames;
extern s32 flying_enemy_death_chunk_fade_in_frames;

/*
 * Per-frame update of a flying enemy: removes it when its setup or hit check says so, bursts it
 * into particles when its health runs out, then runs its behavior sub-state and movement state:
 * wandering, approaching a point, circling back and attacking.
 */
void florana_flyer_update(FloranaFlyerUpdateView *self) {
    FloranaFlyerUpdateFlyingEnemyVars *vars;
    vu0_v4 axis, a, b, c;
    s32 i, k, j, knockback_result, s16v, s17v;
    f32 f20, f21;
    f32 *yaw;
    f32 target_yaw;

    vars = self->d;
    if (flying_enemy_damage_step(self) != 0) {
        moby_remove(self);
        return;
    }
    if (game_mode_current == 2) {
        if ((self->fl.b0 ^ 1) & 1) {
            self->unk_98 = 0;
            self->fl.w = (self->fl.w | 0x41) & 0xEFFF;
            moby_sounds_stop(self, 1);
            vars->unk_314 = 1;
        }
        return;
    }
    if (vars->unk_314 != 0) {
        self->fl.w &= 0xFFBE;
        self->fl.w |= self->owner->unk_44 & 0x1000;
        self->unk_98 = self->owner->unk_10;
        vars->unk_314 = 0;
    }
    /* Out of health: throw the two particle bursts and remove the moby. Sub-state 3 (knocked
       back) waits for the flight to end first. */
    if (vars->unk_30 <= 0.0f && self->mode != 3) {
        flying_enemy_report_killed((s32)self);
        moby_play_sound(3, 0, self);
        {
            s32 i, k, j;
            *(vu0_q *)&axis = 0;
            axis.z = 1.0f;
            for (i = 0; i < flying_enemy_death_splash_count; i++) {
                vec_set_length(&a, &axis, rand_range(flying_enemy_death_splash_speed_min, flying_enemy_death_splash_speed_max) * 0.020000001f);
                vec_jitter(&a, flying_enemy_death_splash_velocity_jitter * 0.020000001f);
                vec_set_length(&b, &axis, flying_enemy_death_splash_height_offset);
                vec_add_ab(&b, &b, &self->pos);
                vec_jitter(&b, flying_enemy_death_splash_position_jitter);
                f20 = rand_range(flying_enemy_death_splash_size_min, flying_enemy_death_splash_size_max) * 210000.0f;
                particle_spawn_cold_splash(&b, &a, f20, D_L02_001DDCF8, D_L02_001DDCFC, (rand_int(120, 240) * 5 + 2) / 6, 0);
            }
            for (k = 0; k < flying_enemy_death_chunk_count; k++) { f32 ang2, hgt, rad;
                a = self->pos;
                vec_jitter(&a, flying_enemy_death_chunk_position_jitter);
                ang2 = rand_angle();
                rad = rand_range(flying_enemy_death_chunk_spread_speed_min, flying_enemy_death_chunk_spread_speed_max);
                hgt = rand_range(flying_enemy_death_chunk_rise_speed_min, flying_enemy_death_chunk_rise_speed_max);
                rad = rad * 0.020000001f;
                qzero(&b);
                b.x += fast_cos(ang2) * rad;
                b.y += fast_sin(ang2) * rad;
                b.z += hgt * 0.020000001f;
                c = b;
                c.z -= flying_enemy_death_chunk_fall_accel * 0.00040000002f * (f32)((flying_enemy_death_chunk_blend_frames * 5 + 2) / 6);
                for (j = 0; j < flying_enemy_death_chunk_particle_count; j++) {
                    f32 r1, r2;
                    r1 = rand_range(0.5f, 1.5f);
                    b.w = r1 * flying_enemy_death_chunk_start_size;
                    c.w = r1 * flying_enemy_death_chunk_end_size;
                    vec_jitter(&a, flying_enemy_death_chunk_particle_position_jitter);
                    vec_jitter(&c, flying_enemy_death_chunk_end_velocity_jitter * 0.020000001f);
                    s16v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_start_color_a, flying_enemy_death_chunk_start_color_b);
                    s17v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_end_color_a, flying_enemy_death_chunk_end_color_b);
                    r2 = rand_range((f32)flying_enemy_death_chunk_fade_out_frames * 0.5f, (f32)flying_enemy_death_chunk_fade_out_frames * 2.5f);
                    particle_spawn_three_phase(&a, &b, &c, s16v, s17v, (flying_enemy_death_chunk_fade_in_frames * 5 + 2) / 6,
                                      (flying_enemy_death_chunk_blend_frames * 5 + 2) / 6, (s32)((r2 * 5.0f + 2.0f) / 6.0f), -1);
                }
            }
        }
        moby_remove(self);
        return;
    }
    switch (self->mode) {
    case 0:
        if (moby_substate_entered(self) != 0) {
            vars->react_delay = (rand_int(0, 30) * 5 + 2) / 6;
        }
        if (vars->unk_234 == 1) {
            if (timer_tick_short(&vars->react_delay) != 0) {
                moby_set_state(self, 3, 2);
                break;
            }
        }
        if (vars->alerted != 0) {
            if (timer_tick_short(&vars->react_delay) != 0) {
                moby_set_state(self, 2, 1);
                vars->alerted = 0;
                if (vars->give_up_timer < 250) {
                    vars->give_up_timer = (rand_int(480, 600) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 1:
        if (vars->unk_234 == 1) {
            moby_set_state(self, 3, 2);
            break;
        }
        if (vars->give_up_timer == 0) {
            moby_set_state(self, 1, 0);
        }
        break;
    case 2:
        if (vars->target == (s32)hero.body_moby) {
            if (hero.ground_frames != 0) {
                approach_float(&self->pos.z, hero.body_center.z, 0.060000002f);
            }
        } else {
            approach_float(&self->pos.z, vars->unk_220.z, 0.020000001f);
        }
        if (vars->unk_234 != 1) {
            if (moby_substate_entered(self) == 0) {
                moby_set_state(self, 1, 0);
                if (self->unk_43 != 1) {
                    moby_anim_blend(self, 1, 0, 0);
                }
                vars->give_up_timer = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        knockback_result = enemy_knockback_update(self, vars->hit_block);
        if (vars->unk_30 <= 0.0f) {
            self->angle = angle_add(self->angle, 0.6981317f);
            if (self->unk_BC == 0) {
                moby_play_sound(3, 0, self);
                self->unk_BC = 1;
            }
        }
        if (knockback_result & 1) {
            flying_enemy_report_killed((s32)self);
            {
                s32 i, k, j;
                *(vu0_q *)&axis = 0;
                axis.z = 1.0f;
                for (i = 0; i < flying_enemy_death_splash_count; i++) {
                    vec_set_length(&a, &axis, rand_range(flying_enemy_death_splash_speed_min, flying_enemy_death_splash_speed_max) * 0.020000001f);
                    vec_jitter(&a, flying_enemy_death_splash_velocity_jitter * 0.020000001f);
                    vec_set_length(&b, &axis, flying_enemy_death_splash_height_offset);
                    vec_add_ab(&b, &b, &self->pos);
                    vec_jitter(&b, flying_enemy_death_splash_position_jitter);
                    f20 = rand_range(flying_enemy_death_splash_size_min, flying_enemy_death_splash_size_max) * 210000.0f;
                    particle_spawn_cold_splash(&b, &a, f20, D_L02_001DDCF8, D_L02_001DDCFC, (rand_int(120, 240) * 5 + 2) / 6, 0);
                }
                for (k = 0; k < flying_enemy_death_chunk_count; k++) { f32 ang2, hgt, rad;
                    a = self->pos;
                    vec_jitter(&a, flying_enemy_death_chunk_position_jitter);
                    ang2 = rand_angle();
                    rad = rand_range(flying_enemy_death_chunk_spread_speed_min, flying_enemy_death_chunk_spread_speed_max);
                    hgt = rand_range(flying_enemy_death_chunk_rise_speed_min, flying_enemy_death_chunk_rise_speed_max);
                    rad = rad * 0.020000001f;
                    qzero(&b);
                    b.x += fast_cos(ang2) * rad;
                    b.y += fast_sin(ang2) * rad;
                    b.z += hgt * 0.020000001f;
                    c = b;
                    c.z -= flying_enemy_death_chunk_fall_accel * 0.00040000002f * (f32)((flying_enemy_death_chunk_blend_frames * 5 + 2) / 6);
                    for (j = 0; j < flying_enemy_death_chunk_particle_count; j++) {
                        f32 r1, r2;
                        r1 = rand_range(0.5f, 1.5f);
                        b.w = r1 * flying_enemy_death_chunk_start_size;
                        c.w = r1 * flying_enemy_death_chunk_end_size;
                        vec_jitter(&a, flying_enemy_death_chunk_particle_position_jitter);
                        vec_jitter(&c, flying_enemy_death_chunk_end_velocity_jitter * 0.020000001f);
                        s16v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_start_color_a, flying_enemy_death_chunk_start_color_b);
                        s17v = colour_lerp(rand_range(0.0f, 1.0f), flying_enemy_death_chunk_end_color_a, flying_enemy_death_chunk_end_color_b);
                        r2 = rand_range((f32)flying_enemy_death_chunk_fade_out_frames * 0.5f, (f32)flying_enemy_death_chunk_fade_out_frames * 2.5f);
                        particle_spawn_three_phase(&a, &b, &c, s16v, s17v, (flying_enemy_death_chunk_fade_in_frames * 5 + 2) / 6,
                                          (flying_enemy_death_chunk_blend_frames * 5 + 2) / 6, (s32)((r2 * 5.0f + 2.0f) / 6.0f), -1);
                    }
                }
            }
            moby_remove(self);
            return;
        } else if (knockback_result & 2) {
            if (vars->unk_234 == 1) {
                moby_set_state(self, 3, 2);
            } else {
                moby_set_state(self, 2, 1);
                vars->give_up_timer = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }
    /* Movement, by state. */
    switch (self->state) {
    case 2:
        break;
    case 1:
        if (moby_state_entered(self) != 0) {
            f20 = rand_angle();
            f21 = rand_range(1.0f, 3.0f);
            qzero(&vars->point);
            vars->point.x = fast_cos(f20) * f21;
            vars->point.y = fast_sin(f20) * f21;
            vec_add_ab(&vars->point, &vars->point, &vars->point2);
            if (vars->zone != -1 && point_in_shape_group(&vars->point, vars->zone) == 0) {
                vars->point = vars->point2;
            }
            vars->unk_2DC = rand_int(300, 530);
            walker_set_params(self, 0.0064000003f, 0.120000005f, 0.005585054f, 0.34906587f);
        }
        walker_step(self, &vars->point, self->yaw);
        yaw = &self->yaw;
        target_yaw = fast_atan2(vars->point.x - self->pos.x, vars->point.y - self->pos.y);
        angle_approach(yaw, vars->rate, target_yaw, 0.005585054f, 0.005585054f, 0.34906587f, 0);
        if (vec_distance_xy(&self->pos, &vars->point) < 0.75f) {
            f20 = rand_angle();
            f21 = rand_range(1.0f, 3.0f);
            qzero(&vars->point);
            vars->point.x = fast_cos(f20) * f21;
            vars->point.y = fast_sin(f20) * f21;
            vec_add_ab(&vars->point, &vars->point, &vars->point2);
            if (vars->zone != -1 && point_in_shape_group(&vars->point, vars->zone) == 0) {
                vars->point = vars->point2;
            }
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            nav_goal_set_moby(self, vars->target, &vars->nav_goal.waypoint.x);
            walker_set_params(self, 0.0068000006f, 0.14000002f, 0.010053097f, 0.25132743f);
        }
        nav_goal_update(self, &vars->nav_goal.waypoint.x, 0, 0);
        walker_step_weaving(self, &vars->nav_goal.waypoint.x, vars->yaw);
        if (vec_distance_xy(&self->pos, &vars->unk_220) < 1.3f) {
            if (self->unk_43 != 3) {
                moby_anim_blend(self, 3, 0, 5);
            }
            moby_set_state(self, 4, -1);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            vec_sub_ba(&axis, &self->pos, &vars->unk_220);
            vec_set_length(&axis, &axis, rand_range(4.0f, 5.0f));
            vec_add_ab(&vars->point, &self->pos, &axis);
        }
        walker_step_facing_point(self, &vars->point);
        if (vec_distance_xy(&self->pos, &vars->point) < 0.5f || self->unk_96 >= 0x79) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        walker_set_params(self, 0.0192f, 0.36f, 0.010053097f, 0.25132743f);
        if (vec_distance_xy(&self->pos, &vars->unk_220) > 1.2f && self->unk_42 == 3 && moby_anim_frame_number(self) > 8.0f) {
            self->unk_48 = 1.0f;
        } else if (self->unk_42 == 3) {
            moby_anim_frame_number(self);
        }
        walker_turn_towards(self, fast_atan2(vars->unk_220.x - self->pos.x, vars->unk_220.y - self->pos.y));
        self->unk_48 = 1.0f;
        if (vars->unk_5F != 0) {
            ball_damage_pushed_at_joint(self, 0, 0.5f, 0x10001, (f32)vars->unk_44, 1.0f, 0, 1, 0);
        } else {
            ball_damage_pushed_at_joint(self, 0, 0.5f, 1, (f32)vars->unk_44, 1.0f, 0, 1, 0);
        }
        if (self->unk_60 & 2) {
            if (self->unk_43 != 1) {
                moby_anim_blend(self, 1, 0, 5);
            }
            moby_set_state(self, 5, -1);
            walker_set_params(self, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
            if (vars->target != (s32)hero.body_moby) {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    }
    flying_enemy_end_frame(self);
}
/* localdecomp:end func_L02_003A3988 */

/* localdecomp:start func_L02_003A49F0 */
extern s32 florana_flyer_init(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_group_flag_same_class(void *);
extern void skill_point_award(s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 level_current;
extern s32 level_current_003A49F0;
__asm__(".extern D_001D545C_003A49F0, 16");
extern s32 skill_point_7_kill_count;
extern s32 skill_point_7_kill_count_003A49F0;
__asm__(".extern D_001D67B0_003A49F0, 16");
extern s32 level_frame_count;

/* Damage and upkeep step for the flying enemy: returns 1 when it should be removed. Handles hits
   (counting kills by three weapon moby classes on level 5 toward skill point 7) and, every
   eighth frame, joins the enemy roster and looks for a target. */
s32 flying_enemy_damage_step(void *arg)
{
    struct Moby *a0 = arg;
    struct FlyingEnemyDamageStepVars *vars = a0->pvar;
    struct Moby *attacker;

    if (a0->state == 0 && florana_flyer_init(a0) != 0) {
        return 1;
    }
    if (vars->damage.life_state == 2) {
        goto die;
    }
    attacker = 0;
    if (level_current == 5) {
        struct MobyHit *hit = damage_queue_get(a0, 0x10000, 1);
        if (hit != 0) {
            attacker = (struct Moby *)hit->attacker;
        }
    }
    if (enemy_take_hit(a0, &vars->reaction, 0, 0, 0) != 0) {
        moby_group_flag_same_class(a0);
        if (level_current_003A49F0 == 5 && vars->damage.health <= 0.0f && attacker != 0) {
            s16 attacker_class = attacker->oclass;
            if (attacker_class == 0x189B || attacker_class == 0x1BC3 || attacker_class == 0x1D3E) {
                s32 kill_count = skill_point_7_kill_count_003A49F0 + 1;
                skill_point_7_kill_count = kill_count;
                if (kill_count >= 15) {
                    skill_point_award(7);
                }
            }
        }
    }
    enemy_infection_update(a0, &vars->damage, 0);
    if (vars->damage.swallowed != 0) {
die:
        flying_enemy_report_killed((s32)a0);
        return 1;
    }
    if (((s16)a0->uid + 8) % 8 != level_frame_count % 8) {
        return 0;
    }
    if (vars->damage.infected != 0) {
        enemy_roster_add(a0, 3);
        if (a0->behavior == 0) {
            enemy_find_target(a0, vars->zone_2C0, vars->position_2C4, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(a0, vars->zone_2C8, vars->position_2CC, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if (vars->position_2CC > 0.0f) {
            enemy_roster_add(a0, 3);
        }
        if (a0->behavior == 0) {
            enemy_find_target(a0, vars->zone_2C0, vars->position_2C4, vars->unk_2E0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(a0, vars->zone_2C8, vars->position_2CC, vars->unk_2E0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L02_003A49F0 */

/* localdecomp:start func_L02_003A4CC0 */
extern s32 skill_point_7_kill_count_florana;
__asm__(".extern D_L02_001D67B0, 4");
extern s32 level_current_003A4CC0;
__asm__(".extern D_001D545C_003A4CC0, 16");
extern f32 raycast_down_height_front(void *, s32, f32, void *);
extern f32 rand_range_signed(f32, f32);

/* Sets up the flying enemy's pvars on its first frame: home position, hover height, walker
   speeds, size (four times the class scale) and first state. Returns 1 when the enemy should be
   removed instead (level 2, with +0x2C4 below 1). */
s32 florana_flyer_init(void *arg) {
    struct Moby *moby = arg;
    FlyingEnemyInitVars *vars = moby->pvar;
    vu0_v4 *pos = &moby->position;

    vars->home = moby->position;
    skill_point_7_kill_count_florana = 0;
    vars->angle = rand_angle();
    moby->position.z = raycast_down_height_front(pos, 0, 0.5f, 0) + 0.5f;
    if (moby->position.z < 2.0f) {
        moby->position.z = vars->home.z;
    }
    if (vars->unk_2C4 < 1.0f && level_current == 2) {
        return 1;
    }
    vars->unk_310 = rand_range_signed(15.0f, 35.0f) * 0.017453292f;
    vars->reaction.state = 6;
    vars->reaction.death_sequence = 0;
    vars->reaction.keeps_speed = 1;
    vars->reaction.hit_acceleration = 0.010000001f;
    vars->reaction.probe_range = 0.5f;
    vars->reaction.behavior = 3;
    vars->reaction.death_end_frame = 15;
    vars->reaction.death_stop_frame = 6;
    vars->reaction.hit_speed = 0.3f;
    vars->reaction.hit_up_speed = 0.020000001f;
    vars->reaction.hit_fall_acceleration = 0.010000001f;
    vars->reaction.damping = 0.00040000002f;
    vars->reaction.probe_offset = 0.5f;
    vars->reaction.repel = 0.15f;
    vars->reaction.no_flinch = 1;
    vars->reaction.finish_frame = 255;
    vars->reaction.light_hit_key = 0;
    vars->reaction.heavy_hit_key = 0;
    vars->reaction.death_key = 0;
    if (vars->home.z > 310.0f) {
        if (level_current_003A4CC0 == 2) {
            vars->reaction.minimum_height = 310.0f;
        }
    } else {
        if (level_current_003A4CC0 == 2) {
            vars->reaction.minimum_height = 25.0f;
        }
    }
    if (level_current_003A4CC0 == 5) {
        vars->reaction.minimum_height = moby->position.z - 25.0f;
    }
    moby->scale = ((FlyingEnemyScaleClass *)moby->pclass)->scale * 4.0f;
    vars->walker.step_down = 1.0f;
    vars->walker.flags |= 4;
    vars->walker.radius = 0.45f;
    vars->walker.clearance = 0.05f;
    vars->walker.step_up = 0.5f;
    vars->walker.max_slope = 0.7853982f;
    vars->walker.turn_limit = 0.34906584f;
    vars->walker.gravity = 0.00392f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    vars->damage.look_distance = 20;
    vars->damage.look_height = 14;
    if (vars->damage.max_health == 0) {
        vars->damage.health = 1.0f;
        vars->damage.max_health = 1;
    }
    vars->damage.hit_sound = 1;
    vars->damage.life_state = 1;
    vars->damage.aim_height = 0.3f;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003A4CC0 */

/* localdecomp:start func_L02_003A5010 */
void moby_killed(s32, s32, s32);
/* Reports the moby as killed (moby_killed with 0 and 3). */
void flying_enemy_report_killed(s32 moby) {
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L02_003A5010 */
