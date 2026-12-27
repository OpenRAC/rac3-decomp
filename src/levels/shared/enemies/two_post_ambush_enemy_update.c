#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L08_003A1BE8 */
extern vu0_v4 hero_position;
extern u8 spark_zero_velocity[8];
extern f32 two_post_enemy_shot_gravity;
__asm__(".extern D_L08_001DE240, 4");
extern s32 ambush_burst_splash_start_color_a;
__asm__(".extern D_L08_001DE260, 4");
extern s32 ambush_burst_splash_end_color_a;
__asm__(".extern D_L08_001DE264, 4");
extern s32 ambush_burst_splash_start_color_b;
__asm__(".extern D_L08_001DE268, 4");
extern s32 ambush_burst_splash_end_color_b;
__asm__(".extern D_L08_001DE26C, 4");
extern s32 ambush_burst_splash_fade_in_frames;
__asm__(".extern D_L08_001DE270, 4");
extern s32 ambush_burst_splash_blend_frames;
__asm__(".extern D_L08_001DE274, 4");
extern s32 ambush_burst_splash_fade_out_frames;
__asm__(".extern D_L08_001DE278, 4");
extern s32 ambush_burst_cold_splash_color_a;
__asm__(".extern D_L08_001DE27C, 4");
extern s32 ambush_burst_cold_splash_color_b;
__asm__(".extern D_L08_001DE280, 4");
extern f32 ambush_burst_cold_splash_size_min;
__asm__(".extern D_L08_001DE284, 4");
extern f32 ambush_burst_cold_splash_size_max;
__asm__(".extern D_L08_001DE288, 4");
extern f32 ambush_burst_thrown_speed;
__asm__(".extern D_L08_001DE28C, 4");
extern f32 ambush_burst_splash_speed;
__asm__(".extern D_L08_001DE290, 4");

extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
extern void *thrown_explosive_spawn(void *, void *, void *, f32, f32);
extern void particle_spray_along_axis(void *, void *, void *);

/* Burst effect at origin: particles and splashes thrown towards the hero from the moby, one
   thrown object from `thrown_explosive_spawn` and a spray from `particle_spray_along_axis`. */
void ambush_enemy_burst_effect(struct Moby *moby, u8 *origin) {
    vu0_v4 to_hero;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 unused; /* never used: retail's frame has a dead 16-byte slot at 0x40 */
    vu0_v4 velocity;
    vu0_v4 tmp;
    s32 i;
    s32 c1, c2;
    f32 g, f;

    vec_sub_ab(&to_hero, &hero_position, &moby->position);
    vec_set_length(&to_hero, &to_hero, 1.0f);
    up = *(vu0_v4 *)&moby->matrix[2];
    vec3_cross(&side, &up, &to_hero);
    for (i = 0; i < 10; i++) {
        vec_scale(&tmp, &up, rand_range_signed(0.0f, 0.5f));
        vec_add_ab(&velocity, &tmp, &to_hero);
        vec_scale(&tmp, &side, rand_range_signed(0.0f, 0.5f));
        vec_add_ab(&velocity, &tmp, &velocity);
        vec_scale(&velocity, &velocity, rand_range(ambush_burst_splash_speed * 0.4f, ambush_burst_splash_speed) * 0.020000001f);
        c1 = colour_lerp(ambush_burst_splash_start_color_a, ambush_burst_splash_start_color_b, rand_range(0.0f, 1.0f));
        c2 = colour_lerp(ambush_burst_splash_end_color_a, ambush_burst_splash_end_color_b, rand_range(0.0f, 1.0f));
        g = rand_range((f32)ambush_burst_splash_fade_out_frames * 0.5f, (f32)ambush_burst_splash_fade_out_frames * 2.5f);
        particle_spawn_three_phase(origin, &velocity, spark_zero_velocity, c1, c2, (ambush_burst_splash_fade_in_frames * 5 + 2) / 6, (ambush_burst_splash_blend_frames * 5 + 2) / 6,
            (s32)((g * 5.0f + 2.0f) / 6.0f), -1);
        vec_scale(&velocity, &velocity, rand_range(1.5f, 2.5f));
        f = rand_range(ambush_burst_cold_splash_size_min, ambush_burst_cold_splash_size_max) * 210000.0f;
        particle_spawn_cold_splash(origin, &velocity, ambush_burst_cold_splash_color_a, ambush_burst_cold_splash_color_b, (rand_int(0x78, 0xF0) * 5 + 2) / 6, 0, f);
    }
    vec_scale(&tmp, &up, rand_range_signed(0.0f, 0.75f));
    vec_add_ab(&velocity, &tmp, &to_hero);
    vec_scale(&tmp, &side, rand_range_signed(0.0f, 0.5f));
    vec_add_ab(&velocity, &tmp, &velocity);
    vec_scale(&velocity, &velocity, rand_range(ambush_burst_thrown_speed * 0.7f, ambush_burst_thrown_speed) * 0.020000001f);
    thrown_explosive_spawn(origin, &velocity, moby, 0.0f, two_post_enemy_shot_gravity);
    particle_spray_along_axis(moby, origin, &to_hero);
}
/* localdecomp:end func_L08_003A1BE8 */

/* localdecomp:start func_L08_003A1FA0 */


extern u8 *moby_array;
extern TwoPostEnemyPath *map_path_table_two_post_enemy_l08[];
extern s32 level_current;
extern s32 two_post_enemy_volley_shot_count;
__asm__(".extern D_L08_001DE230, 4");
extern f32 two_post_enemy_aim_jitter_per_unit;
__asm__(".extern D_L08_001DE234, 4");
extern f32 two_post_enemy_shoot_anim_frame;
__asm__(".extern D_L08_001DE238, 4");
extern f32 two_post_enemy_shot_speed_per_unit;
__asm__(".extern D_L08_001DE23C, 4");
extern f32 two_post_enemy_strike_range;
__asm__(".extern D_L08_001DE244, 4");
extern s32 two_post_enemy_strike_second_start_frame;
__asm__(".extern D_L08_001DE248, 4");
extern s32 two_post_enemy_strike_second_end_frame;
__asm__(".extern D_L08_001DE24C, 4");
extern s32 two_post_enemy_strike_first_start_frame;
__asm__(".extern D_L08_001DE250, 4");
extern s32 two_post_enemy_strike_first_end_frame;
__asm__(".extern D_L08_001DE254, 4");
__asm__(".extern D_L08_001DE240, 4");
extern f32 D_L08_001DE258;
__asm__(".extern D_L08_001DE258, 4");

extern s32 two_post_enemy_common_update(void *);
extern void aquatos_scaled_prop_update(void *);
extern s32 trigger_set_conditions_met(struct Moby *, s32);
extern s32 trigger_set_second_group_entered(struct Moby *, s32);
extern void enemy_death_8c4(void *);
extern void help_show_throttled(s32, u32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_remove(void *);
extern void moby_killed(void *, s32, s32);
extern void crate_debris_spawn(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern void ball_damage_pushed_at_joint(struct Moby *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 sphere_in_view(void *, s32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void death_list_add(void *, s32, s32);
extern void vec_jitter(void *, f32);
extern void moby_point_position(void *, s32, void *);

#define kill_3A1FA0(obj) { \
    u8 *o_ = (obj); \
    f32 a_ = 3.0f; \
    f32 b_ = 6.0f; \
    f32 c_ = -1.0f; \
    f32 d_ = 1.0f; \
    func_L01_00451FE0(o_, 0x4FFF, D_L08_001D66B0, a_, b_, a_, b_, 0xFF, c_, c_, 0xB4, 0, 0, 0x23, d_, d_, 0, 3); \
    func_L01_00451FE0(o_, 0x4FFF, D_L08_001D66B0, a_, b_, a_, b_, 0xFF, c_, c_, 0xB4, 0, 0, 0x23, d_, d_, 0, 3); \
    func_L01_004443E8(o_, 0, 3); \
    func_003C2880(o_); \
}

#define kill_cur_3A1FA0(st) { \
    s32 idx_ = (st)->post_index ? (st)->moby_index2 : (st)->moby_index; \
    if (idx_ != -1) { \
        kill_3A1FA0(D_L08_001DF21C + (idx_ << 8)) \
        if ((st)->post_index == 0) { \
            (st)->moby_index = -1; \
        } else { \
            (st)->moby_index2 = -1; \
        } \
    } \
}

/* Update of a level 8 enemy that works from two posts, each with its own path, area and linked
   object: it moves to a free post, walks toward its target, lobs shots, strikes up close,
   returns home, and breaks the linked objects when it uses them or dies. */
void two_post_ambush_enemy_update(struct Moby *moby) {
    struct TwoPostAmbushEnemyVars *vars = moby->pvar;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    s32 i;
    s32 hit_flags;
    s32 post_free;
    s32 path_index;
    s32 r;
    TwoPostEnemyPath *path;
    f32 d0;
    f32 height_diff;
    f32 f;

    if (two_post_enemy_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }
    switch (moby->behavior) {
    case 3:
        post_free = 0;
        if (trigger_set_conditions_met(moby, 0)) {
            post_free = 1;
            vars->post_index = 0;
        } else if (trigger_set_conditions_met(moby, 1)) {
            vars->post_index = 1;
            post_free = 1;
        }
        if (vars->unk_320 != 0) {
            if (point_in_shape_group(&vars->target_info.position, vars->shape_group_2D8)) {
                moby_set_state(moby, 1, 0);
            }
        }
        if (vars->unk_324 != 0) {
            if (point_in_shape_group(&vars->target_info.position, vars->shape_group_2F0)) {
                moby_set_state(moby, 1, 0);
            }
        }
        if (post_free) {
            s32 cur;
            ((struct { u8 _p[0x320]; s32 v[2]; } *)vars)->v[vars->post_index] = 1;
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, 4, 1);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            cur = vars->post_index ? vars->moby_index2 : vars->moby_index;
            if (cur != -1) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 0:
        if (vars->target_info.valid == 1) {
            if (trigger_set_second_group_entered(moby, 0)) {
                vars->post_index = 0;
                if (vars->unk_320 == 0) {
                    moby_set_state(moby, 0xB, 3);
                } else {
                    moby_set_state(moby, 4, 1);
                    if (moby->cur_seq != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                }
            } else if (trigger_set_second_group_entered(moby, 1)) {
                vars->post_index = 1;
                if (vars->unk_324 == 0) {
                    moby_set_state(moby, 0xB, 3);
                } else {
                    moby_set_state(moby, 4, 1);
                    if (moby->cur_seq != 2) {
                        moby_anim_blend(moby, 2, 0, 8);
                    }
                }
            }
        }
        break;
    case 1:
        if (vars->target_info.valid != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 6, 0);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            vars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        ball_damage_pushed(moby, &moby->position, 0x10000, 0, 1, 0, D_L08_001DE258, 8.0f, 1.0f);
        break;
    case 2:
        hit_flags = enemy_knockback_update(moby, &vars->reaction);
        if (moby_state_entered(moby) && moby->prev_state == 2) {
            kill_cur_3A1FA0(vars)
        }
        if (hit_flags & 1) {
            enemy_death_8c4(moby);
            death_list_add(moby, 7, 0);
            { vu0_v4 *p20 = &v20;
            vu0_v4 *p10 = &v10;
            for (i = 4; i < 8; i++) {
                moby_point_position(moby, i, p20);
                v10 = v20;
                v10.w = 5.0f;
                if (sphere_in_view(p10, 0, 255.0f) >= 0) {
                    ambush_enemy_burst_effect(moby, (u8 *)p20);
                }
            } }
            if (vars->moby_index != -1) {
                kill_3A1FA0(moby_array + (vars->moby_index << 8))
            }
            if (vars->moby_index2 != -1) {
                kill_3A1FA0(moby_array + (vars->moby_index2 << 8))
            }
            return;
        }
        if (hit_flags & 2) {
            if (vars->target_info.valid == 1) {
                moby_set_state(moby, 4, 1);
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 8);
                }
            } else {
                moby_set_state(moby, 1, 0);
                vars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) && moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        break;
    case 2:
        if (vars->post_index != 0 && vars->unk_2E8 == -1) {
            vars->post_index = 0;
        }
        { s32 n2 = vars->post_index ? vars->unk_2E8 : vars->unk_2D0;
        path = map_path_table_two_post_enemy_l08[n2]; }
        if (moby_state_entered(moby)) {
            if (level_current == 8) {
                help_show_throttled(0xB76, 0x3A98);
            }
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            d0 = dist2_xy(&path->pt[0], &vars->point2);
            if (dist2_xy((u8 *)path + (path->n << 4), &vars->point2) < d0) {
                moby->position.x = path->pt[path->n - 1].x;
                moby->position.y = path->pt[path->n - 1].y;
            } else {
                moby->position.x = path->pt[0].x;
                moby->position.y = path->pt[0].y;
            }
            moby->rotation.z = fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y);
        }
        if (anim_frame_reached(moby, 20.0f) && moby->prev_seq == 0) {
            u8 *o;
            if (vars->post_index != 0) {
                o = moby_array + (vars->moby_index2 << 8);
            } else {
                o = moby_array + (vars->moby_index << 8);
            }
            if (vars->moby_index == -1 && vars->post_index == 0 && vars->moby_index2 != -1) {
                o = moby_array + (vars->moby_index2 << 8);
            }
            kill_3A1FA0(o)
            if (vars->post_index == 0) {
                vars->moby_index = -1;
            } else {
                vars->moby_index2 = -1;
            }
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        break;
    case 4:
        if (vars->post_index != 0 && vars->unk_2E8 == -1) {
            vars->post_index = 0;
        }
        if (vars->post_index == 0 && vars->moby_index != -1) {
            kill_3A1FA0(moby_array + (vars->moby_index << 8))
            if (vars->post_index == 0) {
                vars->moby_index = -1;
            }
        } else if (vars->post_index != 0 && vars->moby_index2 != -1) {
            kill_3A1FA0(moby_array + (vars->moby_index2 << 8))
            if (vars->post_index != 0) {
                vars->moby_index2 = -1;
            }
        }
        path_index = vars->post_index ? vars->unk_2E8 : vars->unk_2D0;
        if (moby_state_entered(moby)) {
            vars->walker.flags &= ~4;
            vars->walker.flags &= ~0x10;
            vars->walker.step_up = 0.7f;
            vars->walker.step_down = 0.7f;
            moby->mode_flags &= 0xFEFF;
            vars->walker.max_slope = 12.566371f;
            vars->walker.flags |= 3;
            if (path_index != -1) {
                path = map_path_table_two_post_enemy_l08[path_index];
                d0 = dist2_xy(&path->pt[0], &vars->point2);
                if (dist2_xy((u8 *)path + (path->n << 4), &vars->point2) < d0) {
                    walker_set_path(moby, path, 0, 0);
                } else {
                    walker_set_path(moby, path, path->n - 1, path->n - 1);
                }
            }
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if (path_index == -1) {
            walker_step_facing_point(moby, &vars->target_info.position);
            if (vec_distance_xy(&moby->position, &vars->target_info.position) < two_post_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        } else {
            height_diff = fabs_asm(moby->position.z - vars->target_info.position.z);
            r = walker_follow_path_by_index(moby, path_index);
            if (vec_distance_xy(&moby->position, &vars->target_info.position) < two_post_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            } else if (r != 0 || moby->state_time >= 0x33 || height_diff > 3.0f) {
                moby_set_state(moby, 7, -1);
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
            if (vec_distance_xy(&moby->position, &vars->target_info.position) < 6.0f) {
                moby_set_state(moby, 7, -1);
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        }
        if (!point_in_shape_group(&vars->target_info.position, vars->post_index ? vars->shape_group_2F0 : vars->shape_group_2D8)) {
            moby_set_state(moby, 6, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        ball_damage_pushed(moby, &moby->position, 0x10000, 0, 1, 0, D_L08_001DE258, 8.0f, 1.0f);
        break;
    case 6:
        if (moby_state_entered(moby) && moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        walker_step_facing_point(moby, &vars->point2);
        if (vec_distance_xy(&moby->position, &vars->point2) < vars->walker.stop_distance) {
            moby_set_state(moby, 1, 0);
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        }
        break;
    case 7:
        walker_turn_towards(moby, fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y));
        if (moby_state_entered(moby) && moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
        }
        break;
    case 8:
        walker_turn_towards(moby, fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y));
        if (moby_state_entered(moby)) {
            vars->counter = 0;
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if (two_post_enemy_shoot_anim_frame < moby_anim_frame_number(moby) && vars->counter < two_post_enemy_volley_shot_count) {
            f32 dist = vec_distance_xy(&moby->position, &vars->target_info.position);
            f32 sp;
            vu0_v4 *pv = &v10;
            v10 = *(vu0_v4 *)&vars->target_info.position;
            if (vars->counter != 0) {
                vec_jitter(pv, two_post_enemy_aim_jitter_per_unit * dist);
            }
            sp = two_post_enemy_shot_speed_per_unit * dist;
            moby_point_position(moby, 2, &v20);
            sp = sp * 0.020000001f;
            vec_sub_ab(&v30, &v10, &v20);
            vec_set_length(&v30, &v30, sp);
            v30.z = ballistic_launch_vz(&v20, pv, 0, sp, -(two_post_enemy_shot_gravity * 0.00040000002f));
            thrown_explosive_spawn(&v20, &v30, moby, (f32)vars->damage_record.damage, two_post_enemy_shot_gravity);
            (vars->counter)++;
        }
        break;
    case 9:
        if (moby_state_entered(moby) && moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, 8);
        }
        walker_turn_towards(moby, fast_atan2(vars->target_info.position.x - moby->position.x, vars->target_info.position.y - moby->position.y));
        f = moby_anim_frame_number(moby);
        if (f < (f32)two_post_enemy_strike_first_end_frame && (f32)two_post_enemy_strike_first_start_frame < f) {
            ball_damage_pushed_at_joint(moby, 0, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (f < (f32)two_post_enemy_strike_second_end_frame && (f32)two_post_enemy_strike_second_start_frame < f) {
            ball_damage_pushed_at_joint(moby, 1, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        break;
    }
    aquatos_scaled_prop_update(moby);
}
/* localdecomp:end func_L08_003A1FA0 */
