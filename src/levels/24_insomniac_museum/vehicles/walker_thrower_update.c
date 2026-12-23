#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"

/* declared by functions of L24_003519E8.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern s32 coll_hit_moby[];

/* localdecomp:start func_L24_00352060 */
typedef union Mo_t_00352060 { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; long d[0x20]; u128_t q[0x10]; } WalkerThrowerMobyUnion;
typedef union Pv_t_00352060 { u8 b[0x1000]; s8 c[0x1000]; s16 h[0x800]; u16 uh[0x800]; s32 i[0x400]; u32 u[0x400]; f32 f[0x400]; void *p[0x400]; long d[0x200]; u128_t q[0x100]; } WalkerThrowerPvarsUnion;
typedef union G_t_00352060 { u8 b[0x4000]; s8 c[0x4000]; s16 h[0x2000]; u16 uh[0x2000]; s32 i[0x1000]; u32 u[0x1000]; f32 f[0x1000]; void *p[0x1000]; long d[0x800]; u128_t q[0x400]; } G_00352060;
typedef union { f32 f[4]; s32 i[4]; s8 c[16]; u8 b[16]; s16 h[8]; u16 uh[8]; u128_t q; } __attribute__((aligned(16))) U16_00352060;
extern s32 frame_counter;
extern u8 *moby_array;
typedef struct { u8 pad0[0x80]; } MuseumCuboid;
extern MuseumCuboid *cuboids;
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
extern f32 *moby_damage_record(void *);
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
/* Per-frame behavior update of a walking creature that follows paths, leaps between cuboids,
   picks up and throws nearby objects and attacks its target. The mode byte (+0x95) picks when to
   change behavior, and the state byte (+0x20) picks the animation and movement to run. */
void walker_thrower_update(WalkerThrowerMobyUnion *moby) {
    U16_00352060 start_pos;
    U16_00352060 point;
    U16_00352060 offset;
    u8 *water_z;
    U16_00352060 sp30;
    U16_00352060 sp40;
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
    f32 *temp_4_8;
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
    u8 temp_3_6;
    u8 temp_3_7;
    u8 temp_3_8;
    u8 temp_4;
    void *temp_16;
    void *goal;
    void *temp_16_3;
    void *temp_16_4;
    void *temp_16_5;
    void *landing_cuboid;
    void *jump_cuboid;
    void *temp_16_8;
    void *temp_18_2;
    WalkerThrowerPvarsUnion *pvars;
    void *temp_2;
    void *temp_2_2;
    void *temp_2_3;
    void *temp_2_4;
    void *temp_2_5;
    void *temp_2_6;
    void *temp_4_4;
    void *temp_4_5;
    void *moby_class;
    void *jump_class;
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
    pvars = moby->p[0x68/4];
    if (walker_thrower_pre_update() != 0) {
        return;
    }
    start_pos.q = moby->q[0x10/16];
    /* Timer values written as (ticks * 5 + 2) / 6 are converted from 60 Hz to 50 Hz ticks. */
    switch (moby->b[0x95]) {
    case 0:
        if ((moby_substate_entered(moby) != 0) && (pvars->h[0x2D6/2] == 0)) {
            pvars->h[0x2D6/2] = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        if ((pvars->h[0x234/2] == 1) && (timer_tick_short(pvars->b + 0x2D6) != 0)) {
            pvars->f[0xA0/4] = 0.06981317f;
            moby_set_state(moby, 0xD, 2);
            if (moby->b[0x43] != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            if (pvars->i[0x2E4/4] != 0) {
                moby_set_state(moby, 0x14, 2);
                if (moby->b[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
                if (pvars->i[0x2E4/4] == 2) {
                    moby_set_state(moby, 0x15, -1);
                }
            }
            if (pvars->i[0x32C/4] != -1) {
                moby_set_state(moby, 8, -1);
                if (moby->b[0x43] != 7) {
                    moby_anim_blend(moby, 7, 0, 5);
                }
            }
        } else if ((pvars->i[0x2D8/4] != 0) && (timer_tick_short(pvars->b + 0x2D6) != 0) && (pvars->i[0x2E4/4] == 0)) {
            moby->b[0x95] = 1;
            moby->b[0xBE] &= 0xFD;
            pvars->i[0x2D8/4] = 0;
            if (pvars->i[0x2D0/4] < 0xFA) {
                pvars->i[0x2D0/4] = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->h[0x234/2] == 1) {
            pvars->f[0xA0/4] = 0.06981317f;
            moby_set_state(moby, 0xD, 2);
            if (moby->b[0x43] != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        break;
    case 2:
        if ((pvars->h[0x234/2] != 1) && (moby->b[0x20] != 0x14) && (moby->b[0x20] != 0xE) && (moby->b[0x20] != 0x10)) {
            if (moby->b[0x43] != 7) {
                moby_anim_blend(moby, 7, 0, 8);
            }
            moby_set_state(moby, 9, 1);
            pvars->q[0x340/16] = pvars->q[0x220/16];
            pvars->i[0x2D0/4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        {
            s32 r;
            pvars->c[0x1A9] = 1;
            r = enemy_knockback_update(moby, pvars->b + 0x160);
            if (r & 1) {
                moby_killed_default(moby);
                death_list_add(moby, 0, 0);
                return;
            }
            if (r & 2) {
                if (pvars->h[0x234/2] == 1) {
                    if (walker_find_throwable(moby) != 0) {
                        moby_set_state(moby, 0xD, 2);
                        if (moby->b[0x43] != 6) {
                            moby_anim_blend(moby, 6, 0, 8);
                        }
                    } else {
                        moby_set_state(moby, 0xC, 2);
                        if (moby->b[0x43] != 7) {
                            moby_anim_blend(moby, 7, 0, 8);
                        }
                    }
                } else {
                    if (moby->b[0x43] != 7) {
                        moby_anim_blend(moby, 7, 0, 8);
                    }
                    moby_set_state(moby, 9, 1);
                    pvars->q[0x340/16] = pvars->q[0x220/16];
                    pvars->i[0x2D0/4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 4:
        moby->f[0x18/4] -= 0.24000001f;
        break;
    }
                switch (moby->b[0x20]) {                    /* switch 2 */
                case 1:
                case 26:
                    break;
                case 2:                             /* switch 2 */
                    pvars->f[0xA0/4] = 0.61086524f;
                    walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                    if (walker_follow_path(moby, map_path_table[pvars->i[0x2F4/4]]) != 0) {
                        moby_set_state(moby, 4, -1);
                        if (moby->b[0x43] != 2) {
                            moby_anim_blend(moby, 2, 0, 0x11);
                        }
                    }
                    break;
                case 4:                             /* switch 2 */
                    if (moby->b[0x60] & 2) {
                        path_index = pvars->i[0x2F4/4];
                        if (path_index != -1) {
                            temp_16 = moby->b + 0x10;
                            path = map_path_table[path_index];
                            start_distance = vec_distance_xy(temp_16, (u8 *)path + 0x10);
                            if (vec_distance_xy(temp_16, (u8 *)path + (*path * 0x10)) < start_distance) {
                                walker_set_path(moby, map_path_table[pvars->i[0x2F4/4]], 0, *path - 1);
                            } else {
                                walker_set_path(moby, map_path_table[pvars->i[0x2F4/4]], *path - 1, 0);
                            }
                            moby_set_state(moby, 2, -1);
                            if (moby->b[0x43] != 4) {
                                moby_anim_blend(moby, 4, 0, 0x11);
                            }
                        } else {
                            moby_set_state(moby, 6, -1);
                            if (moby->b[0x43] != 4) {
                                moby_anim_blend(moby, 4, 0, 0x11);
                            }
                        }
                    }
                    walker_step_in_place_yaw(moby, moby->f[0xF8/4]);
                    break;
                case 6:                             /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                        vec_random_direction_length(&point, 4.0f, 6.0f);
                        vec_add_ab(pvars->b + 0x300, &point, moby->b + 0x10);
                    }
                    goal = pvars->b + 0x300;
                    walker_step_facing_point(moby, goal);
                    if (vec_distance_xy(moby->b + 0x10, goal) < 2.0f) {
                        moby_set_state(moby, 4, -1);
                        if (moby->b[0x43] != 2) {
                            moby_anim_blend(moby, 2, 0, 0x11);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                    }
                    walker_step_facing_point(moby, (pvars->b + 0x340));
                    if (walker_check_ledge(moby) == 1) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            moby_anim_blend(moby, 3, 0, 0xC);
                        }
                    }
                    if ((vec_distance_xy(moby->b + 0x10, (pvars->b + 0x340)) < 6.0f) || (pvars->i[0x330/4] >= 0xD)) {
                        moby_set_state(moby, 0xA, -1);
                        if (moby->b[0x43] != 0xB) {
                            moby_anim_blend(moby, 0xB, 0, 7);
                        }
                    }
                    break;
                case 10:                             /* switch 2 */
                    if (moby->b[0x60] & 2) {
                        moby_set_state(moby, 4, -1);
                        if (moby->b[0x43] != 1) {
                            moby_anim_blend(moby, 1, 0, 7);
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                    }
                    temp_16_3 = (u8 *)&cuboids[pvars->i[0x32C/4]];
                    temp_18_2 = temp_16_3 + 0x30;
                    if (vec_distance_xy((moby->b + 0x10), temp_18_2) < 0.5f) {
                        walker_turn_towards(moby, ((G_00352060 *)temp_16_3)->f[0x78/4]);
                    } else {
                        walker_step_facing_point(moby, temp_18_2);
                    }
                    if ((vec_distance_xy((moby->b + 0x10), temp_16_3 + 0x30) < 0.5f) && (angle_between(moby->f[0xF8/4], ((G_00352060 *)temp_16_3)->f[0x78/4]) < 0.17453292f)) {
                        if (moby->b[0x43] != 3) {
                            moby_anim_blend(moby, 3, 0, 8);
                        }
                        moby_set_state(moby, 0x18, -1);
                    }
                    break;
                case 12:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        if (moby->b[0x43] == 7) {
                            walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                        } else {
                            walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                        }
                        nav_goal_set_moby(moby, pvars->p[0x230/4], (pvars->b + 0x360));
                        pvars->f[0x354/4] = (f32) (rand_range_signed(D_L24_001DD564, D_L24_001DD568) * 0.017453292f);
                    }
                    if (walker_check_ledge(moby) == 1) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            moby_anim_blend(moby, 3, 0, 0xC);
                        }
                    }
                    if ((pvars->i[0x330/4] >= 3) && (walker_check_ledge(moby) == 1)) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            moby_anim_blend(moby, 3, 0, 4);
                        }
                    }
                    follow_target = pvars->p[0x230/4];
                    if (follow_target != pvars->p[0x3B0/4]) {
                        nav_goal_set_moby(moby, follow_target, (pvars->b + 0x360));
                    }
                    nav_goal_update(moby, (pvars->b + 0x360), 0, 0);
                    walker_step_weaving(moby, (pvars->b + 0x360), pvars->f[0x354/4]);
                    if ((vec_distance_xy(moby->b + 0x10, pvars->b + 0x220) < walker_thrower_melee_range) && (angle_between(moby->f[0xF8/4], fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < (walker_thrower_melee_max_angle * 0.017453292f))) {
                        if (rand_below(2) != 0) {
                            if (moby->b[0x43] != 0xF) {
                                moby_anim_blend(moby, 0xF, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        } else {
                            if (moby->b[0x43] != 0x10) {
                                moby_anim_blend(moby, 0x10, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    if (((u32) (moby->b[0x42] - 8) < 2U) && (pvars->p[0x2DC/4] == 0) && (moby_anim_frame_number(moby) > 9.0f) && (moby_point_position(moby, 0, &point), (coll_sphere_push(&point, 1, moby, walker_thrower_hit_radius) != 0))) {
                        G_00352060 *e = (G_00352060 *) coll_hit_moby[0];
                        if ((e != 0) && (e == pvars->p[0x2E0/4])) {
                            pvars->p[0x2DC/4] = e;
                            e->i[0x98/4] = 0;
                            temp_4_5 = pvars->p[0x2E0/4];
                            if (((G_00352060 *)temp_4_5)->h[0xAA/2] == 0x1663) {
                                ((G_00352060 *)temp_4_5)->c[0xBC] = 1;
                            }
                        }
                    }
                    if (pvars->p[0x2E0/4] != 0) {
                        walker_step_in_place_yaw(moby, fast_atan2(((G_00352060 *)(pvars->p[0x2E0/4]))->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)(pvars->p[0x2E0/4]))->f[0x14/4] - moby->f[0x14/4]));
                    } else {
                        walker_step_in_place(moby);
                    }
                    if (anim_frame_reached(moby, 18.0f) != 0) {
                        if (pvars->p[0x2DC/4] != 0) {
                            moby_set_state(moby, 0x10, -1);
                            if (moby->b[0x43] != 0xA) {
                                moby_anim_blend(moby, 0xA, 0, ((s32) rand_range(6.0f, 10.0f) * 5 + 2) / 6);
                            }
                        } else if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (vec_distance_xy(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) {
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                        }
                    }
                    temp_2 = pvars->p[0x2E0/4];
                    if ((temp_2 == 0) || (temp_3 = ((G_00352060 *)temp_2)->b[0x20], (temp_3 == 0xFE)) || (temp_3 == 0xFD)) {
                        if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (vec_distance_xy(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) {
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                        } else {
                            moby_set_state(moby, 0xC, -1);
                            if ((pvars->b[0x5F] == 0) && (vec_distance_xy(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                        }
                        if (pvars->i[0x33C/4] != 0) {
                            moby_set_state(moby, 0xB, -1);
                            if (moby->b[0x43] != 4) {
                                moby_anim_blend(moby, 4, 0, 0xC);
                            }
                            pvars->i[0x33C/4] = 0;
                        }
                    }
                    if (pvars->i[0x2F0/4] != 0) {
                        moby_set_state(moby, 0xC, -1);
                        if ((pvars->b[0x5F] == 0) && (vec_distance_xy(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                            if (moby->b[0x43] != 4) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else if (moby->b[0x43] != 7) {
                            moby_anim_blend(moby, 7, 0, 8);
                        }
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (walker_target_line_clear(moby->b) != 0) {
                        if (moby->b[0x43] != 0xA) {
                            moby_anim_blend(moby, 0xA, 0, ((s32) rand_range(6.0f, 10.0f) * 5 + 2) / 6);
                        }
                        moby_set_state(moby, 0x10, -1);
                    } else {
                        moby_set_state(moby, 0x11, -1);
                        if (moby->b[0x43] != 5) {
                            moby_anim_blend(moby, 5, 0, 5);
                        }
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                    }
                    walker_step_weaving(moby, pvars->b + 0x220, 0.43633232f);
                    if (walker_target_line_clear(moby->b) != 0) {
                        if (moby->b[0x43] != 0xA) {
                            moby_anim_blend(moby, 0xA, 0, ((s32) rand_range(6.0f, 10.0f) * 5 + 2) / 6);
                        }
                        moby_set_state(moby, 0x10, -1);
                    }
                    break;
                case 16:                            /* switch 2 */
                    temp_2_2 = pvars->p[0x230/4];
                    walker_turn_towards(moby, fast_atan2(((G_00352060 *)temp_2_2)->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)temp_2_2)->f[0x14/4] - moby->f[0x14/4]));
                    if ((moby->b[0x42] == 0xA) && (anim_frame_reached(moby, 16.5f) != 0)) {
                        vec_sub_ab(&point, pvars->b + 0x220, ((G_00352060 *)pvars->p[0x2DC/4])->b + 0x10);
                        vec_set_length(&point, &point, walker_thrower_throw_speed * 0.020000001f);
                        point.f[2] = ballistic_launch_vz(pvars->p[0x2DC/4] + 0x10, pvars->b + 0x220, 0, walker_thrower_throw_speed * 0.020000001f, -(walker_thrower_throw_gravity * 0.00040000002f));
                        temp_6 = pvars->p[0x2DC/4];
                        thrown_object_spawn(moby, &point, temp_6 + 0x10, temp_6 + 0xF0, ((G_00352060 *)(pvars->p[0x2E0/4]))->h[0xAA/2], walker_thrower_throw_gravity * 0.00040000002f, (f32) pvars->b[0x45]);
                        moby_remove(pvars->p[0x2DC/4]);
                        pvars->p[0x2DC/4] = 0;
                    }
                    if (moby->b[0x60] & 2) {
                        if (rand_below(2) != 0) {
                            if (moby->b[0x43] != 0xB) {
                                moby_anim_blend(moby, 0xB, 0, 8);
                            }
                            moby_set_state(moby, 0x13, -1);
                            break;
                        }
                        if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (moby->b[0x43] != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                            if ((vec_distance_xy(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) && (moby->b[0x43] != 4)) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else {
                            moby_set_state(moby, 0xC, -1);
                            if ((pvars->b[0x5F] == 0) && (vec_distance_xy(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                            if (pvars->i[0x33C/4] != 0) {
                                moby_set_state(moby, 0xB, -1);
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 0xC);
                                }
                                pvars->i[0x33C/4] = 0;
                            }
                        }
                    }
                    break;
                case 19:                            /* switch 2 */
                    if (moby->b[0x60] & 2) {
                        if (walker_find_throwable(moby) != 0) {
                            moby_set_state(moby, 0xD, -1);
                            if (moby->b[0x43] != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                            if ((vec_distance_xy(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) && (moby->b[0x43] != 4)) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else {
                            moby_set_state(moby, 0xC, -1);
                            if ((pvars->b[0x5F] == 0) && (vec_distance_xy(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                            if (pvars->i[0x33C/4] != 0) {
                                moby_set_state(moby, 0xB, -1);
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 0xC);
                                }
                                pvars->i[0x33C/4] = 0;
                            }
                        }
                    }
                    break;
                case 13:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        if (moby->b[0x43] == 7) {
                            walker_set_params(moby, walker_thrower_chase_accel * 0.00040000002f, walker_thrower_chase_speed * 0.020000001f, walker_thrower_chase_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_chase_turn_speed * 0.017453292f * 0.020000001f);
                        } else {
                            walker_set_params(moby, walker_thrower_patrol_accel * 0.00040000002f, walker_thrower_patrol_speed * 0.020000001f, walker_thrower_patrol_turn_accel * 0.017453292f * 0.00040000002f, walker_thrower_patrol_turn_speed * 0.017453292f * 0.020000001f);
                        }
                        if (pvars->p[0x2E0/4] != 0) {
                            nav_goal_set_moby(moby, pvars->p[0x2E0/4], pvars->b + 0x360);
                        }
                    }
                    if (pvars->i[0x2F0/4] != 0) {
                        moby_set_state(moby, 0xC, -1);
                        if ((pvars->b[0x5F] == 0) && (vec_distance_xy(moby->b + 0x10, ((G_00352060 *)pvars->p[0x230/4])->b + 0x10) < 6.0f)) {
                            if (moby->b[0x43] != 4) {
                                moby_anim_blend(moby, 4, 0, 8);
                            }
                        } else if (moby->b[0x43] != 7) {
                            moby_anim_blend(moby, 7, 0, 8);
                        }
                    } else {
                        G_00352060 *t = pvars->p[0x2E0/4];
                        if ((t == 0) || (t->b[0x20] == 0xFE) || (t->b[0x20] == 0xFD)) {
                            if (walker_find_throwable(moby) != 0) {
                                moby_set_state(moby, 0xD, -1);
                                if (moby->b[0x43] != 6) {
                                    moby_anim_blend(moby, 6, 0, 8);
                                }
                                if ((vec_distance_xy(moby->b + 0x10, ((G_00352060 *)pvars->p[0x2E0/4])->b + 0x10) < 6.0f) && (moby->b[0x43] != 4)) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else {
                                moby_set_state(moby, 0xC, -1);
                                if ((pvars->b[0x5F] == 0) && (vec_distance_xy(moby->b + 0x10, ((G_00352060 *)pvars->p[0x230/4])->b + 0x10) < 6.0f)) {
                                    if (moby->b[0x43] != 4) {
                                        moby_anim_blend(moby, 4, 0, 8);
                                    }
                                } else if (moby->b[0x43] != 7) {
                                    moby_anim_blend(moby, 7, 0, 8);
                                }
                                if (pvars->i[0x33C/4] != 0) {
                                    moby_set_state(moby, 0xB, -1);
                                    if (moby->b[0x43] != 4) {
                                        moby_anim_blend(moby, 4, 0, 0xC);
                                    }
                                    pvars->i[0x33C/4] = 0;
                                }
                            }
                        } else {
                            if (t != pvars->p[0x3B0/4]) {
                                nav_goal_set_moby(moby, t, pvars->b + 0x360);
                            }
                            nav_goal_update(moby, pvars->b + 0x360, 0, 0);
                            walker_step_facing_point(moby, pvars->b + 0x360);
                            if (((G_00352060 *)pvars->p[0x2E0/4])->h[0xAA/2] == 0x1663) {
                                if ((vec_distance_xy(moby->b + 0x10, ((G_00352060 *)pvars->p[0x2E0/4])->b + 0x10) < walker_thrower_pickup_range) && (angle_between(moby->f[0xF8/4], fast_atan2(((G_00352060 *)pvars->p[0x2E0/4])->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)pvars->p[0x2E0/4])->f[0x14/4] - moby->f[0x14/4])) < (walker_thrower_pickup_max_angle * 0.017453292f))) {
                                    if (fabs_asm(moby->f[0x18/4] - ((G_00352060 *)pvars->p[0x2E0/4])->f[0x18/4]) < walker_thrower_pickup_max_height) {
                                        if (moby->b[0x43] != 8) {
                                            moby_anim_blend(moby, 8, 0, 8);
                                        }
                                        moby_set_state(moby, 0xE, -1);
                                    } else {
                                        if (moby->b[0x43] != 9) {
                                            moby_anim_blend(moby, 9, 0, 8);
                                        }
                                        moby_set_state(moby, 0xE, -1);
                                    }
                                }
                            } else if ((vec_distance_xy(moby->b + 0x10, ((G_00352060 *)pvars->p[0x2E0/4])->b + 0x10) < walker_thrower_pickup_range) && (angle_between(moby->f[0xF8/4], fast_atan2(((G_00352060 *)pvars->p[0x2E0/4])->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)pvars->p[0x2E0/4])->f[0x14/4] - moby->f[0x14/4])) < (walker_thrower_pickup_max_angle * 0.017453292f))) {
                                if ((fabs_asm(moby->f[0x18/4] - ((G_00352060 *)pvars->p[0x2E0/4])->f[0x18/4]) < walker_thrower_pickup_max_height) || (((G_00352060 *)pvars->p[0x2E0/4])->h[0xAA/2] == 0x1663)) {
                                    if (moby->b[0x43] != 8) {
                                        moby_anim_blend(moby, 8, 0, 8);
                                    }
                                    moby_set_state(moby, 0xE, -1);
                                } else {
                                    if (moby->b[0x43] != 9) {
                                        moby_anim_blend(moby, 9, 0, 8);
                                    }
                                    moby_set_state(moby, 0xE, -1);
                                }
                            } else if (*(u8 *)&frame_counter == (u8)((s32)moby >> 8)) {
                                moby_set_triggered(pvars->p[0x2E0/4], 0);
                                walker_find_throwable(moby);
                            }
                            if (walker_check_ledge(moby) == 1) {
                                moby_set_state(moby, 0x18, -1);
                                if (moby->b[0x43] != 3) {
                                    moby_anim_blend(moby, 3, 0, 0xC);
                                }
                            }
                        }
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_2_6 = pvars->p[0x230/4];
                    walker_step_in_place_yaw(moby, fast_atan2(((G_00352060 *)temp_2_6)->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)temp_2_6)->f[0x14/4] - moby->f[0x14/4]));
                    if (moby->b[0x60] & 2) {
                        if ((vec_distance_xy((moby->b + 0x10), pvars->b + 0x220) > walker_thrower_melee_range) || (angle_between(moby->f[0xF8/4], fast_atan2(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) > (walker_thrower_melee_max_angle * 0.017453292f))) {
                            if ((pvars->b[0x5F] == 0) && (vec_distance_xy((moby->b + 0x10), pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    moby_anim_blend(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                moby_anim_blend(moby, 7, 0, 8);
                            }
                            moby_set_state(moby, 0xC, -1);
                        } else if (rand_below(2) != 0) {
                            if (moby->b[0x43] != 0xF) {
                                moby_anim_blend(moby, 0xF, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        } else {
                            if (moby->b[0x43] != 0x10) {
                                moby_anim_blend(moby, 0x10, 0, 8);
                            }
                            moby_set_state(moby, 0x12, -1);
                        }
                    }
                    if ((moby_anim_frame_number(moby) > 10.0f) && (moby->b[0x42] == 0xF)) {
                        ball_damage_pushed_at_joint(moby, 0, walker_thrower_hit_radius, (pvars->b[0x5F] != 0) ? 0x08010001 : 0x08000001, (f32) pvars->b[0x44], walker_thrower_melee_push, 0, 1, 0);
                    } else if ((moby_anim_frame_number(moby) > 10.0f) && (moby->b[0x42] == 0x10)) {
                        ball_damage_pushed_at_joint(moby, 1, walker_thrower_hit_radius, (pvars->b[0x5F] != 0) ? 0x08010001 : 0x08000001, (f32) pvars->b[0x44], walker_thrower_melee_push, 0, 1, 0);
                    }
                    break;
                case 24:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        point.f[0] = fast_cos(moby->f[0xF8/4]) * 7.5f;
                        temp_f0 = fast_sin(moby->f[0xF8/4]) * 7.5f;
                        point.f[2] = 0.0f;
                        point.f[1] = temp_f0;
                        vec_add_ab(&point, moby->b + 0x10, &point);
                        pvars->f[0x308/4] = raycast_down_height_front(&point, 0, 0, 0.5f);
                        pvars->f[0x30C/4] = (f32) moby->f[0x18/4];
                    }
                    if (moby->b[0x42] == 3) {
                        f32 t;
                        moby->f[0x48/4] = 1.0f;
                        t = moby_anim_frame_number(moby);
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length(&sp30, moby->b + 0xC0, 0.3409091f);
                            vec_add_ba(&point, moby->b + 0x10, &sp30);
                        }
                        if ((t > 11.0f) && (t < 17.0f)) {
                            approach_eased(&point.f[2], pvars->f[0x308/4] + 1.5f, pvars->b + 0x320, 0.016666668f, 0.11904763f, 0.25f);
                        }
                        if (t == 17.0f) {
                            pvars->i[0x320/4] = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            if (fabs_asm(pvars->f[0x308/4] - pvars->f[0x30C/4]) > 6.0f) {
                                moby->f[0x48/4] = 0.35f;
                            } else {
                                moby->f[0x48/4] = 0.8f;
                            }
                            approach_eased(&point.f[2], pvars->f[0x308/4], pvars->b + 0x320, 0.021428572f, 0.15f, 0.3f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, moby->b + 0x10);
                            walker_move_by(moby, &offset);
                        }
                        if (moby->b[0x60] & 2) {
                            pvars->f[0xA0/4] = 0.06981317f;
                            moby_set_state(moby, 0xD, 2);
                            if (moby->b[0x43] != 6) {
                                moby_anim_blend(moby, 6, 0, 8);
                            }
                        }
                    }
                    break;
                case 20:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        moby_class = moby->p[0x24/4];
                        mode_bits = moby->uh[0x34/2] & 0xFFBE;
                        moby->uh[0x34/2] = mode_bits;
                        moby->uh[0x34/2] = (u16) (mode_bits | (((G_00352060 *)moby_class)->uh[0x44/2] & 0x1000));
                        moby->i[0x98/4] = (s32) ((G_00352060 *)moby_class)->i[0x10/4];
                    }
                    if (moby->b[0x42] == 3) {
                        f32 t = moby_anim_frame_number(moby);
                        landing_cuboid = (u8 *)&cuboids[(t < 17.0f) ? pvars->i[0x324/4] : pvars->i[0x328/4]];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length(&sp30, moby->b + 0xC0, 0.18181819f);
                            vec_add_ba(&point, moby->b + 0x10, &sp30);
                        } else {
                            moby->f[0x48/4] = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t < 17.0f) {
                                moby->f[0x48/4] = 0.5f;
                                approach_eased(&point.f[2], ((G_00352060 *)landing_cuboid)->f[0x38/4] + 1.5f, pvars->b + 0x320, 0.25f, 0.03125f, 0.375f);
                            }
                        }
                        if (t == 17.0f) {
                            pvars->i[0x320/4] = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            approach_float(moby->b + 0x48, 0.75f, 0.2f);
                            approach_eased(&point.f[2], ((G_00352060 *)landing_cuboid)->f[0x38/4], pvars->b + 0x320, 0.3f, 0.3f, 0.48000002f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, moby->b + 0x10);
                            walker_move_by(moby, &offset);
                        }
                        if (anim_frame_reached(moby, 31.0f) != 0) {
                            moby->f[0x48/4] = 1.0f;
                            pvars->f[0xA0/4] = 0.06981317f;
                            if (moby->b[0x43] != 8) {
                                moby_anim_blend(moby, 8, 0, 8);
                            }
                            moby_set_state(moby, 0xE, 2);
                            pvars->c[0x1A9] = 1;
                        }
                    }
                    break;
                case 11:                            /* switch 2 */
                    point.f[0] = 443.82f;
                    point.f[2] = 21.11f;
                    point.f[1] = 137.81f;
                    walker_turn_towards(moby, fast_atan2(443.82f - moby->f[0x10/4], 137.81f - moby->f[0x14/4]));
                    if (angle_between(moby->f[0xF8/4], fast_atan2(point.f[0] - moby->f[0x10/4], point.f[1] - moby->f[0x14/4])) < 0.10471976f) {
                        moby_set_state(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            moby_anim_blend(moby, 3, 0, 0xC);
                        }
                        pvars->i[0x33C/4] = 0;
                    }
                    break;
                case 21:                            /* switch 2 */
                    if (moby_state_entered(moby) != 0) {
                        jump_class = moby->p[0x24/4];
                        jump_mode_bits = moby->uh[0x34/2] & 0xFFBE;
                        moby->uh[0x34/2] = jump_mode_bits;
                        moby->uh[0x34/2] = (u16) (jump_mode_bits | (((G_00352060 *)jump_class)->uh[0x44/2] & 0x1000));
                        moby->i[0x98/4] = (s32) ((G_00352060 *)jump_class)->i[0x10/4];
                    }
                    if (moby->b[0x42] == 3) {
                        f32 t = moby_anim_frame_number(moby);
                        jump_cuboid = (u8 *)&cuboids[(t < 17.0f) ? pvars->i[0x324/4] : pvars->i[0x328/4]];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length(&sp30, moby->b + 0xC0, 0.18181819f);
                            vec_add_ba(&point, moby->b + 0x10, &sp30);
                        } else {
                            moby->f[0x48/4] = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t <= 17.0f) {
                                moby->f[0x48/4] = 0.75f;
                                approach_eased(&point.f[2], ((G_00352060 *)jump_cuboid)->f[0x38/4] + 1.5f, pvars->b + 0x320, 0.25f, 0.013888889f, 0.275f);
                            }
                        }
                        if (t == 17.0f) {
                            pvars->i[0x320/4] = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            approach_float(moby->b + 0x48, 1.0f, 0.075f);
                            approach_eased(&point.f[2], ((G_00352060 *)jump_cuboid)->f[0x38/4], pvars->b + 0x320, 0.060000002f, 0.90000004f, 0.96000004f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, moby->b + 0x10);
                            walker_move_by(moby, &offset);
                        }
                        if (anim_frame_reached(moby, 31.0f) != 0) {
                            moby->f[0x48/4] = 1.0f;
                            pvars->f[0xA0/4] = 0.06981317f;
                            if (moby->b[0x43] != 8) {
                                moby_anim_blend(moby, 8, 0, 8);
                            }
                            moby_set_state(moby, 0xE, 2);
                            pvars->c[0x1A9] = 1;
                        }
                    }
                    break;
                case 7:                             /* switch 2 */
                    if (((s32) frame_counter >= 3) && ((temp_16_8 = moby_array + (pvars->i[0x2EC/4] << 8), temp_4_8 = moby_damage_record(temp_16_8), (temp_16_8 == 0)) || (temp_3_5 = ((G_00352060 *)temp_16_8)->b[0x20], (temp_3_5 == 0xFE)) || (temp_3_5 == 0xFD) || (*temp_4_8 <= 0.0f)) && (pvars->h[0x234/2] == 1)) {
                        moby_set_state(moby, 0x14, 2);
                        if (moby->b[0x43] != 3) {
                            moby_anim_blend(moby, 3, 0, 8);
                        }
                    }
                    break;
                }
            vec_sub_ba(&point, moby->b + 0x10, &start_pos);
            if ((vec_length_xy(&point) < 0.060000002f) && ((temp_3_6 = moby->b[0x20], (temp_3_6 == 0xC)) || (temp_3_6 == 9) || (temp_3_6 == 0xD))) {
                pvars->i[0x330/4] = (s32) (pvars->i[0x330/4] + 1);
            } else {
                timer_tick(pvars->b + 0x330);
            }
            if (((u32) (moby->b[0x20] - 0x14) >= 2U) && (height_above_ground(moby->b + 0x10, 0, 0) < 0.1f)) {
                temp_3_7 = moby->b[0x95];
                if (temp_3_7 != 4) {
                if ((temp_3_7 != 3) && ((collision_hit_material() == 0) || (collision_hit_material() == 1))) {
                    moby_set_state(moby, 0x17, 4);
                    if (moby->b[0x43] != 0xE) {
                        moby_anim_blend(moby, 0xE, 6, 5);
                    }
                    water_z = moby->b + 0x18;
                    offset.q = moby->q[0x10/16];
                    fx_ring_spawn_level(&offset, 3, 3.25f, 1.025f);
                    for (ripples_left = 2; ripples_left >= 0; ripples_left--) {
                        sp30.f[0] = moby->f[0x10/4] + rand_range(-0.3f, 0.3f);
                        temp_f1 = moby->f[0x14/4] + rand_range(-0.3f, 0.3f);
                        sp30.f[2] = moby->f[0x18/4];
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
                        sp40.f[0] = moby->f[0x10/4] + (sp30.f[0] * 8.0f);
                        sp40.f[1] = moby->f[0x14/4] + (sp30.f[0] * 8.0f);
                        sp40.f[2] = moby->f[0x18/4] - rand_range(0, 0.2f);
                        variant = rand_below(2);
                        particle_spawn_falling(&sp40, &sp30, variant, rand_int(0x5A, 0x78));
                    } while (drops_left >= 0);
                }
                }
            }
            walker_thrower_post_update(moby);
}
/* localdecomp:end func_L24_00352060 */
