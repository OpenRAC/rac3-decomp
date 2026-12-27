#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "names/variants/levels/28_aquatos_sewers/enemies/ambush_enemy_update.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L28_003930D0 */

extern u8 *moby_table_base_aquatos_sewers;
extern u8 zero_vector[8];
extern struct MapPathTable *map_path_table[];
extern s32 level_current;
extern s32 ambush_enemy_volley_shot_count;
extern f32 ambush_enemy_aim_jitter_per_unit;
extern f32 ambush_enemy_shoot_anim_frame;
extern f32 ambush_enemy_shot_speed_per_unit;
extern f32 ambush_enemy_shot_gravity;
extern f32 ambush_enemy_strike_range;
extern s32 ambush_enemy_strike_second_start_frame;
extern s32 ambush_enemy_strike_second_end_frame;
extern s32 ambush_enemy_strike_first_start_frame;
extern s32 ambush_enemy_strike_first_end_frame;
extern f32 D_L28_001DDCC0;
__asm__(".extern D_L28_001DDC98, 4");
__asm__(".extern D_L28_001DDC9C, 4");
__asm__(".extern D_L28_001DDCA0, 4");
__asm__(".extern D_L28_001DDCA4, 4");
__asm__(".extern D_L28_001DDCA8, 4");
__asm__(".extern D_L28_001DDCAC, 4");
__asm__(".extern D_L28_001DDCB0, 4");
__asm__(".extern D_L28_001DDCB4, 4");
__asm__(".extern D_L28_001DDCB8, 4");
__asm__(".extern D_L28_001DDCBC, 4");
__asm__(".extern D_L28_001DDCC0, 4");

extern s32 ambush_enemy_check_hit(struct Moby *);
extern void ambush_enemy_tick(struct Moby *);
extern s32 ambush_enemy_trigger_met(struct Moby *, s32);
extern s32 ambush_enemy_point_in_wake_area(struct Moby *, s32);
extern void enemy_die_drop_crystal(void *);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 point_in_shape_group(void *, s32);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void crate_debris_spawn(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32,
                              s32);
extern void moby_killed(void *, s32, s32);
extern void death_list_add(void *, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern void ambush_enemy_burst_effect(struct Moby *, u8 *);
extern void help_show_throttled(s32, s32);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void ball_damage_pushed(struct Moby *, void *, s32, s32, s32, s32, f32, f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern s32 thrown_explosive_spawn(void *, void *, void *, f32, f32);
extern void ball_damage_pushed_at_joint(struct Moby *, s32, f32, s32, f32, f32, s32, s32, s32);


#define FRAMES(x) (((x) * 5 + 2) / 6)

#define KILL_003930D0(m)                                                                                          \
    func_L01_00451FE0(m, 0x4FFF, D_L28_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, \
                      0, 3);                                                                                    \
    func_L01_00451FE0(m, 0x4FFF, D_L28_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, \
                      0, 3);                                                                                    \
    func_L01_004443E8(m, 0, 3);                                                                                 \
    func_003C2880(m)

/* Update of a sewer enemy that may wait hidden behind a linked moby: when triggered it breaks
   that moby, comes out along a path, chases its target, lobs projectiles or strikes at close
   range, and goes back home when the target leaves its area. */
void ambush_enemy_update(struct Moby *moby) {
    struct AmbushEnemyVars *pvars = moby->pvar;
    s32 triggered;
    s32 chase_path, broken_prop, linked_prop, exit_path;
    s32 knockback;
    s32 path_done;
    s32 i;
    struct MapPathTable *path;
    f32 start_dist2, anim_frame;

    if (ambush_enemy_check_hit(moby) != 0) {
        moby_remove(moby);
        return;
    }

    /* Sub-state: what the enemy is waiting for (3 hidden behind a linked prop until triggered, 4
       the other kind of hidden ambush, 0 and 1 watching its shape groups, 2 out and able to be
       hit). */
    switch (moby->behavior) {
    case 3:
        triggered = 0;
        if (ambush_enemy_trigger_met(moby, 0) != 0) {
            triggered = 1;
            pvars->post_index = 0;
        } else if (ambush_enemy_trigger_met(moby, 1) != 0) {
            triggered = 1;
            pvars->post_index = 1;
        }
        if (pvars->unk_340 != 0 && point_in_shape_group(&pvars->target_info.position, pvars->shape_group_2F8) != 0) {
            moby_set_state(moby, 1, 0);
        }
        if (pvars->unk_344 != 0 && point_in_shape_group(&pvars->target_info.position, pvars->shape_group_310) != 0) {
            moby_set_state(moby, 1, 0);
        }
        if (triggered) {
            struct MobyClass *class_data;
            ((AmbushEnemyUpdatePvars *)((u8 *)pvars + (pvars->post_index << 2)))->unk_340 = 1;
            class_data = moby->pclass;
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= class_data->mode_flags & 0x1000;
            moby->collision = class_data->collision;
            moby_set_state(moby, 4, 1);
            linked_prop = pvars->post_index ? pvars->moby_index2 : pvars->moby_index;
            if (linked_prop != -1) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 4:
        triggered = 0;
        if (ambush_enemy_trigger_met(moby, 0) != 0) {
            triggered = 1;
            pvars->post_index = 0;
        } else if (ambush_enemy_trigger_met(moby, 1) != 0) {
            triggered = 1;
            pvars->post_index = 1;
        }
        if (triggered) {
            struct MobyClass *class_data = moby->pclass;
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= class_data->mode_flags & 0x1000;
            moby->collision = class_data->collision;
            ((AmbushEnemyUpdatePvars *)((u8 *)pvars + (pvars->post_index << 2)))->unk_340 = 1;
            moby_set_state(moby, 10, 1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
        }
        break;
    case 0:
        if (pvars->target_info.valid == 1) {
            if (ambush_enemy_point_in_wake_area(moby, 0) != 0) {
                pvars->post_index = 0;
                if (pvars->unk_340 == 0) {
                    goto no;
                }
                moby_set_state(moby, 4, 1);
            } else if (ambush_enemy_point_in_wake_area(moby, 1) != 0) {
                pvars->post_index = 1;
                if (pvars->unk_344 != 0) {
                    moby_set_state(moby, 4, 1);
                } else {
                no:
                    moby_set_state(moby, 12, 3);
                }
            }
        }
        break;
    case 1:
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0 && moby->state != 10) {
            moby_set_state(moby, 6, 0);
            pvars->timer = FRAMES(rand_int(0x244, 0x258));
        }
        break;
    case 2:
        knockback = enemy_knockback_update(moby, &pvars->reaction);
        if (moby_state_entered(moby) != 0 && moby->prev_state == 2) {
            broken_prop = pvars->post_index ? pvars->moby_index2 : pvars->moby_index;
            if (broken_prop != -1) {
                u8 *prop = moby_table_base_aquatos_sewers + (broken_prop << 8);
                KILL_003930D0(prop);
                if (pvars->post_index == 0) {
                    pvars->moby_index = -1;
                } else {
                    pvars->moby_index2 = -1;
                }
            }
        }
        if (knockback & 1) {
            vu0_v4 sphere;
            vu0_v4 point;
            vu0_v4 *sphere_ptr;
            enemy_die_drop_crystal(moby);
            death_list_add(moby, 7, 0);
            for (i = 4; i < 8; i++) {
                moby_point_position(moby, i, &point);
                sphere_ptr = &sphere;
                sphere = point;
                sphere.w = 5.0f;
                if (sphere_in_view(sphere_ptr, 0, 255.0f) >= 0) {
                    ambush_enemy_burst_effect(moby, (u8 *)&point);
                }
            }
            if (pvars->moby_index != -1) {
                u8 *prop = moby_table_base_aquatos_sewers + (pvars->moby_index << 8);
                KILL_003930D0(prop);
            }
            if (pvars->moby_index2 != -1) {
                u8 *prop = moby_table_base_aquatos_sewers + (pvars->moby_index2 << 8);
                KILL_003930D0(prop);
            }
            return;
        }
        if (knockback & 2) {
            if (pvars->target_info.valid == 1) {
                moby_set_state(moby, 4, 1);
            } else {
                moby_set_state(moby, 1, 0);
                pvars->timer = FRAMES(rand_int(0x244, 0x258));
            }
        }
        break;
    }

    /* State: 12 hidden, 1 idle, 2 coming out, 4 chase, 6 go home, 7 and 8 wind up and shoot, 9
       strike, 10 drop to the floor. */
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        break;
    case 2:
        exit_path = pvars->post_index ? pvars->unk_308 : pvars->unk_2F0;
        path = map_path_table[exit_path];
        if (moby_state_entered(moby) != 0) {
            if (level_current == 8) {
                help_show_throttled(0xB76, 0x3A98);
            }
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            start_dist2 = dist2_xy(&path->pts[0], &pvars->position);
            if (dist2_xy(&path->pts[path->count - 1], &pvars->position) < start_dist2) {
                moby->position.x = path->pts[path->count - 1].x;
                moby->position.y = path->pts[path->count - 1].y;
            } else {
                moby->position.x = path->pts[0].x;
                moby->position.y = path->pts[0].y;
            }
            moby->rotation.z = fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y);
        }
        if (anim_frame_reached(moby, 20.0f) != 0 && moby->prev_seq == 0) {
            u8 *prop = moby_table_base_aquatos_sewers + ((pvars->post_index ? pvars->moby_index2 : pvars->moby_index) << 8);
            KILL_003930D0(prop);
            if (pvars->post_index == 0) {
                pvars->moby_index = -1;
            } else {
                pvars->moby_index2 = -1;
            }
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 10: {
        f32 floor_height;
        floor_height = raycast_down_height_front(&moby->position, 0x10, 0, 0.5f);
        if (floor_height < 959.0f && pvars->position_z >= 959.0f) {
            floor_height = 959.0f;
        }
        if (floor_height < 959.0f && pvars->position_z >= 959.0f) {
            floor_height = 959.0f;
        }
        moby->position.z -= 0.70000005f;
        if (moby->position.z < floor_height) {
            moby->position.z = floor_height;
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 7);
            }
        }
        break;
    }
    case 4:
        chase_path = pvars->post_index ? pvars->unk_308 : pvars->unk_2F0;
        if (moby_state_entered(moby) != 0) {
            pvars->walker.flags &= ~4;
            pvars->walker.flags &= ~0x10;
            pvars->walker.step_up = 0.7f;
            pvars->walker.step_down = 0.7f;
            moby->mode_flags &= ~0x100;
            pvars->walker.max_slope = 12.566371f;
            pvars->walker.flags |= 3;
            if (chase_path != -1) {
                path = map_path_table[chase_path];
                start_dist2 = dist2_xy(&path->pts[0], &pvars->position);
                if (dist2_xy(&path->pts[path->count - 1], &pvars->position) < start_dist2) {
                    walker_set_path(moby, path, 0, 0);
                } else {
                    walker_set_path(moby, path, path->count - 1, path->count - 1);
                }
            }
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if (chase_path == -1) {
            walker_step_facing_point(moby, &pvars->target_info.position);
            if (vec_distance_xy(&moby->position, &pvars->target_info.position) < ambush_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
            }
        } else {
            path_done = walker_follow_path_by_index(moby, chase_path);
            if (vec_distance_xy(&moby->position, &pvars->target_info.position) < ambush_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
            } else if (path_done != 0 || moby->state_time > 0x32) {
                moby_set_state(moby, 7, -1);
            }
            if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 6.0f) {
                moby_set_state(moby, 7, -1);
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        }
        if (point_in_shape_group(&pvars->target_info.position, pvars->post_index ? pvars->shape_group_310 : pvars->shape_group_2F8) == 0) {
            moby_set_state(moby, 6, -1);
        }
        ball_damage_pushed(moby, &moby->position, 0x10000, 0, 1, 0, D_L28_001DDCC0, 5.0f, 1.0f);
        break;
    case 6:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        walker_step_facing_point(moby, &pvars->position);
        if (vec_distance_xy(&moby->position, &pvars->position) < pvars->walker.stop_distance) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 7:
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 4) {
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
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (moby_state_entered(moby) != 0) {
            pvars->counter = 0;
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
        }
        if (moby_anim_frame_number(moby) > ambush_enemy_shoot_anim_frame && pvars->counter < ambush_enemy_volley_shot_count) {
            vu0_v4 target;
            vu0_v4 muzzle;
            vu0_v4 velocity;
            f32 distance, shot_speed;
            vu0_v4 *target_ptr;
            distance = vec_distance_xy(&moby->position, &pvars->target_info.position);
            target = *(vu0_v4 *)&pvars->target_info.position;
            target_ptr = &target;
            if (pvars->counter != 0) {
                vec_jitter(target_ptr, ambush_enemy_aim_jitter_per_unit * distance);
            }
            shot_speed = ambush_enemy_shot_speed_per_unit * distance;
            moby_point_position(moby, 2, &muzzle);
            vec_sub_ab(&velocity, &target, &muzzle);
            shot_speed = shot_speed * 0.020000001f;
            vec_set_length(&velocity, &velocity, shot_speed);
            velocity.z = ballistic_launch_vz(&muzzle, target_ptr, 0, shot_speed, -(ambush_enemy_shot_gravity * 0.00040000002f));
            thrown_explosive_spawn(&muzzle, &velocity, moby, 5.0f, ambush_enemy_shot_gravity);
            (pvars->counter)++;
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, 8);
        }
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        anim_frame = moby_anim_frame_number(moby);
        if (anim_frame < (f32)ambush_enemy_strike_first_end_frame && (f32)ambush_enemy_strike_first_start_frame < anim_frame) {
            ball_damage_pushed_at_joint(moby, 0, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (anim_frame < (f32)ambush_enemy_strike_second_end_frame && (f32)ambush_enemy_strike_second_start_frame < anim_frame) {
            ball_damage_pushed_at_joint(moby, 1, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    ambush_enemy_tick(moby);
}
/* localdecomp:end func_L28_003930D0 */

/* localdecomp:start func_L28_003941D8 */
extern s32 ambush_enemy_init(void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Per-frame shared enemy handling: initializes on state 0, takes hits and infection, and looks
   for a target. Returns 1 when the moby should be removed (already dead, or death has just been
   handled). */
s32 ambush_enemy_check_hit(struct Moby *moby) {
    struct AmbushEnemyVars *pvars = moby->pvar;
    if (moby->state == 0) {
        if (ambush_enemy_init(moby) != 0) return 1;
    }
    if (pvars->damage.life_state == 2) {
        enemy_die_drop_crystal(moby);
        return 1;
    }
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) enemy_group_alert_same_class(moby);
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
        enemy_die_drop_crystal(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L28_003941D8 */

/* localdecomp:start func_L28_00394320 */
#include "common.h"
__asm__(".extern D_L28_001DEC9C, 4");
__asm__(".extern D_001D545C, 16");
extern struct UidSpentFlagsBlock uid_spent_flags_block_aquatos_sewers_00394320;
extern u8 moby_kill_counts[];
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
/*
 * Sets up the enemy's pvars (reaction block, walker speeds, health) and starting state. If it has
 * been killed before, removes its linked props and returns 1; otherwise remembers its home
 * position and returns 0. `ambush_enemy_init`.
 */
s32 ambush_enemy_init(void *arg) {
    struct Moby *moby = arg;
    struct AmbushEnemyVars *pvars = moby->pvar;
    u8 *prop;
    u16 uid;
    s32 kill_counts;
    pvars->reaction.state = 0xB;
    pvars->reaction.behavior = 2;
    pvars->reaction.light_hit_sequence = 8;
    pvars->reaction.death_sequence = 8;
    pvars->reaction.repel = 0.15000001f;
    pvars->reaction.finish_frame = 0xFF;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->position_z = moby->position.z;
    moby->scale = moby->pclass->scale * 1.25f;
    pvars->walker.radius = 2.6f;
    pvars->walker.clearance = 0.5f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, 0.016f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 0x14;
        pvars->damage.health = 20.0f;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.riftable = 0;
    pvars->damage.suckable = 0;
    pvars->damage.aim_height = 2.0f;
    moby_set_state(moby, 1, 0);
    if (pvars->moby_index != -1 || pvars->moby_index2 != -1) {
        moby_set_state(moby, 0xC, 3);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    }
    if (pvars->unk_330 != 0) {
        moby_set_state(moby, 0xC, 4);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    }
    uid = moby->uid;
    if (uid_spent_flags_block_aquatos_sewers_00394320.spent[(s16)uid] == 0) {
        kill_counts = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
        if ((((uid & 1) ? kill_counts >> 4 : kill_counts) & 7) == 0) goto zero;
    }
    if (pvars->moby_index != -1) {
        prop = moby_table_base_aquatos_sewers;
        prop += pvars->moby_index << 8;
        moby_killed(prop, 0, 3);
        moby_remove(prop);
    }
    if (pvars->moby_index2 != -1) {
        prop = moby_table_base_aquatos_sewers;
        prop += pvars->moby_index2 << 8;
        moby_killed(prop, 0, 3);
        moby_remove(prop);
    }
    return 1;
zero:
    pvars->position = moby->position;
    pvars->unk_340 = 0;
    pvars->unk_344 = 0;
    return 0;
}
/* localdecomp:end func_L28_00394320 */

/* localdecomp:start func_L28_00394618 */
extern struct UidSpentFlagsBlock uid_spent_flags_block_aquatos_sewers;
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
/* Kills the enemy. The first time this moby UID dies it also spawns a crystal (class 0x8C4) at
   it and adds one to the UID's kill count, which stops at 7. */
void enemy_die_drop_crystal(void *self) {
    struct Moby *moby = self;
    struct Moby *crystal;
    s32 uid;
    s32 count_uid;
    s32 kill_count;
    uid = moby->uid;
    if (uid_spent_flags_block_aquatos_sewers.spent[(s16)uid] == 0) {
        kill_count = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
        if (uid & 1)
            kill_count = (kill_count >> 4) & 7;
        else
            kill_count = kill_count & 7;
        if (kill_count == 0) {
            crystal = moby_spawn(0x8C4, 0x80);
            moby_follow_parent(crystal, moby);
            crystal->scale = crystal->pclass->scale * 0.5f;
            count_uid = moby->uid;
            if (count_uid & 1) {
                if (((moby_kill_counts[((s16)count_uid >> 1) + (level_current << 10)] >> 4) & 7) != 7)
                    moby_kill_counts[((s16)count_uid >> 1) + (level_current << 10)] += 0x10;
            } else {
                if ((moby_kill_counts[((s16)count_uid >> 1) + (level_current << 10)] & 7) != 7)
                    moby_kill_counts[((s16)count_uid >> 1) + (level_current << 10)] += 1;
            }
        }
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L28_00394618 */

/* localdecomp:start func_L28_00394768 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(struct Moby *, void *, s32, s32, f32);

/*
 * End-of-frame upkeep: counts down the timers at pvars +0x32C and +0x33C, advances the state frame
 * counter up to 0xFFFF, and updates the joint layer at pvars +0x260.
 */
void ambush_enemy_tick(struct Moby *moby) {
    struct AmbushEnemyVars *pvars = moby->pvar;
    u16 state_frames;

    timer_tick(&pvars->timer);
    timer_tick_short(pvars->unk_33C);
    state_frames = moby->state_time;
    if (state_frames <= 0xFFFEu) {
        moby->state_time = state_frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->layer, 3, 1, 2.5f);
}
/* localdecomp:end func_L28_00394768 */
