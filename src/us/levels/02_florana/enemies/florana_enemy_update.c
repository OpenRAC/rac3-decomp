#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/cuboid.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_00347610 */
/*
 * Florana enemy update (an AI state machine on the moby state byte +0x20 with a phase switch on
 * +0x95 first), 15,032 bytes, one place (level 02). No rac1/rac2/rac4 twin; written from retail.
 * Needs -mvu0-use-vf0-vf2 on this file's line (vec_add/vec_sub/qzero/fabs_asm/abs_asm from
 * include/vu0.h). State 40's ground test is the game's integer abs (abs_asm: retail's blezl/neg
 * pair) applied to the comparison, (pos.z - ground < 0.1f), as the original wrote it.
 */
#include "vu0.h"


typedef struct FloranaEnemyMoby FloranaEnemyMoby;
typedef struct FloranaEnemyVars FloranaEnemyVars;

typedef struct FloranaEnemyMobyClass {
    u8 pad0[0x10];
    s32 unk_10;
    u8 pad14[0x44 - 0x14];
    u16 H044;
} FloranaEnemyMobyClass;

struct FloranaEnemyMoby {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ vu0_v4 position;
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 pad21[3];
    /* 0x024 */ FloranaEnemyMobyClass *pclass;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ union { u16 H; u8 b; } unk_34;
    /* 0x036 */ u8 pad36[0x42 - 0x36];
    /* 0x042 */ u8 prev_seq;
    /* 0x043 */ u8 cur_seq;
    /* 0x044 */ u8 pad44[0x60 - 0x44];
    /* 0x060 */ u8 anim_flags;
    /* 0x061 */ u8 pad61[0x68 - 0x61];
    /* 0x068 */ FloranaEnemyVars *pv;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 prev_state;
    /* 0x095 */ u8 state2;
    /* 0x096 */ u8 pad96[2];
    /* 0x098 */ s32 collision;
    /* 0x09C */ u8 pad9C[0xA8 - 0x9C];
    /* 0x0A8 */ u8 hit;
    /* 0x0A9 */ u8 padA9;
    /* 0x0AA */ u16 HAA;
    /* 0x0AC */ u8 padAC[0xBC - 0xAC];
    /* 0x0BC */ u8 class_byte;
    /* 0x0BD */ u8 padBD[3];
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ vu0_v4 unk_D0;
    /* 0x0E0 */ vu0_v4 unk_E0;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ f32 angle;
    /* 0x0FC */ u8 padFC[4];
};

typedef struct FloranaThrownVars {
    vu0_v4 unk_00;
    u8 pad10[4];
    f32 unk_14;
    u8 pad18[8];
    FloranaEnemyMoby *unk_20;
    u8 pad24[0x30 - 0x24];
    vu0_v4 unk_30;
} FloranaThrownVars;


struct FloranaEnemyVars {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 pad45[0x5F - 0x45];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 pad60[0x78 - 0x60];
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 pad84[0x98 - 0x84];
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ u8 pad9C[0xA4 - 0x9C];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 padAC[0x120 - 0xAC];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad124[0x160 - 0x124];
    /* 0x160 */ u8 unk_160[0x17B - 0x160];
    /* 0x17B */ u8 unk_17B;
    /* 0x17C */ u8 pad17C[0x220 - 0x17C];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ FloranaEnemyMoby *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 pad236[0x2D0 - 0x236];
    /* 0x2D0 */ s32 give_up_timer;
    /* 0x2D4 */ u8 pad2D4[2];
    /* 0x2D6 */ s16 react_delay;
    /* 0x2D8 */ s32 alerted;
    /* 0x2DC */ s32 patrol_path_index;
    /* 0x2E0 */ FloranaEnemyMoby *unk_2E0;
    /* 0x2E4 */ u8 pad2E4[0x958 - 0x2E4];
    /* 0x958 */ f32 unk_958;
    /* 0x95C */ u8 pad95C[0x9D8 - 0x95C];
    /* 0x9D8 */ f32 unk_9D8;
    /* 0x9DC */ u8 pad9DC[0x9F0 - 0x9DC];
    /* 0x9F0 */ vu0_v4 unk_9F0;
    /* 0xA00 */ vu0_v4 unk_A00;
    /* 0xA10 */ vu0_v4 unk_A10;
    /* 0xA20 */ s32 timer;
    /* 0xA24 */ u8 unk_A24[8];
    /* 0xA2C */ s32 z_speed;
    /* 0xA30 */ s32 path_index;
    /* 0xA34 */ u8 padA34[4];
    /* 0xA38 */ s32 path_point;
    /* 0xA3C */ f32 move_speed;
    /* 0xA40 */ u8 padA40[4];
    /* 0xA44 */ s32 jump_cuboid_index;
    /* 0xA48 */ s32 attack_shape_group;
    /* 0xA4C */ s32 unk_A4C;
    /* 0xA50 */ s32 unk_A50;
    /* 0xA54 */ s32 path_index2;
    /* 0xA58 */ s32 unk_A58;
    /* 0xA5C */ s32 unk_A5C;
    /* 0xA60 */ s32 unk_A60;
    /* 0xA64 */ s32 moby_group;
    /* 0xA68 */ s32 unk_A68;
    /* 0xA6C */ u8 padA6C[4];
    /* 0xA70 */ s32 unk_A70;
    /* 0xA74 */ s32 home_cuboid_index;
    /* 0xA78 */ s32 unk_A78;
    /* 0xA7C */ u8 padA7C[4];
    /* 0xA80 */ struct NavGoal nav_goal;
    /* 0xB00 */ s32 area_index;
    /* 0xB04 */ s32 unk_B04;
    /* 0xB08 */ s32 area_index2;
    /* 0xB0C */ s32 cuboid_index;
    /* 0xB10 */ u8 padB10[4];
    /* 0xB14 */ u8 *unk_B14;
    /* 0xB18 */ s32 unk_B18;
    /* 0xB1C */ s32 unk_B1C;
    /* 0xB20 */ u8 padB20[4];
    /* 0xB24 */ s32 unk_B24;
};

typedef struct FloranaEnemyHitRecord {
    u8 pad0[0x18];
    s8 unk_18;
    s8 unk_19;
    u16 H1A;
    u8 pad1C[0x30 - 0x1C];
} FloranaEnemyHitRecord;

extern s32 D_001D6694_sda_00347610;
__asm__(".extern D_001D6694_sda_00347610, 4");
extern s32 hero_state_us[];
extern u8 hero_position_us[];
extern FloranaEnemyMoby *moby_array_base_l02_us;
extern Cuboid *cuboids_florana_us;
extern FloranaPathEntry *map_path_table_florana_us[];
extern f32 florana_enemy_run_speed_us;
__asm__(".extern D_L02_001DCFB0, 4");
extern f32 florana_enemy_walk_speed_us;
__asm__(".extern D_L02_001DCFB4, 4");

extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void approach_float_us(f32 *, f32, f32);
extern void approach_eased_us(f32 *, f32, void *, f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void ball_damage_us(void *, s32, void *, void *, f32);
extern s32 collision_hit_material_us(void);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern void death_list_add(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed_us(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern f32 height_above_ground(void *, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_find_waypoint(void *, void *, s32, s32, f32);
extern void nav_goal_set_moby(void *, void *, void *);
extern void nav_goal_set_point(void *, void *, void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern s32 walker_step_in_place_yaw(void *, f32);
extern void walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 walker_follow_path(void *, void *);
extern void walker_set_path(void *, void *, s32, s32);
extern s32 walker_frame_move_to(void *, void *);
extern void particle_spawn_falling_us(void *, void *, s32, s32);
extern void particle_spawn_ripple(void *, void *, s32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 florana_enemy_pre_update(void *);
extern void florana_enemy_die(void *);
extern void florana_enemy_post_update_us(void *);
extern s32 drop_ahead_check(void *);
extern void florana_enemy_projectile_trail_draw(void);
extern void florana_enemy_projectile_trail_record(void *);
extern void florana_enemy_projectile_trail_reset(void *);
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);

/*
 * Updates a Florana enemy as an AI state machine on the moby state byte, with a phase switch
 * first. Handles movement, attacks, damage, sounds and effects through many states, using helper
 * calls such as timer_tick, rand_range and moby_set_state. What it took: no pointer locals for
 * field addresses except state 37's `approach_eased_us` call, whose first and third arguments are
 * block locals (its a1 is set before the f12 move); case-local temporaries; argument order decides
 * precomputation; callees that return a value (`walker_turn_towards` returns s32) free v0
 * differently; in states 25 and 30 the ~1 mask comes before the f080 store.
 */
void florana_enemy_update_us(FloranaEnemyMoby *s) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    FloranaEnemyHitRecord e;
    FloranaEnemyVars *v;
    f32 ang;
    f32 r;
    s32 i;
    s32 j;
    s32 n;

    v = s->pv;
    if (florana_enemy_pre_update(s)) {
        moby_remove_us(s);
        return;
    }
    if (D_001D6694_sda_00347610 == 2) {
        if ((s->unk_34.b ^ 1) & 1) {
            s->collision = 0;
            s->unk_34.H = (s->unk_34.H | 0x41) & 0xEFFF;
            moby_sounds_stop(s, 1);
            v->unk_B1C = 1;
        }
        return;
    }
    if (v->unk_B1C) {
        s->unk_34.H &= 0xFFBE;
        s->unk_34.H |= s->pclass->H044 & 0x1000;
        s->collision = s->pclass->unk_10;
        v->unk_B1C = 0;
    }
    if (hero_state_us[0] == 0x74) {
        return;
    }

    switch (s->state2) {
    case 0: {
        struct Moby *m;
        struct DamageRecord *hp;
        s32 flag;
        if (moby_substate_entered(s) && v->react_delay == 0) {
            v->react_delay = rand_int_us(0, 30);
        }
        flag = 0;
        if (v->unk_A50 == -1 || (m = &moby_array_base_l02_us[v->unk_A50], hp = moby_damage_record_us(m), m == 0) ||
            m->state == 0xFE || m->state == 0xFD || (hp != 0 && hp->health <= 0.0f) ||
            point_in_shape_group(hero_position_us, v->attack_shape_group)) {
            flag = 1;
        }
        if (v->moby_group != 0xFF && moby_group_count(v->moby_group, -1, 1)) {
            flag = 0;
        }
        if (flag && v->unk_234 == 1 && timer_tick_short_us(&v->react_delay)) {
            if (v->unk_A60) {
                s->hit = 0xFF;
                moby_set_state(s, 0x18, 2);
                if (s->cur_seq != 0xE) {
                    moby_anim_blend_us(s, 0xE, 0, 6);
                }
            } else {
                if (s->cur_seq != 6) {
                    moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(6, 10));
                }
                moby_set_state(s, 8, 2);
                if (v->patrol_path_index != -1) {
                    moby_set_state(s, 0xA, -1);
                }
                if (v->path_index != -1) {
                    moby_set_state(s, 0x23, -1);
                    if (s->cur_seq != 7) {
                        moby_anim_blend_us(s, 7, 0, 10);
                    }
                    if (vec_distance_xy_us(&s->position, &map_path_table_florana_us[v->path_index][1]) > 0.5f) {
                        if (s->cur_seq != 6) {
                            moby_anim_blend_us(s, 6, 0, 10);
                        }
                        moby_set_state(s, 0x27, -1);
                    }
                }
                if (v->jump_cuboid_index != -1) {
                    moby_set_state(s, 0xB, -1);
                }
                if (v->unk_A58) {
                    v->unk_A58 = 0;
                    s->unk_34.H &= 0xFFBE;
                    s->unk_34.H |= s->pclass->H044 & 0x1000;
                    s->collision = s->pclass->unk_10;
                    if (s->cur_seq != 0xC) {
                        moby_anim_blend_us(s, 0xC, 0, 10);
                    }
                    moby_set_state(s, 0x20, -1);
                    if (v->unk_A58 == 2) {
                        moby_set_state(s, 0x21, -1);
                    }
                }
            }
        } else if (v->alerted && timer_tick_short_us(&v->react_delay) && flag) {
            if (v->unk_A60) {
                s->hit = 0xFF;
                moby_set_state(s, 0x18, 2);
                if (s->cur_seq != 0xE) {
                    moby_anim_blend_us(s, 0xE, 0, 6);
                }
            } else {
                if (s->cur_seq != 6) {
                    moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(6, 10));
                }
                moby_set_state(s, 8, 2);
                if (v->patrol_path_index != -1) {
                    moby_set_state(s, 0xA, -1);
                }
                if (v->path_index != -1) {
                    moby_set_state(s, 0x23, -1);
                    if (s->cur_seq != 7) {
                        moby_anim_blend_us(s, 7, 0, 10);
                    }
                    if (vec_distance_xy_us(&s->position, &map_path_table_florana_us[v->path_index][1]) > 0.5f) {
                        if (s->cur_seq != 6) {
                            moby_anim_blend_us(s, 6, 0, 10);
                        }
                        moby_set_state(s, 0x27, -1);
                    }
                }
                if (v->jump_cuboid_index != -1) {
                    moby_set_state(s, 0xB, -1);
                }
                if (v->unk_A58) {
                    v->unk_A58 = 0;
                    s->unk_34.H &= 0xFFBE;
                    s->unk_34.H |= s->pclass->H044 & 0x1000;
                    s->collision = s->pclass->unk_10;
                    if (s->cur_seq != 0xC) {
                        moby_anim_blend_us(s, 0xC, 0, 10);
                    }
                    moby_set_state(s, 0x20, -1);
                    if (v->unk_A58 == 2) {
                        moby_set_state(s, 0x21, -1);
                    }
                }
            }
            v->alerted = 0;
            if (v->give_up_timer < 0x12C) {
                v->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    }
    case 1:
        if (v->unk_234 == 1) {
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(6, 10));
            }
            moby_set_state(s, 8, 2);
            if (v->jump_cuboid_index != -1) {
                moby_set_state(s, 0xB, -1);
            }
            if (v->path_index != -1) {
                moby_set_state(s, 0x23, -1);
                if (s->cur_seq != 7) {
                    moby_anim_blend_us(s, 7, 0, 10);
                }
                if (vec_distance_xy_us(&s->position, &map_path_table_florana_us[v->path_index][1]) > 0.5f) {
                    if (s->cur_seq != 6) {
                        moby_anim_blend_us(s, 6, 0, 10);
                    }
                    moby_set_state(s, 0x27, -1);
                }
            }
        }
        break;
    case 4:
        s->position.z -= 0.20000002f;
        break;
    case 2:
        if (v->unk_234 != 1 && !moby_substate_entered(s) && s->state < 0x1F && rand_below_us(20) == 0) {
            if (s->cur_seq != 0) {
                moby_anim_blend_us(s, 0, 0, 10);
            }
            moby_set_state(s, 7, 1);
            if (v->unk_A78 || v->home_cuboid_index != -1) {
                if (s->cur_seq != 5) {
                    moby_anim_blend_us(s, 5, rand_below_us(2), rand_int_us(7, 15));
                }
                moby_set_state(s, 6, 0);
            }
            v->give_up_timer = rand_int_us(0x244, 0x258);
        }
        break;
    case 3: {
        s32 n;
        if (moby_substate_entered(s)) {
            v->path_index = -1;
        }
        n = enemy_knockback_update(s, v->unk_160);
        if (v->unk_B18 == 0 && v->unk_17B == 0 &&
            fabs_asm(raycast_down_height_us(&s->position, 0, s, 0.5f) - s->position.z) > 7.0f) {
            moby_play_sound_us(10, 0, s);
            v->unk_B18 = 1;
        }
        if (v->unk_B24 == 0 && v->unk_17B) {
            v->unk_B24 = 1;
            moby_play_sound_us(11, 0, s);
        }
        if (n & 1) {
            florana_enemy_die(s);
            death_list_add(s, 0, 0);
            return;
        }
        if (n & 2) {
            if (v->unk_234 == 1) {
                if (s->cur_seq != 6) {
                    moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(8, 10));
                }
                moby_set_state(s, 8, 2);
                if (v->jump_cuboid_index != -1) {
                    moby_set_state(s, 0xB, -1);
                } else if (s->class_byte) {
                    if (s->cur_seq != 0x12) {
                        moby_anim_blend_us(s, 0x12, 0, 10);
                    }
                    moby_set_state(s, 0x10, 2);
                } else if (vec_distance_xy_us(&s->position, &v->unk_220) < 8.0f) {
                    moby_set_state(s, 9, -1);
                    if (s->cur_seq != 5) {
                        moby_anim_blend_us(s, 5, 0, rand_int_us(10, 12));
                    }
                }
            } else {
                if (s->cur_seq != 0) {
                    moby_anim_blend_us(s, 0, 0, 10);
                }
                moby_set_state(s, 7, 1);
                if (v->unk_A78) {
                    if (s->cur_seq != 5) {
                        moby_anim_blend_us(s, 5, 0, 10);
                    }
                    moby_set_state(s, 6, 0);
                }
                v->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    }

    switch (s->state) {
    case 1:
        break;
    case 3: {
        FloranaPathEntry *pa;
        f32 t;
        s32 n;
        walker_step_in_place_yaw(s, s->angle);
        if (s->anim_flags & 2) {
            moby_set_state(s, 4, -1);
            if (s->cur_seq != 5) {
                moby_anim_blend_us(s, 5, 0, 10);
            }
            if (v->path_index2 != -1) {
                pa = map_path_table_florana_us[v->path_index2];
                t = vec_distance_xy_us(&s->position, &pa[1]);
                if (vec_distance_xy_us(&s->position, &pa[pa[0].path_index]) < t) {
                    walker_set_path(s, map_path_table_florana_us[v->path_index2], 0, pa[0].path_index - 1);
                } else {
                    walker_set_path(s, map_path_table_florana_us[v->path_index2], pa[0].path_index - 1, 0);
                }
                moby_set_state(s, 5, -1);
            }
        }
        break;
    }
    case 5:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
            if (v->unk_B04 && s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
        }
        if (walker_follow_path(s, map_path_table_florana_us[v->path_index2])) {
            if (s->cur_seq != rand_below_us(2) + 1) {
                moby_anim_blend_us(s, rand_below_us(2) + 1, 0, 10);
            }
            moby_set_state(s, 3, -1);
        }
        break;
    case 6: {
        if (moby_state_entered(s)) {
            a = v->unk_A00;
            nav_goal_set_point(s, &a, &v->nav_goal.waypoint);
            v->path_index = -1;
            if (v->home_cuboid_index != -1) {
                v->unk_A00 = ((Cuboid *)((u8 *)cuboids_florana_us + (v->home_cuboid_index << 7)))->position;
            }
        }
        walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        if (vec_distance_xy_us(&s->position, &v->nav_goal.waypoint) < 0.75f) {
            v->nav_goal.searched_goal = v->nav_goal.waypoint = v->nav_goal.goal;
            nav_find_waypoint(s, &v->nav_goal.waypoint, 1, 0, 6.0f);
            v->nav_goal.search_position = s->position;
            v->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy_us(&s->position, &v->nav_goal.search_position) > 4.0f) {
            v->nav_goal.searched_goal = v->nav_goal.waypoint = v->nav_goal.goal;
            nav_find_waypoint(s, &v->nav_goal.waypoint, 1, 0, 6.0f);
            v->nav_goal.search_position = s->position;
            v->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy_us(&s->position, &v->unk_A00) > 5.0f) {
            walker_step_facing_point(s, &v->nav_goal.waypoint);
        } else {
            walker_step_facing_point(s, &v->unk_A00);
        }
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->cur_seq != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->position, &v->unk_A00) <= 0.5f) {
            moby_set_state(s, 4, -1);
        }
        break;
    }
    case 4: {
        f32 ang;
        f32 r;
        if (moby_state_entered(s)) {
            ang = rand_angle_us();
            r = rand_range_us(2.0f, 5.0f);
            qzero(&v->unk_A10);
            v->unk_A10.x = fast_cos_us(ang) * r;
            v->unk_A10.y = fast_sin_us(ang) * r;
            vec_add_ab(&v->unk_A10, &v->unk_A10, &v->unk_A00);
            v->timer = rand_int_us(300, 530);
            if (v->area_index != -1 && !point_in_shape_group(&v->unk_A10, v->area_index)) {
                v->unk_A10 = v->unk_A00;
            }
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * NTSC_FRAME_TIME, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        angle_approach(&s->angle, fast_atan2_us(v->unk_A10.x - s->position.x, v->unk_A10.y - s->position.y), v->unk_A24, 0,
                          (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME);
        walker_step(s, &v->unk_A10, s->angle);
        if (vec_distance_xy_us(&s->position, &v->unk_A10) < 0.75f) {
            ang = rand_angle_us();
            r = rand_range_us(2.0f, 6.0f);
            qzero(&v->unk_A10);
            v->unk_A10.x = fast_cos_us(ang) * r;
            v->unk_A10.y = fast_sin_us(ang) * r;
            vec_add_ab(&v->unk_A10, &v->unk_A10, &v->unk_A00);
        }
        if (timer_tick_us(&v->timer)) {
            if (s->cur_seq != rand_below_us(2) + 1) {
                moby_anim_blend_us(s, rand_below_us(2) + 1, 0, 10);
            }
            moby_set_state(s, 3, -1);
        }
        break;
    }
    case 8: {
        if (moby_state_entered(s)) {
            nav_goal_set_moby(s, v->unk_230, &v->nav_goal.waypoint);
            walker_set_params(s, 0.011111111f, florana_enemy_run_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (v->unk_A5C && v->area_index2 != -1 && v->cuboid_index != -1 && point_in_shape_group(&v->unk_220, v->area_index2)) {
            moby_set_state(s, 0x1D, -1);
        }
        if (v->unk_230 != v->nav_goal.goal_moby) {
            nav_goal_set_moby(s, v->unk_230, &v->nav_goal.waypoint);
        }
        if (v->nav_goal.goal_moby != 0) {
            v->nav_goal.goal = v->nav_goal.goal_moby->position;
            a = v->nav_goal.goal_moby->position;
        } else {
            a = v->nav_goal.goal;
        }
        if (vec_distance_xy_us(&v->nav_goal.searched_goal, &a) > 1.0f) {
            v->nav_goal.searched_goal = v->nav_goal.waypoint = v->nav_goal.goal;
            nav_find_waypoint(s, &v->nav_goal.waypoint, 1, 0, 6.0f);
            v->nav_goal.search_position = s->position;
            v->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy_us(&s->position, &v->nav_goal.waypoint) < 0.75f) {
            v->nav_goal.searched_goal = v->nav_goal.waypoint = v->nav_goal.goal;
            nav_find_waypoint(s, &v->nav_goal.waypoint, 1, 0, 6.0f);
            v->nav_goal.search_position = s->position;
            v->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy_us(&s->position, &v->nav_goal.search_position) > 4.0f || v->nav_goal.stuck_frames >= 11) {
            v->nav_goal.searched_goal = v->nav_goal.waypoint = v->nav_goal.goal;
            nav_find_waypoint(s, &v->nav_goal.waypoint, 1, 0, 6.0f);
            v->nav_goal.search_position = s->position;
            v->nav_goal.stuck_frames = 0;
        }
        walker_step_facing_point(s, &v->nav_goal.waypoint);
        if (v->unk_120 < v->unk_98 * 0.8f) {
            v->nav_goal.stuck_frames++;
        }
        if (drop_ahead_check(s) == 1 &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y)) < DEG_TO_RAD(80.0f)) {
            moby_set_state(s, 0x1F, -1);
            if (s->cur_seq != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->position, &v->unk_220) < 10.0f &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y)) < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME) &&
            v->unk_A5C == 0) {
            if (coll_line_us(&s->position, &v->unk_220, 2, s, 0) == 0) {
                moby_set_state(s, 0xD, -1);
                if (s->cur_seq != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
                }
            }
            if (vec_distance_xy_us(&s->position, &v->unk_220) < 3.0f) {
                moby_set_state(s, 0x14, -1);
                if (s->cur_seq != 0x16) {
                    moby_anim_blend_us(s, 0x16, 2, 7);
                }
            }
        }
        if (v->unk_A5C && vec_distance_xy_us(&s->position, &v->unk_220) < 3.0f &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y)) < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            moby_set_state(s, 0x14, -1);
            if (s->cur_seq != 0x16) {
                moby_anim_blend_us(s, 0x16, 2, 7);
            }
        }
        break;
    }
    case 29: {
        vu0_v4 *p;
        p = &((Cuboid *)((u8 *)cuboids_florana_us + (v->cuboid_index << 7)))->position;
        if (vec_distance_xy_us(&s->position, p) > 0.75f) {
            walker_step_facing_point(s, p);
        } else {
            walker_turn_towards(s, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y));
            if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y)) < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
                moby_set_state(s, 0xD, -1);
                if (s->cur_seq != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
                }
            }
        }
        if (!point_in_shape_group(&v->unk_220, v->area_index2)) {
            moby_set_state(s, 8, -1);
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
        }
        break;
    }
    case 9: {
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        walker_step_facing_point(s, &v->unk_220);
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->cur_seq != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->position, &v->unk_220) < 3.0f &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y)) < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            moby_set_state(s, 0x14, -1);
            if (s->cur_seq != 0x16) {
                moby_anim_blend_us(s, 0x16, 2, 7);
            }
        }
        break;
    }
    case 24:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * NTSC_FRAME_TIME, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            v->unk_A8 |= 4;
            v->unk_7C = v->unk_78 = 0.7f;
            s->unk_34.H |= 0x100;
            v->unk_80 = DEG_TO_RAD(720.0f);
            v->unk_A8 |= 1;
        }
        vec_set_length_us(&a, &s->unk_C0, 4.0f);
        vec_add_ab(&a, &a, &s->position);
        walker_frame_move_to(s, &a);
        b = s->position;
        vec_set_length_us(&c, &s->unk_E0, 0.25f);
        vec_add_ab(&b, &b, &c);
        if (fabs_asm(raycast_down_height_us(&b, 0, s, 0.5f) - s->position.z) < 5.0f) {
            if (s->cur_seq != 0xF) {
                moby_anim_blend_us(s, 0xF, 0, 10);
            }
            moby_set_state(s, 0x19, -1);
        }
        break;
    case 25: {
        f32 t;
        if (moby_state_entered(s)) {
            v->unk_A8 &= ~4;
            s->unk_34.H &= 0xFEFF;
            v->unk_A8 &= ~1;
            v->unk_80 = DEG_TO_RAD(720.0f);
            s->unk_F0 = 0;
            s->unk_F4 = 0;
            s->angle = angle_add_us(s->angle, DEG_TO_RAD(180.0f));
        }
        if (moby_anim_frame_number(s) > 3.0f && s->prev_seq == 0xF) {
            c = s->position;
            vec_set_length_us(&d, &s->unk_E0, 0.25f);
            vec_add_ba(&c, &c, &d);
            t = raycast_down_height_us(&c, 0, s, 0.5f);
            a = s->position;
            approach_eased_us(&a.z, t, &v->z_speed, 0.16666667f, 2.0f, 1.5f);
            vec_sub_ab(&b, &a, &s->position);
            walker_move_by(s, &b);
        }
        if (s->anim_flags & 2) {
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 6);
            }
            moby_set_state(s, 8, -1);
        }
        break;
    }
    case 30:
        if (moby_state_entered(s) && (u32)(s->prev_state - 0x17) < 3) {
            v->unk_A8 &= ~4;
            s->unk_34.H &= 0xFEFF;
            v->unk_A8 &= ~1;
            v->unk_80 = DEG_TO_RAD(720.0f);
            s->unk_F0 = 0;
            s->unk_F4 = 0;
            s->angle = angle_add_us(s->angle, DEG_TO_RAD(180.0f));
        }
        break;
    case 11: {
        Cuboid *rec;
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.011111111f, florana_enemy_run_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        rec = (Cuboid *)((u8 *)cuboids_florana_us + (v->jump_cuboid_index << 7));
        walker_step_facing_point(s, &rec->position);
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->cur_seq != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->position, &rec->position) < 0.5f) {
            moby_set_state(s, 0xC, -1);
        }
        break;
    }
    case 12: {
        walker_turn_towards(s, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y));
        if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y)) < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            if (v->attack_shape_group == -1 && coll_line_us(&s->position, &v->unk_220, 2, s, 0) == 0) {
                moby_set_state(s, 0xD, -1);
                if (s->cur_seq != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, 6);
                }
            } else if (point_in_shape_group(&v->unk_220, v->attack_shape_group) && coll_line_us(&s->position, &v->unk_220, 2, s, 0) == 0) {
                moby_set_state(s, 0xD, -1);
                if (s->cur_seq != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, 6);
                }
                if (v->unk_A5C) {
                    v->jump_cuboid_index = -1;
                    moby_set_state(s, 8, -1);
                    if (s->cur_seq != 6) {
                        moby_anim_blend_us(s, 6, 0, 10);
                    }
                }
            } else {
                moby_set_state(s, 0x16, -1);
                if (s->cur_seq != 3) {
                    moby_anim_blend_us(s, 3, 0, 10);
                }
            }
        }
        break;
    }
    case 22: {
        if (point_in_shape_group(&v->unk_220, v->attack_shape_group) && rand_below_us(5) == 0 && coll_line_us(&s->position, &v->unk_220, 2, s, 0) == 0) {
            moby_set_state(s, 0xD, -1);
            if (s->cur_seq != 0x11) {
                moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
            }
            if (v->unk_A5C) {
                v->jump_cuboid_index = -1;
                moby_set_state(s, 8, -1);
                if (s->cur_seq != 6) {
                    moby_anim_blend_us(s, 6, 0, 10);
                }
            }
        }
        a = s->position;
        a.z += v->unk_40;
        if (v->attack_shape_group == -1 && coll_line_us(&a, &v->unk_220, 2, s, 0) == 0) {
            moby_set_state(s, 0xD, -1);
            if (s->cur_seq != 0x11) {
                moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
            }
            if (v->unk_A5C) {
                v->jump_cuboid_index = -1;
                moby_set_state(s, 8, -1);
                if (s->cur_seq != 6) {
                    moby_anim_blend_us(s, 6, 0, 10);
                }
            }
        }
        break;
    }
    case 10:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.011111111f, florana_enemy_run_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (walker_follow_path_by_index(s, v->patrol_path_index) ||
            (vec_distance_xy_us(&s->position, &v->unk_220) < 10.0f && v->unk_A5C == 0 && v->unk_A68 == 0) ||
            (v->unk_A5C && vec_distance_xy_us(&s->position, &v->unk_220) < 4.0f && v->unk_A68 == 0)) {
            moby_set_state(s, 8, -1);
        }
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->cur_seq != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        break;
    case 13: {
        FloranaThrownVars *ch;
        if (anim_frame_reached_us(s, 18.0f) && s->prev_seq == 0x11) {
            ch = (FloranaThrownVars *)v->unk_2E0->pv;
            s->class_byte = 1;
            v->unk_2E0->state = 0;
            moby_joint_matrix_us(s, 0, &a);
            ch->unk_14 = 0.25f;
            if (vec_distance_xy_us(&s->position, &v->unk_220) < 6.0f) {
                ch->unk_14 = 0.32f;
            }
            ch->unk_00 = b;
            ch->unk_30 = v->unk_220;
            ch->unk_20 = v->unk_230;
            vec_set_length_us(ch, ch, -1.0f);
            vec_set_length_us(ch, ch, 0.4166667f);
            v->unk_2E0->unk_34.H &= 0xFFFD;
            v->unk_2E0->unk_34.H &= 0xFFFB;
        }
        if (anim_frame_reached_us(s, 23.0f)) {
            if (s->cur_seq != 0x13) {
                moby_anim_blend_us(s, 0x13, 0, 10);
            }
            moby_set_state(s, 0x11, -1);
            if (rand_below_us(2)) {
                if (s->cur_seq != 0x14) {
                    moby_anim_blend_us(s, 0x14, 0, 10);
                }
                moby_set_state(s, 0x12, -1);
            }
            if (v->unk_A70) {
                if (s->cur_seq != 0x12) {
                    moby_anim_blend_us(s, 0x12, 0, 10);
                }
                moby_set_state(s, 0x10, -1);
            }
        }
        break;
    }
    case 17: {
        struct Moby *m;
        f32 t;
        walker_set_params(s, 0.0044444446f, NTSC_FRAME_TIME, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        m = v->unk_2E0;
        t = angle_sub_us(fast_atan2_us(m->position.x - s->position.x, m->position.y - s->position.y), s->angle) * 0.5f;
        v->unk_958 = v->unk_9D8 = t;
        a = s->unk_D0;
        vec_set_length_us(&a, &a, 5.0f);
        vec_add_ab(&a, &a, &s->position);
        walker_step_with_params(s, &a, 0x10, fast_atan2_us(a.x - s->position.x, a.y - s->position.y), -1.0f, -1.0f, -1.0f);
        if (s->class_byte == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->cur_seq != 0x15) {
                moby_anim_blend_us(s, 0x15, 1, 3);
            }
            v->unk_2E0->unk_34.H |= 2;
        }
        break;
    }
    case 18: {
        struct Moby *m;
        f32 t;
        walker_set_params(s, 0.0044444446f, NTSC_FRAME_TIME, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        m = v->unk_2E0;
        t = angle_sub_us(fast_atan2_us(m->position.x - s->position.x, m->position.y - s->position.y), s->angle) * 0.5f;
        v->unk_958 = v->unk_9D8 = t;
        a = s->unk_D0;
        vec_set_length_us(&a, &a, -5.0f);
        vec_add_ab(&a, &a, &s->position);
        walker_step_with_params(s, &a, 0x10, fast_atan2_us(a.x - s->position.x, a.y - s->position.y), -1.0f, -1.0f, -1.0f);
        if (s->class_byte == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->cur_seq != 0x15) {
                moby_anim_blend_us(s, 0x15, 1, 3);
            }
            v->unk_2E0->unk_34.H |= 2;
        }
        break;
    }
    case 14: {
        f32 ang;
        f32 r;
        if (moby_state_entered(s)) {
            ang = rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            ang = angle_add_us(angle_add_us(s->angle, DEG_TO_RAD(180.0f)), ang);
            r = rand_range_us(7.0f, 8.0f);
            qzero(&v->unk_9F0);
            v->unk_9F0.x = fast_cos_us(ang) * r;
            v->unk_9F0.y = fast_sin_us(ang) * r;
            vec_add_ab(&v->unk_9F0, &s->position, &v->unk_9F0);
        }
        walker_step_facing_point(s, &v->unk_9F0);
        if (vec_distance_xy_us(&s->position, &v->unk_9F0) < 1.0f ||
            (v->unk_2E0->state == 1 && vec_distance_xy_us(&s->position, &v->unk_2E0->position) < 12.0f)) {
            moby_set_state(s, 0xF, -1);
        }
        break;
    }
    case 15: {
        struct Moby *m;
        m = v->unk_2E0;
        walker_turn_towards(s, fast_atan2_us(m->position.x - s->position.x, m->position.y - s->position.y));
        if (angle_between_us(s->angle, fast_atan2_us(v->unk_2E0->position.x - s->position.x, v->unk_2E0->position.y - s->position.y)) < DEG_TO_RAD(35.0f)) {
            moby_set_state(s, 0x10, -1);
            if (s->cur_seq != 0x12) {
                moby_anim_blend_us(s, 0x12, 0, 10);
            }
        }
        break;
    }
    case 16: {
        struct Moby *m;
        f32 t;
        m = v->unk_2E0;
        t = angle_sub_us(fast_atan2_us(m->position.x - s->position.x, m->position.y - s->position.y), s->angle) * 0.5f;
        v->unk_958 = v->unk_9D8 = t;
        if (s->class_byte == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->cur_seq != 0x15) {
                moby_anim_blend_us(s, 0x15, 1, 3);
            }
            v->unk_2E0->unk_34.H |= 2;
        }
        break;
    }
    case 19:
        florana_enemy_projectile_trail_record(v->unk_2E0);
        draw_callback2_add(florana_enemy_projectile_trail_draw, v->unk_2E0);
        moby_attach_to_joint(s, v->unk_2E0, 0, 0);
        if (anim_frame_reached_us(s, 27.0f) && s->prev_seq == 0x15) {
            moby_set_state(s, 8, -1);
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (v->jump_cuboid_index != -1) {
                if (vec_distance_xy_us(&s->position, &((Cuboid *)((u8 *)cuboids_florana_us + (v->jump_cuboid_index << 7)))->position) > 5.0f) {
                    if (s->cur_seq != 6) {
                        moby_anim_blend_us(s, 6, 0, 10);
                    }
                    moby_set_state(s, 0xB, -1);
                } else {
                    moby_set_state(s, 0xD, -1);
                    if (s->cur_seq != 0x11) {
                        moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
                    }
                }
            }
            florana_enemy_projectile_trail_reset(v->unk_2E0);
        }
        break;
    case 20:
        if (s->anim_flags & 2) {
            if (s->cur_seq != 4) {
                moby_anim_blend_us(s, 4, 0, 10);
            }
            moby_set_state(s, 0x1C, -1);
        }
        if (moby_anim_frame_number(s) > 15.0f) {
            moby_point_position_us(v->unk_2E0, 0, &a);
            vec_set_length_us(&b, &s->unk_C0, 0.5f);
            vec_scale_us(&b, &b, 2.0f);
            b.w = 5627.925f;
            if (v->unk_5F == 0) {
                damage_info_fill(&e, s, 1, v->unk_44, &b);
            } else {
                damage_info_fill(&e, s, 0x10001, v->unk_44, &b);
            }
            e.unk_19 = 1;
            e.H1A = s->HAA;
            e.unk_18 = 0;
            ball_damage_us(&a, 0, s, &e, 0.6f);
        }
        break;
    case 28:
        if (s->anim_flags & 2) {
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            moby_set_state(s, 8, -1);
        }
        break;
    case 31: {
        f32 t;
        if (moby_state_entered(s)) {
            v->unk_A10.z = s->position.z;
        }
        if (s->prev_seq == 0xC) {
            t = moby_anim_frame_number(s);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length_us(&c, &s->unk_C0, 0.21875f);
                vec_add_ba(&a, &s->position, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased_us(&a.z, v->unk_A10.z + 1.5f, &v->z_speed, 0.1875f, 0.375f, 0.1875f);
            }
            if (t == 16.0f) {
                v->z_speed = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased_us(&a.z, raycast_down_height_us(&s->position, 0, 0, 0.5f), &v->z_speed, 0.03125f, 0.375f, 0.28125f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &s->position);
                walker_move_by(s, &b);
            }
        }
        if (s->anim_flags & 2) {
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (s->prev_state == 0xA) {
                moby_set_state(s, 0xA, -1);
            } else if (s->prev_state == 0xB) {
                moby_set_state(s, 0xB, -1);
            } else {
                moby_set_state(s, 8, -1);
            }
            if (s->prev_state == 6 || s->state2 == 0) {
                moby_set_state(s, 6, -1);
                if (s->cur_seq != 5) {
                    moby_anim_blend_us(s, 5, 0, 10);
                }
            }
        }
        break;
    }
    case 32: {
        f32 t;
        if (moby_state_entered(s)) {
            v->unk_A10.z = s->position.z;
        }
        if (s->prev_seq == 0xC) {
            t = moby_anim_frame_number(s);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length_us(&c, &s->unk_C0, 0.21875f);
                vec_add_ba(&a, &s->position, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased_us(&a.z, v->unk_A10.z + 1.5f + 3.0f, &v->z_speed, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                v->z_speed = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased_us(&a.z, raycast_down_height_us(&s->position, 0, 0, 0.5f), &v->z_speed, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &s->position);
                walker_move_by(s, &b);
            }
        }
        if (s->anim_flags & 2) {
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (s->prev_state == 0xA) {
                moby_set_state(s, 0xA, -1);
            } else if (s->prev_state == 0xB) {
                moby_set_state(s, 0xB, -1);
            } else {
                moby_set_state(s, 8, -1);
            }
        }
        break;
    }
    case 33: {
        f32 t;
        if (moby_state_entered(s)) {
            v->unk_A10.z = s->position.z;
        }
        if (s->prev_seq == 0xC) {
            t = moby_anim_frame_number(s);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length_us(&c, &s->unk_C0, 0.21875f);
                vec_add_ba(&a, &s->position, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased_us(&a.z, v->unk_A10.z + 1.5f, &v->z_speed, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                v->z_speed = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased_us(&a.z, raycast_down_height_us(&s->position, 0, 0, 0.5f), &v->z_speed, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &s->position);
                walker_move_by(s, &b);
            }
        }
        if (s->anim_flags & 2) {
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (s->prev_state == 0xA) {
                moby_set_state(s, 0xA, -1);
            } else if (s->prev_state == 0xB) {
                moby_set_state(s, 0xB, -1);
            } else {
                moby_set_state(s, 8, -1);
            }
        }
        break;
    }
    case 35: {
        FloranaPathEntry *pa;
        if (moby_anim_frame_number(s) > 5.0f && s->prev_seq == 7) {
            pa = map_path_table_florana_us[v->path_index];
            approach_float_us(&s->position.z, pa[1].goal.z - 3.75f, 0.33333334f);
            walker_turn_towards(s, fast_atan2_us(pa[2].goal.x - s->position.x, pa[2].goal.y - s->position.y));
        }
        if (s->anim_flags & 2) {
            v->path_point = 0;
            moby_set_state(s, 0x24, -1);
            if (s->cur_seq != 8) {
                moby_anim_blend_us(s, 8, 0, 10);
            }
            v->move_speed = 0.06666667f;
        }
        break;
    }
    case 36: {
        FloranaPathEntry *pa;
        ball_damage_pushed(s, &s->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        pa = map_path_table_florana_us[v->path_index];
        b = s->position;
        b.z += 4.5f;
        vec_sub_ba(&a, &pa[v->path_point + 2], &pa[v->path_point + 1]);
        vec_set_length_us(&a, &a, v->move_speed);
        vec_add_ba(&s->position, &a, &s->position);
        v->move_speed += 0.0016666667f;
        if (v->move_speed > 0.23333335f) {
            v->move_speed = 0.23333335f;
        }
        vec_distance_xy_us(&s->position, &pa[v->path_point + 2]);
        if (vec_distance_xy_us(&s->position, &pa[v->path_point + 2]) < 0.25f) {
            v->path_point++;
            if (v->path_point >= pa[0].path_index - 1) {
                moby_set_state(s, 0x25, -1);
                if (s->cur_seq != 0xB) {
                    moby_anim_blend_us(s, 0xB, 0, 4);
                }
                raycast_down_height_us(&s->position, 0, 0, 0.5f);
            }
        }
        break;
    }
    case 37: {
        if (moby_state_entered(s)) {
            v->z_speed = 0;
        }
        ball_damage_pushed(s, &s->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (moby_anim_frame_number(s) < 16.0f || s->prev_seq != 0xB) {
            {f32 *z = &s->position.z; void *p = &v->z_speed; approach_eased_us(z, raycast_down_height_us(&s->position, 0, 0, 0.5f), p, 0.0055555557f, 0.010833333f, 0.35000002f);}
            a.x = fast_cos_us(s->angle) * v->move_speed;
            a.y = fast_sin_us(s->angle) * v->move_speed;
            a.z = 0.0f;
            v->move_speed -= 0.0016666667f;
            vec_add_ba(&s->position, &a, &s->position);
        }
        anim_frame_reached_us(s, 10.0f);
        if (anim_frame_reached_us(s, 18.0f) && s->prev_seq == 0xB) {
            v->path_index = -1;
            moby_set_state(s, 8, -1);
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 6);
            }
            if (v->patrol_path_index != -1) {
                moby_set_state(s, 0xA, -1);
            }
            if (v->unk_A4C == -1) {
                if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->position.x, v->unk_220.y - s->position.y)) < DEG_TO_RAD(20.0f) &&
                    v->unk_A5C == 0 && coll_line_us(&s->position, &v->unk_220, 2, s, 0) == 0) {
                    if (s->cur_seq != 0x11) {
                        moby_anim_blend_us(s, 0x11, 0, 6);
                    }
                    moby_set_state(s, 0xD, -1);
                }
            } else {
                moby_set_state(s, 0x27, -1);
                v->path_index = v->unk_A4C;
            }
        }
        break;
    }
    case 40: {
        ball_damage_pushed(s, &s->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        approach_float_us(&s->position.z, raycast_down_height_us(&s->position, 0, 0, 0.5f), 0.5833334f);
        a.x = fast_cos_us(s->angle) * v->move_speed;
        a.y = fast_sin_us(s->angle) * v->move_speed;
        a.z = 0.0f;
        vec_add_ba(&s->position, &a, &s->position);
        if (abs_asm(s->position.z - raycast_down_height_us(&s->position, 0, 0, 0.5f) < 0.1f)) {
            if (s->cur_seq != 0xB) {
                moby_anim_blend_us(s, 0xB, 0, 3);
            }
            moby_set_state(s, 0x26, -1);
        }
        break;
    }
    case 38: {
        ball_damage_pushed(s, &s->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (moby_anim_frame_number(s) < 5.0f || s->prev_seq != 0xB) {
            approach_float_us(&s->position.z, raycast_down_height_us(&s->position, 0, 0, 0.5f), 0.13333334f);
            a.x = fast_cos_us(s->angle) * v->move_speed;
            a.y = fast_sin_us(s->angle) * v->move_speed;
            a.z = 0.0f;
            vec_add_ba(&s->position, &a, &s->position);
        }
        if (s->anim_flags & 2) {
            moby_set_state(s, 8, -1);
            if (s->cur_seq != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (v->patrol_path_index != -1) {
                moby_set_state(s, 0xA, -1);
            }
            if (v->unk_A4C != -1) {
                moby_set_state(s, 0x27, -1);
                v->path_index = v->unk_A4C;
            }
        }
        break;
    }
    case 39: {
        vu0_v4 *p;
        p = &map_path_table_florana_us[v->path_index][1].goal;
        walker_step_facing_point(s, p);
        if (vec_distance_xy_us(&s->position, p) <= v->unk_A4) {
            v->unk_A4C = -1;
            moby_set_state(s, 0x23, -1);
            if (s->cur_seq != 7) {
                moby_anim_blend_us(s, 7, 0, 10);
            }
        }
        break;
    }
    }

    if ((u32)(s->state - 0x20) >= 2 && height_above_ground(&s->position, 0, 0) < 0.1f && s->state2 != 4 && s->state2 != 3 &&
        (collision_hit_material_us() == 0 || collision_hit_material_us() == 1)) {
        moby_set_state(s, 0x1B, 4);
        if (s->cur_seq != 0xA) {
            moby_anim_blend_us(s, 0xA, 0, 6);
        }
        a = s->position;
        fx_ring_spawn_level(&a, 3, 3.25f, 1.025f);
        for (i = 0; i < 3; i++) {
            b.x = s->position.x + rand_range_us(-0.3f, 0.3f);
            b.y = s->position.y + rand_range_us(-0.3f, 0.3f);
            b.z = s->position.z;
            particle_spawn_ripple(&b, &s->position.z, -1, rand_range_us(0.5f, 0.75f), 5250.0f);
        }
        for (j = 0; j < 16; j++) {
            ang = rand_angle_us();
            r = rand_range_us(0.0f, 0.050000004f);
            b.x = fast_cos_us(ang) * r;
            b.y = fast_sin_us(ang) * r;
            b.z = rand_range_us(0.050000004f, 0.13333334f);
            c.x = s->position.x + b.x * 8.0f;
            c.y = s->position.y + b.x * 8.0f;
            c.z = s->position.z - rand_range_us(0.0f, 0.2f);
            n = rand_below_us(2);
            particle_spawn_falling_us(&c, &b, n, rand_int_us(90, 120));
        }
    }
    florana_enemy_post_update_us(s);
}
/* localdecomp:end func_L02_00347610 */
