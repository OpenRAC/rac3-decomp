#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "names/variants/levels/28_aquatos_sewers/enemies/ambush_enemy_update.h"
#include "vu0.h"

/* localdecomp:start func_L28_003930D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003930D0;
typedef struct {
    s32 n;
    s32 pad[3];
    V4_003930D0 p[1];
} AmbushEnemyPath;

extern u8 *moby_table_base_aquatos_sewers;
extern u8 zero_vector[8];
extern AmbushEnemyPath *map_path_table[];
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

extern s32 ambush_enemy_check_hit(u8 *);
extern void ambush_enemy_tick(u8 *);
extern s32 ambush_enemy_trigger_met(u8 *, s32);
extern s32 ambush_enemy_point_in_wake_area(u8 *, s32);
extern void enemy_die_drop_crystal(void *);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 point_in_shape_group(void *, s32);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void func_L01_00451FE0(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32,
                              s32);
extern void moby_killed(u8 *, s32, s32);
extern void death_list_add(void *, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern void ambush_enemy_burst_effect(u8 *, u8 *);
extern void help_show_throttled(s32, s32);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern s32 anim_frame_reached(void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void ball_damage_pushed(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern s32 thrown_explosive_spawn(void *, void *, void *, f32, f32);
extern void ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);

#define FRAMES(x) (((x) * 5 + 2) / 6)
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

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
void ambush_enemy_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 triggered;
    s32 chase_path, broken_prop, linked_prop, exit_path;
    s32 knockback;
    s32 path_done;
    s32 i;
    AmbushEnemyPath *path;
    f32 start_dist2, anim_frame;

    if (ambush_enemy_check_hit(moby) != 0) {
        moby_remove(moby);
        return;
    }

    /* Sub-state: what the enemy is waiting for (3 hidden behind a linked prop until triggered, 4
       the other kind of hidden ambush, 0 and 1 watching its shape groups, 2 out and able to be
       hit). */
    switch (moby[0x95]) {
    case 3:
        triggered = 0;
        if (ambush_enemy_trigger_met(moby, 0) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 0;
        } else if (ambush_enemy_trigger_met(moby, 1) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 1;
        }
        if (S32(pvars, 0x340) != 0 && point_in_shape_group(pvars + 0x220, S32(pvars, 0x2F8)) != 0) {
            moby_set_state(moby, 1, 0);
        }
        if (S32(pvars, 0x344) != 0 && point_in_shape_group(pvars + 0x220, S32(pvars, 0x310)) != 0) {
            moby_set_state(moby, 1, 0);
        }
        if (triggered) {
            u8 *class_data;
            *(s32 *)(pvars + (S32(pvars, 0x338) << 2) + 0x340) = 1;
            class_data = *(u8 **)(moby + 0x24);
            U16(moby, 0x34) &= ~0x41;
            U16(moby, 0x34) |= U16(class_data, 0x44) & 0x1000;
            S32(moby, 0x98) = S32(class_data, 0x10);
            moby_set_state(moby, 4, 1);
            linked_prop = S32(pvars, 0x338) ? S32(pvars, 0x318) : S32(pvars, 0x300);
            if (linked_prop != -1) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 4:
        triggered = 0;
        if (ambush_enemy_trigger_met(moby, 0) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 0;
        } else if (ambush_enemy_trigger_met(moby, 1) != 0) {
            triggered = 1;
            S32(pvars, 0x338) = 1;
        }
        if (triggered) {
            u8 *class_data = *(u8 **)(moby + 0x24);
            U16(moby, 0x34) &= ~0x41;
            U16(moby, 0x34) |= U16(class_data, 0x44) & 0x1000;
            S32(moby, 0x98) = S32(class_data, 0x10);
            *(s32 *)(pvars + (S32(pvars, 0x338) << 2) + 0x340) = 1;
            moby_set_state(moby, 10, 1);
            if (moby[0x43] != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
        }
        break;
    case 0:
        if (S16(pvars, 0x234) == 1) {
            if (ambush_enemy_point_in_wake_area(moby, 0) != 0) {
                S32(pvars, 0x338) = 0;
                if (S32(pvars, 0x340) == 0) {
                    goto no;
                }
                moby_set_state(moby, 4, 1);
            } else if (ambush_enemy_point_in_wake_area(moby, 1) != 0) {
                S32(pvars, 0x338) = 1;
                if (S32(pvars, 0x344) != 0) {
                    moby_set_state(moby, 4, 1);
                } else {
                no:
                    moby_set_state(moby, 12, 3);
                }
            }
        }
        break;
    case 1:
        if (S16(pvars, 0x234) != 1 && moby_substate_entered(moby) == 0 && moby[0x20] != 10) {
            moby_set_state(moby, 6, 0);
            S32(pvars, 0x32C) = FRAMES(rand_int(0x244, 0x258));
        }
        break;
    case 2:
        knockback = enemy_knockback_update(moby, pvars + 0x160);
        if (moby_state_entered(moby) != 0 && moby[0x94] == 2) {
            broken_prop = S32(pvars, 0x338) ? S32(pvars, 0x318) : S32(pvars, 0x300);
            if (broken_prop != -1) {
                u8 *prop = moby_table_base_aquatos_sewers + (broken_prop << 8);
                KILL_003930D0(prop);
                if (S32(pvars, 0x338) == 0) {
                    S32(pvars, 0x300) = -1;
                } else {
                    S32(pvars, 0x318) = -1;
                }
            }
        }
        if (knockback & 1) {
            V4_003930D0 sphere;
            V4_003930D0 point;
            V4_003930D0 *sphere_ptr;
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
            if (S32(pvars, 0x300) != -1) {
                u8 *prop = moby_table_base_aquatos_sewers + (S32(pvars, 0x300) << 8);
                KILL_003930D0(prop);
            }
            if (S32(pvars, 0x318) != -1) {
                u8 *prop = moby_table_base_aquatos_sewers + (S32(pvars, 0x318) << 8);
                KILL_003930D0(prop);
            }
            return;
        }
        if (knockback & 2) {
            if (S16(pvars, 0x234) == 1) {
                moby_set_state(moby, 4, 1);
            } else {
                moby_set_state(moby, 1, 0);
                S32(pvars, 0x32C) = FRAMES(rand_int(0x244, 0x258));
            }
        }
        break;
    }

    /* State: 12 hidden, 1 idle, 2 coming out, 4 chase, 6 go home, 7 and 8 wind up and shoot, 9
       strike, 10 drop to the floor. */
    switch (moby[0x20]) {
    case 1:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        break;
    case 2:
        exit_path = S32(pvars, 0x338) ? S32(pvars, 0x308) : S32(pvars, 0x2F0);
        path = map_path_table[exit_path];
        if (moby_state_entered(moby) != 0) {
            if (level_current == 8) {
                help_show_throttled(0xB76, 0x3A98);
            }
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            start_dist2 = dist2_xy(&path->p[0], pvars + 0x2E0);
            if (dist2_xy(&path->p[path->n - 1], pvars + 0x2E0) < start_dist2) {
                F32(moby, 0x10) = path->p[path->n - 1].x;
                F32(moby, 0x14) = path->p[path->n - 1].y;
            } else {
                F32(moby, 0x10) = path->p[0].x;
                F32(moby, 0x14) = path->p[0].y;
            }
            F32(moby, 0xF8) = fast_atan2(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14));
        }
        if (anim_frame_reached(moby, 20.0f) != 0 && moby[0x42] == 0) {
            u8 *prop = moby_table_base_aquatos_sewers + ((S32(pvars, 0x338) ? S32(pvars, 0x318) : S32(pvars, 0x300)) << 8);
            KILL_003930D0(prop);
            if (S32(pvars, 0x338) == 0) {
                S32(pvars, 0x300) = -1;
            } else {
                S32(pvars, 0x318) = -1;
            }
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 10: {
        f32 floor_height;
        floor_height = raycast_down_height_front(moby + 0x10, 0x10, 0, 0.5f);
        if (floor_height < 959.0f && F32(pvars, 0x34C) >= 959.0f) {
            floor_height = 959.0f;
        }
        if (floor_height < 959.0f && F32(pvars, 0x34C) >= 959.0f) {
            floor_height = 959.0f;
        }
        F32(moby, 0x18) -= 0.70000005f;
        if (F32(moby, 0x18) < floor_height) {
            F32(moby, 0x18) = floor_height;
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 4, -1);
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 7);
            }
        }
        break;
    }
    case 4:
        chase_path = S32(pvars, 0x338) ? S32(pvars, 0x308) : S32(pvars, 0x2F0);
        if (moby_state_entered(moby) != 0) {
            S32(pvars, 0xA8) &= ~4;
            S32(pvars, 0xA8) &= ~0x10;
            F32(pvars, 0x78) = 0.7f;
            F32(pvars, 0x7C) = 0.7f;
            U16(moby, 0x34) &= ~0x100;
            F32(pvars, 0x80) = 12.566371f;
            S32(pvars, 0xA8) |= 3;
            if (chase_path != -1) {
                path = map_path_table[chase_path];
                start_dist2 = dist2_xy(&path->p[0], pvars + 0x2E0);
                if (dist2_xy(&path->p[path->n - 1], pvars + 0x2E0) < start_dist2) {
                    walker_set_path(moby, path, 0, 0);
                } else {
                    walker_set_path(moby, path, path->n - 1, path->n - 1);
                }
            }
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
        }
        if (chase_path == -1) {
            walker_step_facing_point(moby, pvars + 0x220);
            if (vec_distance_xy(moby + 0x10, pvars + 0x220) < ambush_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
            }
        } else {
            path_done = walker_follow_path_by_index(moby, chase_path);
            if (vec_distance_xy(moby + 0x10, pvars + 0x220) < ambush_enemy_strike_range) {
                moby_set_state(moby, 9, -1);
            } else if (path_done != 0 || U16(moby, 0x96) > 0x32) {
                moby_set_state(moby, 7, -1);
            }
            if (vec_distance_xy(moby + 0x10, pvars + 0x220) < 6.0f) {
                moby_set_state(moby, 7, -1);
                if (moby[0x43] != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
            }
        }
        if (point_in_shape_group(pvars + 0x220, S32(pvars, 0x338) ? S32(pvars, 0x310) : S32(pvars, 0x2F8)) == 0) {
            moby_set_state(moby, 6, -1);
        }
        ball_damage_pushed(moby, moby + 0x10, 0x10000, 0, 1, 0, D_L28_001DDCC0, 5.0f, 1.0f);
        break;
    case 6:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        walker_step_facing_point(moby, pvars + 0x2E0);
        if (vec_distance_xy(moby + 0x10, pvars + 0x2E0) < F32(pvars, 0xA4)) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 7:
        walker_turn_towards(moby, fast_atan2(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)));
        if (moby_state_entered(moby) != 0 && moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 8, -1);
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 2);
            }
        }
        break;
    case 8:
        walker_turn_towards(moby, fast_atan2(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)));
        if (moby_state_entered(moby) != 0) {
            S32(pvars, 0x348) = 0;
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 4, -1);
        }
        if (moby_anim_frame_number(moby) > ambush_enemy_shoot_anim_frame && S32(pvars, 0x348) < ambush_enemy_volley_shot_count) {
            V4_003930D0 target;
            V4_003930D0 muzzle;
            V4_003930D0 velocity;
            f32 distance, shot_speed;
            V4_003930D0 *target_ptr;
            distance = vec_distance_xy(moby + 0x10, pvars + 0x220);
            target = *(V4_003930D0 *)(pvars + 0x220);
            target_ptr = &target;
            if (S32(pvars, 0x348) != 0) {
                vec_jitter(target_ptr, ambush_enemy_aim_jitter_per_unit * distance);
            }
            shot_speed = ambush_enemy_shot_speed_per_unit * distance;
            moby_point_position(moby, 2, &muzzle);
            vec_sub_ab(&velocity, &target, &muzzle);
            shot_speed = shot_speed * 0.020000001f;
            vec_set_length(&velocity, &velocity, shot_speed);
            velocity.z = ballistic_launch_vz(&muzzle, target_ptr, 0, shot_speed, -(ambush_enemy_shot_gravity * 0.00040000002f));
            thrown_explosive_spawn(&muzzle, &velocity, moby, 5.0f, ambush_enemy_shot_gravity);
            S32(pvars, 0x348)++;
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 6) {
            moby_anim_blend(moby, 6, 0, 8);
        }
        walker_turn_towards(moby, fast_atan2(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)));
        anim_frame = moby_anim_frame_number(moby);
        if (anim_frame < (f32)ambush_enemy_strike_first_end_frame && (f32)ambush_enemy_strike_first_start_frame < anim_frame) {
            ball_damage_pushed_at_joint(moby, 0, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (anim_frame < (f32)ambush_enemy_strike_second_end_frame && (f32)ambush_enemy_strike_second_start_frame < anim_frame) {
            ball_damage_pushed_at_joint(moby, 1, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    ambush_enemy_tick(moby);
}
/* localdecomp:end func_L28_003930D0 */

/* localdecomp:start func_L28_003941D8 */
extern s32 ambush_enemy_init(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void enemy_group_alert_same_class(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_die_drop_crystal(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Per-frame shared enemy handling: initializes on state 0, takes hits and infection, and looks
   for a target. Returns 1 when the moby should be removed (already dead, or death has just been
   handled). */
s32 ambush_enemy_check_hit(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (ambush_enemy_init(moby) != 0) return 1;
    }
    if (pvars[0x3E] == 2) {
        enemy_die_drop_crystal(moby);
        return 1;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) enemy_group_alert_same_class(moby);
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        enemy_die_drop_crystal(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        enemy_find_target(moby, *(s32 *)(pvars + 0x324), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x328), 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        enemy_find_target(moby, *(s32 *)(pvars + 0x324), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x328), 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L28_003941D8 */

/* localdecomp:start func_L28_00394320 */
/* `ambush_enemy_init` */
#include "common.h"
typedef int q_00394320 __attribute__((mode(TI)));
__asm__(".extern D_L28_001DEC9C, 4");
extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_001D545C, 16");
extern s32 level_current;
typedef struct { u8 pad[0x464]; u8 arr[1]; } T_394320;
extern T_394320 uid_spent_flags_block_aquatos_sewers_00394320;
extern u8 moby_kill_counts[];
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_killed(u8 *, s32, s32);
extern void moby_remove(void *);
/* Sets up the enemy's pvars (reaction block, walker speeds, health) and starting state. If it
   has been killed before, removes its linked props and returns 1; otherwise remembers its home
   position and returns 0. */
s32 ambush_enemy_init(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *prop;
    u16 uid;
    s32 kill_counts;
    pvars[0x170] = 0xB;
    pvars[0x1A8] = 2;
    pvars[0x171] = 8;
    pvars[0x176] = 8;
    *(f32 *)(pvars + 0x19C) = 0.15000001f;
    pvars[0x1DB] = 0xFF;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    *(f32 *)(pvars + 0x34C) = *(f32 *)(moby + 0x18);
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
    *(f32 *)(pvars + 0x70) = 2.6f;
    *(f32 *)(pvars + 0x74) = 0.5f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    walker_set_params(moby, 0.016f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 0x14;
        *(f32 *)(pvars + 0x30) = 20.0f;
    }
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x64] = 0;
    pvars[0x3F] = 0;
    *(f32 *)(pvars + 0x40) = 2.0f;
    moby_set_state(moby, 1, 0);
    if (*(s32 *)(pvars + 0x300) != -1 || *(s32 *)(pvars + 0x318) != -1) {
        moby_set_state(moby, 0xC, 3);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
    }
    if (*(s32 *)(pvars + 0x330) != 0) {
        moby_set_state(moby, 0xC, 4);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
    }
    uid = *(u16 *)(moby + 0xB2);
    if (uid_spent_flags_block_aquatos_sewers_00394320.arr[(s16)uid] == 0) {
        kill_counts = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
        if ((((uid & 1) ? kill_counts >> 4 : kill_counts) & 7) == 0) goto zero;
    }
    if (*(s32 *)(pvars + 0x300) != -1) {
        prop = moby_table_base_aquatos_sewers;
        prop += *(s32 *)(pvars + 0x300) << 8;
        moby_killed(prop, 0, 3);
        moby_remove(prop);
    }
    if (*(s32 *)(pvars + 0x318) != -1) {
        prop = moby_table_base_aquatos_sewers;
        prop += *(s32 *)(pvars + 0x318) << 8;
        moby_killed(prop, 0, 3);
        moby_remove(prop);
    }
    return 1;
zero:
    *(q_00394320 *)(pvars + 0x2E0) = *(q_00394320 *)(moby + 0x10);
    *(s32 *)(pvars + 0x340) = 0;
    *(s32 *)(pvars + 0x344) = 0;
    return 0;
}
/* localdecomp:end func_L28_00394320 */

/* localdecomp:start func_L28_00394618 */
typedef struct { u8 pad[0x464]; u8 spent[1]; } MobyUidSpentFlags;
extern MobyUidSpentFlags uid_spent_flags_block_aquatos_sewers;
extern u8 moby_kill_counts[];
extern s32 level_current;
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_killed(u8 *, s32, s32);
/* Kills the enemy. The first time this moby UID dies it also spawns a crystal (class 0x8C4) at
   it and adds one to the UID's kill count, which stops at 7. */
void enemy_die_drop_crystal(void *self) {
    u8 *moby = self;
    u8 *crystal;
    s32 uid;
    s32 count_uid;
    s32 kill_count;
    uid = *(u16 *)(moby + 0xB2);
    if (uid_spent_flags_block_aquatos_sewers.spent[(s16)uid] == 0) {
        kill_count = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
        if (uid & 1)
            kill_count = (kill_count >> 4) & 7;
        else
            kill_count = kill_count & 7;
        if (kill_count == 0) {
            crystal = moby_spawn(0x8C4, 0x80);
            moby_follow_parent(crystal, moby);
            *(f32 *)(crystal + 0x2C) = *(f32 *)(*(u8 **)(crystal + 0x24) + 0x24) * 0.5f;
            count_uid = *(u16 *)(moby + 0xB2);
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
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);

/* End-of-frame upkeep: counts down the timers at pvars +0x32C and +0x33C, advances the state
   frame counter at +0x96 up to 0xFFFF, and updates the joint layer at pvars +0x260. */
void ambush_enemy_tick(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 state_frames;

    timer_tick(pvars + 0x32C);
    timer_tick_short(pvars + 0x33C);
    state_frames = *(u16 *)(moby + 0x96);
    if (state_frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = state_frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x260, 3, 1, 2.5f);
}
/* localdecomp:end func_L28_00394768 */
