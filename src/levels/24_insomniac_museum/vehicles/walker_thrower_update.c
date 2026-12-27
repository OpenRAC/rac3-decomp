#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"
#include "structs/spline.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/render_types.h"
#include "structs/hero.h"
#include "structs/cuboid.h"
#include "structs/enemy.h"

/* declared by functions of L24_003519E8.c, which this file was cut from */
extern s32 coll_hit_moby[];

/* localdecomp:start func_L24_00352060 */
extern s32 frame_counter;
extern u8 *moby_array;
extern Cuboid *cuboids;
extern void *map_path_table[];
extern f32 walker_thrower_chase_speed;
__asm__(".extern D_L24_001DD518, 4");
extern f32 walker_thrower_chase_accel;
__asm__(".extern D_L24_001DD51C, 4");
extern f32 walker_thrower_chase_turn_speed;
__asm__(".extern D_L24_001DD520, 4");
extern f32 walker_thrower_chase_turn_accel;
__asm__(".extern D_L24_001DD524, 4");
extern f32 walker_thrower_patrol_speed;
__asm__(".extern D_L24_001DD528, 4");
extern f32 walker_thrower_patrol_accel;
__asm__(".extern D_L24_001DD52C, 4");
extern f32 walker_thrower_patrol_turn_speed;
__asm__(".extern D_L24_001DD530, 4");
extern f32 walker_thrower_patrol_turn_accel;
__asm__(".extern D_L24_001DD534, 4");
extern f32 walker_thrower_melee_max_angle;
__asm__(".extern D_L24_001DD538, 4");
extern f32 walker_thrower_melee_range;
__asm__(".extern D_L24_001DD53C, 4");
extern f32 walker_thrower_hit_radius;
__asm__(".extern D_L24_001DD540, 4");
extern f32 walker_thrower_melee_push;
__asm__(".extern D_L24_001DD544, 4");
extern f32 walker_thrower_pickup_max_angle;
__asm__(".extern D_L24_001DD550, 4");
extern f32 walker_thrower_pickup_range;
__asm__(".extern D_L24_001DD554, 4");
extern f32 walker_thrower_pickup_max_height;
__asm__(".extern D_L24_001DD558, 4");
extern f32 walker_thrower_throw_speed;
__asm__(".extern D_L24_001DD55C, 4");
extern f32 walker_thrower_throw_gravity;
__asm__(".extern D_L24_001DD560, 4");
extern f32 D_L24_001DD564;
__asm__(".extern D_L24_001DD564, 4");
extern f32 D_L24_001DD568;
__asm__(".extern D_L24_001DD568, 4");
extern struct DamageRecord *moby_damage_record(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern f32 vec_length_xy(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_remove(void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 approach_float(void *, f32, f32);
extern void approach_eased(void *, f32, void *, f32, f32, f32);
extern s32 collision_hit_material();
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern void death_list_add(void *, s32, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern f32 height_above_ground(void *, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 nav_goal_update(void *, void *, s32, s32);
extern void nav_goal_set_moby(void *, void *, void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step_weaving(void *, void *, f32);
extern void walker_step_in_place(void *);
extern s32 walker_step_in_place_yaw(void *, f32);
extern s32 walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path(void *, void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void particle_spawn_falling(void *, void *, s32, s32);
extern void particle_spawn_ripple(void *, void *, s32, f32, f32);
extern void moby_killed_default(void *);
extern void thrown_object_spawn(void *, void *, void *, void *, s32, f32, f32);
extern s32 walker_thrower_pre_update(void);
extern void walker_thrower_post_update(void *);
extern s32 walker_find_throwable();
extern s32 walker_check_ledge(void *);
#include "vu0.h"
/*
 * Per-frame behavior update of a walking creature that follows paths, leaps between cuboids, picks
 * up and throws nearby objects and attacks its target. The mode byte picks when to change
 * behavior, and the state byte picks the animation and movement to run.
 */
void walker_thrower_update(struct Moby *moby) {
    WalkerThrowerUpdateView start_pos;
    WalkerThrowerUpdateView point;
    WalkerThrowerUpdateView offset;
    u8 *water_z;
    WalkerThrowerUpdateView sp30;
    WalkerThrowerUpdateView sp40;
    s32 var_4;
    s32 var_5;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_4;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 var_5_9;
    s32 var_f13;
    s32 var_f14;
    s32 var_f15;
    struct DamageRecord *temp_4_8;
    f32 temp_4_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 start_distance;
    f32 speed;
    f32 angle;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f12;
    f32 var_f20;
    s32 *path;
    s32 variant;
    s32 temp_2_7;
    s32 path_index;
    s32 ripples_left;
    s32 drops_left;
    s32 var_2;
    s32 var_2_2;
    s32 var_2_3;
    s32 var_condition_bit;
    u16 mode_bits;
    u16 jump_mode_bits;
    u32 var_3;
    u8 temp_3;
    u8 temp_3_2;
    u8 temp_3_5;
    u8 state;
    u8 behavior;
    u8 temp_3_8;
    u8 temp_4;
    void *temp_16;
    void *goal;
    void *hero_data;
    void *temp_16_4;
    void *temp_16_5;
    void *landing_cuboid;
    void *jump_cuboid;
    void *temp_16_8;
    void *temp_18_2;
    NinjabotPvarsRecord *pvars;
    void *temp_2;
    struct Moby *ratchet;
    void *temp_2_3;
    void *temp_2_4;
    void *temp_2_5;
    struct Moby *temp_2_6;
    void *temp_4_4;
    struct Moby *temp_4_5;
    struct MobyClass *moby_class;
    struct MobyClass *jump_class;
    void *temp_5;
    void *follow_target;
    void *temp_5_3;
    void *temp_5_4;
    void *temp_5_5;
    void *temp_5_6;
    void *temp_6;
    void *var_5_8;

    /* pvars +0x2DC is the object being carried, +0x2E0 the one picked as the next to fetch,
       +0x230 the target. */
    pvars = moby->pvar;
    if (walker_thrower_pre_update() != 0) {
        return;
    }
    start_pos.q = *(vu0_q *)&moby->position;
    /* Timer values written as (ticks * 5 + 2) / 6 are converted from 60 Hz to 50 Hz ticks. */
    switch (moby->behavior) {
    case 0:
        if ((moby_substate_entered(moby) != 0) && (pvars->react_delay == 0)) {
            pvars->react_delay = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        if ((pvars->target_valid == 1) && (timer_tick_short(&pvars->react_delay) != 0)) {
            pvars->walker.turn_limit = 0.06981317f;
            moby_set_state(moby, 0xD, 2);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            if (pvars->map_path_index != 0) {
                moby_set_state(moby, 0x14, 2);
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
                if (pvars->map_path_index == 2) {
                    moby_set_state(moby, 0x15, -1);
                }
            }
            if (pvars->cuboid_index != -1) {
                moby_set_state(moby, 8, -1);
                if (moby->cur_seq != 7) {
                    moby_anim_blend(moby, 7, 0, 5);
                }
            }
        } else if ((pvars->alerted != 0) && (timer_tick_short(&pvars->react_delay) != 0) && (pvars->map_path_index == 0)) {
            moby->behavior = 1;
            moby->pending_flags &= 0xFD;
            pvars->alerted = 0;
            if (pvars->give_up_timer < 0xFA) {
                pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->target_valid == 1) {
            pvars->walker.turn_limit = 0.06981317f;
            moby_set_state(moby, 0xD, 2);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        break;
    case 2:
        if ((pvars->target_valid != 1) && (moby->state != 0x14) && (moby->state != 0xE) && (moby->state != 0x10)) {
            if (moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, 8);
            }
            moby_set_state(moby, 9, 1);
            pvars->last_target_position = *(vu0_q *)&pvars->unk_220;
            pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        {
            s32 r;
            pvars->reaction.checks_ground = 1;
            r = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
            if (r & 1) {
                moby_killed_default(moby);
                death_list_add(moby, 0, 0);
                return;
            }
            if (r & 2) {
                if (pvars->target_valid == 1) {
                    if (walker_find_throwable(moby) != 0) {
                        moby_set_state(moby, 0xD, 2);
                        if (moby->cur_seq != 6) {
                            moby_anim_blend(moby, 6, 0, 8);
                        }
                    } else {
                        moby_set_state(moby, 0xC, 2);
                        if (moby->cur_seq != 7) {
                            moby_anim_blend(moby, 7, 0, 8);
                        }
                    }
                } else {
                    if (moby->cur_seq != 7) {
                        moby_anim_blend(moby, 7, 0, 8);
                    }
                    moby_set_state(moby, 9, 1);
                    pvars->last_target_position = *(vu0_q *)&pvars->unk_220;
                    pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 4:
        moby->position.z -= 0.24000001f;
        break;
    }
                switch (moby->state) {                    /* switch 2 */
                case 1:
                case 26:
                    break;
                case 2:                             /* switch 2 */
                    pvars->walker.turn_limit = 0.61086524f;
                    walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                    if (walker_follow_path(moby, map_path_table[pvars->path_index]) != 0) {
                        moby_set_state(moby, 4, -1);
                        if (moby->cur_seq != 2) {
                            moby_anim_blend(moby, 2, 0, 0x11);
                        }
                    }
                    break;
                case 4:                             /* switch 2 */
                    if (moby->anim_flags & 2) {
                        path_index = pvars->path_index;
                        if (path_index != -1) {
                            temp_16 = &moby->position;
                            path = map_path_table[path_index];
                            start_distance = vec_distance_xy(temp_16, ((SplinePath *) path)->points);
                            if (vec_distance_xy(temp_16, (u8 *)path + (*path * 0x10)) < start_distance) {
                                walker_set_path(moby, map_path_table[pvars->path_index], 0, *path - 1);
                            } else {
                                walker_set_path(moby, map_path_table[pvars->path_index], *path - 1, 0);
                            }
                            moby_set_state(moby, 2, -1);
                            if (moby->cur_seq != 4) {
                                moby_anim_blend(moby, 4, 0, 0x11);
                            }
                        } else {
                            moby_set_state(moby, 6, -1);
                            if (moby->cur_seq != 4) {
                                moby_anim_blend(moby, 4, 0, 0x11);
                            }
                        }
                    }
                    walker_step_in_place_yaw(moby, moby->rotation.z);
                    break;
                case 6:                             /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                        vec_random_direction_length(&point, 4.0f, 6.0f);
                        vec_add_ab(pvars->pad_300, &point, &moby->position);
                    }
                    goal = pvars->pad_300;
                    walker_step_facing_point(moby, goal);
                    if (vec_distance_xy(&moby->position, goal) < 2.0f) {
                        moby_set_state(moby, 4, -1);
                        if (moby->cur_seq != 2) {
                            moby_anim_blend(moby, 2, 0, 0x11);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                    }
                    walker_step_facing_point(moby, (&pvars->last_target_position));
                    if (walker_check_ledge(moby) == 1) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->cur_seq != 3) {
                            moby_anim_blend(moby, 3, 0, 0xC);
                        }
                    }
                    if ((vec_distance_xy(&moby->position, (&pvars->last_target_position)) < 6.0f) || (pvars->timer >= 0xD)) {
                        moby_set_state(moby, 0xA, -1);
                        if (moby->cur_seq != 0xB) {
                            moby_anim_blend(moby, 0xB, 0, 7);
                        }
                    }
                    break;
                case 10:                             /* switch 2 */
                    if (moby->anim_flags & 2) {
                        moby_set_state(moby, 4, -1);
                        if (moby->cur_seq != 1) {
                            moby_anim_blend(moby, 1, 0, 7);
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                    }
                    hero_data = (u8 *)&cuboids[pvars->cuboid_index];
                    temp_18_2 = hero_data + 0x30;
                    if (vec_distance_xy((&moby->position), temp_18_2) < 0.5f) {
                        walker_turn_towards(moby, ((struct Hero *)hero_data)->unk_78);
                    } else {
                        walker_step_facing_point(moby, temp_18_2);
                    }
                    if ((vec_distance_xy((&moby->position), hero_data + 0x30) < 0.5f) && (angle_between(moby->rotation.z, ((struct Hero *)hero_data)->unk_78) < 0.17453292f)) {
                        if (moby->cur_seq != 3) {
                            moby_anim_blend(moby, 3, 0, 8);
                        }
                        moby_set_state(moby, 0x18, -1);
                    }
                    break;
                case 12:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        if (moby->cur_seq == 7) {
                            walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                        } else {
                            walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                        }
                        nav_goal_set_moby(moby, pvars->target_moby, (&pvars->nav_goal.waypoint.x));
                        pvars->weave_angle = (f32) (rand_range_signed(D_L24_001DD564, D_L24_001DD568) * 0.017453292f);
                    }
                    if (walker_check_ledge(moby) == 1) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->cur_seq != 3) {
                            moby_anim_blend(moby, 3, 0, 0xC);
                        }
                    }
                    if ((pvars->timer >= 3) && (walker_check_ledge(moby) == 1)) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->cur_seq != 3) {
                            moby_anim_blend(moby, 3, 0, 4);
                        }
                    }
                    follow_target = pvars->target_moby;
                    if (follow_target != pvars->nav_goal.goal_moby) {
                        nav_goal_set_moby(moby, follow_target, (&pvars->nav_goal.waypoint.x));
                    }
                    nav_goal_update(moby, (&pvars->nav_goal.waypoint.x), 0, 0);
                    walker_step_weaving(moby, (&pvars->nav_goal.waypoint.x), pvars->weave_angle);
                    if ((vec_distance_xy(&moby->position, &pvars->unk_220) < walker_thrower_melee_range) && (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) < (walker_thrower_melee_max_angle * 0.017453292f))) {
                        if (rand_below(2) != 0) {
                            if (moby->cur_seq != 0xF) {
                                moby_anim_blend(moby, 0xF, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        } else {
                            if (moby->cur_seq != 0x10) {
                                moby_anim_blend(moby, 0x10, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    if (((u32) (moby->prev_seq - 8) < 2U) && (pvars->held_moby == 0) && (moby_anim_frame_number(moby) > 9.0f) && (moby_point_position(moby, 0, &point), (coll_sphere_push(&point, 1, moby, walker_thrower_hit_radius) != 0))) {
                        struct Hero *e = (struct Hero *) coll_hit_moby[0];
                        if ((e != 0) && (e == pvars->pickup_moby)) {
                            pvars->held_moby = e;
                            *(s32 *)&e->rot.z = 0;
                            temp_4_5 = pvars->pickup_moby;
                            if (temp_4_5->oclass == 0x1663) {
                                temp_4_5->class_byte = 1;
                            }
                        }
                    }
                    if (pvars->pickup_moby != 0) {
                        walker_step_in_place_yaw(moby, fast_atan2(*(f32 *)&((struct Hero *)(pvars->pickup_moby))->unk_10 - moby->position.x, ((struct Moby *)(pvars->pickup_moby))->position.y - moby->position.y));
                    } else {
                        walker_step_in_place(moby);
                    }
                    if (anim_frame_reached(moby, 18.0f) != 0) {
                        if (pvars->held_moby != 0) {
                            moby_set_state(moby, 0x10, -1);
                            if (moby->cur_seq != 0xA) {
                                moby_anim_blend(moby, 0xA, 0, ((s32) rand_range(6.0f, 10.0f) * 5 + 2) / 6);
                            }
                        } else if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (vec_distance_xy(&moby->position, pvars->pickup_moby + 0x10) < 6.0f) {
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->cur_seq != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                        }
                    }
                    temp_2 = pvars->pickup_moby;
                    if ((temp_2 == 0) || (temp_3 = *(u8 *)&((struct Hero *)temp_2)->unk_20, (temp_3 == 0xFE)) || (temp_3 == 0xFD)) {
                        if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (vec_distance_xy(&moby->position, pvars->pickup_moby + 0x10) < 6.0f) {
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->cur_seq != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                        } else {
                            moby_set_state(moby, 0xC, -1);
                            if ((pvars->damage.infected == 0) && (vec_distance_xy(&moby->position, pvars->target_moby + 0x10) < 6.0f)) {
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->cur_seq != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                        }
                        if (pvars->unk_33C != 0) {
                            moby_set_state(moby, 0xB, -1);
                            if (moby->cur_seq != 4) {
                                moby_anim_blend(moby, 4, 0, 0xC);
                            }
                            pvars->unk_33C = 0;
                        }
                    }
                    if (pvars->unk_2F0 != 0) {
                        moby_set_state(moby, 0xC, -1);
                        if ((pvars->damage.infected == 0) && (vec_distance_xy(&moby->position, pvars->target_moby + 0x10) < 6.0f)) {
                            if (moby->cur_seq != 4) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else if (moby->cur_seq != 7) {
                            moby_anim_blend(moby, 7, 0, 8);
                        }
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (walker_target_line_clear(((u8 *)moby)) != 0) {
                        if (moby->cur_seq != 0xA) {
                            moby_anim_blend(moby, 0xA, 0, ((s32) rand_range(6.0f, 10.0f) * 5 + 2) / 6);
                        }
                        moby_set_state(moby, 0x10, -1);
                    } else {
                        moby_set_state(moby, 0x11, -1);
                        if (moby->cur_seq != 5) {
                            moby_anim_blend(moby, 5, 0, 5);
                        }
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                    }
                    walker_step_weaving(moby, &pvars->unk_220, 0.43633232f);
                    if (walker_target_line_clear(((u8 *)moby)) != 0) {
                        if (moby->cur_seq != 0xA) {
                            moby_anim_blend(moby, 0xA, 0, ((s32) rand_range(6.0f, 10.0f) * 5 + 2) / 6);
                        }
                        moby_set_state(moby, 0x10, -1);
                    }
                    break;
                case 16:                            /* switch 2 */
                    ratchet = pvars->target_moby;
                    walker_turn_towards(moby, fast_atan2(ratchet->position.x - moby->position.x, ratchet->position.y - moby->position.y));
                    if ((moby->prev_seq == 0xA) && (anim_frame_reached(moby, 16.5f) != 0)) {
                        vec_sub_ab(&point, &pvars->unk_220, &((struct Moby *)pvars->held_moby)->position);
                        vec_set_length(&point, &point, walker_thrower_throw_speed * 0.020000001f);
                        point.f[2] = ballistic_launch_vz(pvars->held_moby + 0x10, &pvars->unk_220, 0, walker_thrower_throw_speed * 0.020000001f, -(walker_thrower_throw_gravity * 0.00040000002f));
                        temp_6 = pvars->held_moby;
                        thrown_object_spawn(moby, &point, temp_6 + 0x10, temp_6 + 0xF0, ((struct Moby *)(pvars->pickup_moby))->oclass, walker_thrower_throw_gravity * 0.00040000002f, (f32) pvars->damage.damage2);
                        moby_remove(pvars->held_moby);
                        pvars->held_moby = 0;
                    }
                    if (moby->anim_flags & 2) {
                        if (rand_below(2) != 0) {
                            if (moby->cur_seq != 0xB) {
                                moby_anim_blend(moby, 0xB, 0, 8);
                            }
                            moby_set_state(moby, 0x13, -1);
                            break;
                        }
                        if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (moby->cur_seq != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                            if ((vec_distance_xy(&moby->position, pvars->pickup_moby + 0x10) < 6.0f) && (moby->cur_seq != 4)) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else {
                            moby_set_state(moby, 0xC, -1);
                            if ((pvars->damage.infected == 0) && (vec_distance_xy(&moby->position, pvars->target_moby + 0x10) < 6.0f)) {
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->cur_seq != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                            if (pvars->unk_33C != 0) {
                                moby_set_state(moby, 0xB, -1);
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 0xC);
                                }
                                pvars->unk_33C = 0;
                            }
                        }
                    }
                    break;
                case 19:                            /* switch 2 */
                    if (moby->anim_flags & 2) {
                        if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (moby->cur_seq != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                            if ((vec_distance_xy(&moby->position, pvars->pickup_moby + 0x10) < 6.0f) && (moby->cur_seq != 4)) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else {
                            moby_set_state(moby, 0xC, -1);
                            if ((pvars->damage.infected == 0) && (vec_distance_xy(&moby->position, pvars->target_moby + 0x10) < 6.0f)) {
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->cur_seq != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                            if (pvars->unk_33C != 0) {
                                moby_set_state(moby, 0xB, -1);
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 0xC);
                                }
                                pvars->unk_33C = 0;
                            }
                        }
                    }
                    break;
                case 13:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        if (moby->cur_seq == 7) {
                            walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                        } else {
                            walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                        }
                        if (pvars->pickup_moby != 0) {
                            nav_goal_set_moby(moby, pvars->pickup_moby, &pvars->nav_goal.waypoint.x);
                        }
                    }
                    if (pvars->unk_2F0 != 0) {
                        moby_set_state(moby, 0xC, -1);
                        if ((pvars->damage.infected == 0) && (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) < 6.0f)) {
                            if (moby->cur_seq != 4) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else if (moby->cur_seq != 7) {
                            moby_anim_blend(moby, 7, 0, 8);
                        }
                    } else {
                        struct Moby *t = pvars->pickup_moby;
                        if ((t == 0) || (t->state == 0xFE) || (t->state == 0xFD)) {
                            if (walker_find_throwable(moby) != 0) {
                                moby_set_state(moby, 0xD, -1);
                                if (moby->cur_seq != 6) {
                                    moby_anim_blend(moby, 6, 0, 8);
                                }
                                if ((vec_distance_xy(&moby->position, &((struct Moby *)pvars->pickup_moby)->position) < 6.0f) && (moby->cur_seq != 4)) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else {
                                moby_set_state(moby, 0xC, -1);
                                if ((pvars->damage.infected == 0) && (vec_distance_xy(&moby->position, &((struct Moby *)pvars->target_moby)->position) < 6.0f)) {
                                    if (moby->cur_seq != 4) {
                                        moby_anim_blend(moby, 4, 0, 8);
                                    }
                                } else if (moby->cur_seq != 7) {
                                    moby_anim_blend(moby, 7, 0, 8);
                                }
                                if (pvars->unk_33C != 0) {
                                    moby_set_state(moby, 0xB, -1);
                                    if (moby->cur_seq != 4) {
                                        moby_anim_blend(moby, 4, 0, 0xC);
                                    }
                                    pvars->unk_33C = 0;
                                }
                            }
                        } else {
                            if (t != pvars->nav_goal.goal_moby) {
                                nav_goal_set_moby(moby, t, &pvars->nav_goal.waypoint.x);
                            }
                            nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
                            walker_step_facing_point(moby, &pvars->nav_goal.waypoint.x);
                            if (((struct Moby *)pvars->pickup_moby)->oclass == 0x1663) {
                                if ((vec_distance_xy(&moby->position, &((struct Moby *)pvars->pickup_moby)->position) < walker_thrower_pickup_range) && (angle_between(moby->rotation.z, fast_atan2(*(f32 *)&((struct Hero *)pvars->pickup_moby)->unk_10 - moby->position.x, ((struct Moby *)pvars->pickup_moby)->position.y - moby->position.y)) < (walker_thrower_pickup_max_angle * 0.017453292f))) {
                                    if (fabs_asm(moby->position.z - ((struct Moby *)pvars->pickup_moby)->position.z) < walker_thrower_pickup_max_height) {
                                        if (moby->cur_seq != 8) {
                                            moby_anim_blend(moby, 8, 0, 8);
                                        }
                                        moby_set_state(moby, 0xE, -1);
                                    } else {
                                        if (moby->cur_seq != 9) {
                                            moby_anim_blend(moby, 9, 0, 8);
                                        }
                                        moby_set_state(moby, 0xE, -1);
                                    }
                                }
                            } else if ((vec_distance_xy(&moby->position, &((struct Moby *)pvars->pickup_moby)->position) < walker_thrower_pickup_range) && (angle_between(moby->rotation.z, fast_atan2(*(f32 *)&((struct Hero *)pvars->pickup_moby)->unk_10 - moby->position.x, ((struct Moby *)pvars->pickup_moby)->position.y - moby->position.y)) < (walker_thrower_pickup_max_angle * 0.017453292f))) {
                                if ((fabs_asm(moby->position.z - ((struct Moby *)pvars->pickup_moby)->position.z) < walker_thrower_pickup_max_height) || (((struct Moby *)pvars->pickup_moby)->oclass == 0x1663)) {
                                    if (moby->cur_seq != 8) {
                                        moby_anim_blend(moby, 8, 0, 8);
                                    }
                                    moby_set_state(moby, 0xE, -1);
                                } else {
                                    if (moby->cur_seq != 9) {
                                        moby_anim_blend(moby, 9, 0, 8);
                                    }
                                    moby_set_state(moby, 0xE, -1);
                                }
                            } else if (*(u8 *)&frame_counter == (u8)((s32)moby >> 8)) {
                                moby_set_triggered(pvars->pickup_moby, 0);
                                walker_find_throwable(moby);
                            }
                            if (walker_check_ledge(moby) == 1) {
                                moby_set_state(moby, 0x18, -1);
                                if (moby->cur_seq != 3) {
                                    moby_anim_blend(moby, 3, 0, 0xC);
                                }
                            }
                        }
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_2_6 = pvars->target_moby;
                    walker_step_in_place_yaw(moby, fast_atan2(temp_2_6->position.x - moby->position.x, temp_2_6->position.y - moby->position.y));
                    if (moby->anim_flags & 2) {
                        if ((vec_distance_xy((&moby->position), &pvars->unk_220) > walker_thrower_melee_range) || (angle_between(moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y)) > (walker_thrower_melee_max_angle * 0.017453292f))) {
                            if ((pvars->damage.infected == 0) && (vec_distance_xy((&moby->position), pvars->target_moby + 0x10) < 6.0f)) {
                                if (moby->cur_seq != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->cur_seq != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                            moby_set_state(moby, 0xC, -1);
                        } else if (rand_below(2) != 0) {
                            if (moby->cur_seq != 0xF) {
                                moby_anim_blend(moby, 0xF, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        } else {
                            if (moby->cur_seq != 0x10) {
                                moby_anim_blend(moby, 0x10, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        }
                    }
                    if ((moby_anim_frame_number(moby) > 10.0f) && (moby->prev_seq == 0xF)) {
                        ball_damage_pushed_at_joint(moby, 0, walker_thrower_hit_radius, (pvars->damage.infected != 0) ? 0x08010001 : 0x08000001, (f32) pvars->damage.damage, walker_thrower_melee_push, 0, 1, 0);
                    } else if ((moby_anim_frame_number(moby) > 10.0f) && (moby->prev_seq == 0x10)) {
                        ball_damage_pushed_at_joint(moby, 1, walker_thrower_hit_radius, (pvars->damage.infected != 0) ? 0x08010001 : 0x08000001, (f32) pvars->damage.damage, walker_thrower_melee_push, 0, 1, 0);
                    }
                    break;
                case 24:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        point.f[0] = fast_cos(moby->rotation.z) * 7.5f;
                        temp_f0 = fast_sin(moby->rotation.z) * 7.5f;
                        point.f[2] = 0.0f;
                        point.f[1] = temp_f0;
                        vec_add_ab(&point, &moby->position, &point);
                        pvars->landing_z = raycast_down_height_front(&point, 0, 0, 0.5f);
                        pvars->takeoff_z = (f32) moby->position.z;
                    }
                    if (moby->prev_seq == 3) {
                        f32 t;
                        moby->anim_speed = 1.0f;
                        t = moby_anim_frame_number(moby);
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length(&sp30, moby->matrix, 0.3409091f);
                            vec_add_ba(&point, &moby->position, &sp30);
                        }
                        if ((t > 11.0f) && (t < 17.0f)) {
                            approach_eased(&point.f[2], pvars->landing_z + 1.5f, &pvars->z_speed2, 0.016666668f, 0.11904763f, 0.25f);
                        }
                        if (t == 17.0f) {
                            pvars->z_speed2 = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            if (fabs_asm(pvars->landing_z - pvars->takeoff_z) > 6.0f) {
                                moby->anim_speed = 0.35f;
                            } else {
                                moby->anim_speed = 0.8f;
                            }
                            approach_eased(&point.f[2], pvars->landing_z, &pvars->z_speed2, 0.021428572f, 0.15f, 0.3f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, &moby->position);
                            walker_move_by(moby, &offset);
                        }
                        if (moby->anim_flags & 2) {
                            pvars->walker.turn_limit = 0.06981317f;
                            moby_set_state(moby, 0xD, 2);
                            if (moby->cur_seq != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                        }
                    }
                    break;
                case 20:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        moby_class = *(void **)&moby->pclass;
                        mode_bits = moby->mode_flags & 0xFFBE;
                        moby->mode_flags = mode_bits;
                        moby->mode_flags = (u16) (mode_bits | (moby_class->mode_flags & 0x1000));
                        moby->collision = (s32) moby_class->collision;
                    }
                    if (moby->prev_seq == 3) {
                        f32 t = moby_anim_frame_number(moby);
                        landing_cuboid = (u8 *)&cuboids[(t < 17.0f) ? pvars->unk_324 : pvars->unk_328];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length(&sp30, moby->matrix, 0.18181819f);
                            vec_add_ba(&point, &moby->position, &sp30);
                        } else {
                            moby->anim_speed = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t < 17.0f) {
                                moby->anim_speed = 0.5f;
                                approach_eased(&point.f[2], ((struct Hero *)landing_cuboid)->unk_38 + 1.5f, &pvars->z_speed2, 0.25f, 0.03125f, 0.375f);
                            }
                        }
                        if (t == 17.0f) {
                            pvars->z_speed2 = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            approach_float(&moby->anim_speed, 0.75f, 0.2f);
                            approach_eased(&point.f[2], ((struct Hero *)landing_cuboid)->unk_38, &pvars->z_speed2, 0.3f, 0.3f, 0.48000002f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, &moby->position);
                            walker_move_by(moby, &offset);
                        }
                        if (anim_frame_reached(moby, 31.0f) != 0) {
                            moby->anim_speed = 1.0f;
                            pvars->walker.turn_limit = 0.06981317f;
                            if (moby->cur_seq != 8) {
                                moby_anim_blend(moby, 8, 0, 8);
                            }
                            moby_set_state(moby, 0xE, 2);
                            pvars->reaction.checks_ground = 1;
                        }
                    }
                    break;
                case 11:                            /* switch 2 */
                    point.f[0] = 443.82f;
                    point.f[2] = 21.11f;
                    point.f[1] = 137.81f;
                    walker_turn_towards(moby, fast_atan2(443.82f - moby->position.x, 137.81f - moby->position.y));
                    if (angle_between(moby->rotation.z, fast_atan2(point.f[0] - moby->position.x, point.f[1] - moby->position.y)) < 0.10471976f) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->cur_seq != 3) {
                            moby_anim_blend(moby, 3, 0, 0xC);
                        }
                        pvars->unk_33C = 0;
                    }
                    break;
                case 21:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        jump_class = *(void **)&moby->pclass;
                        jump_mode_bits = moby->mode_flags & 0xFFBE;
                        moby->mode_flags = jump_mode_bits;
                        moby->mode_flags = (u16) (jump_mode_bits | (jump_class->mode_flags & 0x1000));
                        moby->collision = (s32) jump_class->collision;
                    }
                    if (moby->prev_seq == 3) {
                        f32 t = moby_anim_frame_number(moby);
                        jump_cuboid = (u8 *)&cuboids[(t < 17.0f) ? pvars->unk_324 : pvars->unk_328];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length(&sp30, moby->matrix, 0.18181819f);
                            vec_add_ba(&point, &moby->position, &sp30);
                        } else {
                            moby->anim_speed = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t <= 17.0f) {
                                moby->anim_speed = 0.75f;
                                approach_eased(&point.f[2], ((struct Hero *)jump_cuboid)->unk_38 + 1.5f, &pvars->z_speed2, 0.25f, 0.013888889f, 0.275f);
                            }
                        }
                        if (t == 17.0f) {
                            pvars->z_speed2 = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            approach_float(&moby->anim_speed, 1.0f, 0.075f);
                            approach_eased(&point.f[2], ((struct Hero *)jump_cuboid)->unk_38, &pvars->z_speed2, 0.060000002f, 0.90000004f, 0.96000004f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, &moby->position);
                            walker_move_by(moby, &offset);
                        }
                        if (anim_frame_reached(moby, 31.0f) != 0) {
                            moby->anim_speed = 1.0f;
                            pvars->walker.turn_limit = 0.06981317f;
                            if (moby->cur_seq != 8) {
                                moby_anim_blend(moby, 8, 0, 8);
                            }
                            moby_set_state(moby, 0xE, 2);
                            pvars->reaction.checks_ground = 1;
                        }
                    }
                    break;
                case 7:                             /* switch 2 */
                    if (((s32) frame_counter >= 3) && ((temp_16_8 = moby_array + (pvars->watched_moby_index << 8), temp_4_8 = moby_damage_record(temp_16_8), (temp_16_8 == 0)) || (temp_3_5 = *(u8 *)&((struct Hero *)temp_16_8)->unk_20, (temp_3_5 == 0xFE)) || (temp_3_5 == 0xFD) || (temp_4_8->health <= 0.0f)) && (pvars->target_valid == 1)) {
                        moby_set_state(moby, 0x14, 2);
                        if (moby->cur_seq != 3) {
                            moby_anim_blend(moby, 3, 0, 8);
                        }
                    }
                    break;
                }
            vec_sub_ba(&point, &moby->position, &start_pos);
            if ((vec_length_xy(&point) < 0.060000002f) && ((state = moby->state, (state == 0xC)) || (state == 9) || (state == 0xD))) {
                pvars->timer = (s32) (pvars->timer + 1);
            } else {
                timer_tick(&pvars->timer);
            }
            if (((u32) (moby->state - 0x14) >= 2U) && (height_above_ground(&moby->position, 0, 0) < 0.1f)) {
                behavior = moby->behavior;
                if (behavior != 4) {
                if ((behavior != 3) && ((collision_hit_material() == 0) || (collision_hit_material() == 1))) {
                    moby_set_state(moby, 0x17, 4);
                    if (moby->cur_seq != 0xE) {
                        moby_anim_blend(moby, 0xE, 6, 5);
                    }
                    water_z = &moby->position.z;
                    offset.q = *(vu0_q *)&moby->position;
                    fx_ring_spawn_level(&offset, 3, 3.25f, 1.025f);
                    for (ripples_left = 2; ripples_left >= 0; ripples_left--) {
                        sp30.f[0] = moby->position.x + rand_range(-0.3f, 0.3f);
                        temp_f1 = moby->position.y + rand_range(-0.3f, 0.3f);
                        sp30.f[2] = moby->position.z;
                        sp30.f[1] = temp_f1;
                        particle_spawn_ripple(&sp30, water_z, -1, rand_range(0.5f, 0.75f), 5250.0f);
                    }
                    drops_left = 0xF;
                    do {
                        drops_left -= 1;
                        angle = rand_angle();
                        speed = rand_range(0, 0.060000002f);
                        sp30.f[0] = fast_cos(angle) * speed;
                        sp30.f[1] = fast_sin(angle) * speed;
                        sp30.f[2] = rand_range(0.060000002f, 0.16000001f);
                        sp40.f[0] = moby->position.x + (sp30.f[0] * 8.0f);
                        sp40.f[1] = moby->position.y + (sp30.f[0] * 8.0f);
                        sp40.f[2] = moby->position.z - rand_range(0, 0.2f);
                        variant = rand_below(2);
                        particle_spawn_falling(&sp40, &sp30, variant, rand_int(0x5A, 0x78));
                    } while (drops_left >= 0);
                }
                }
            }
            walker_thrower_post_update(moby);
}
/* localdecomp:end func_L24_00352060 */
