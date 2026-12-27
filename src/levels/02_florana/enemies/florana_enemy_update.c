#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/variants/levels/02_florana/enemies/florana_enemy_update.h"
#include "pvars/florana.h"
#include "structs/moby.h"
#include "structs/florana_records.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"
#include "structs/cuboid.h"
#include "structs/enemy.h"

/* localdecomp:start func_L02_003484D8 */
/*
 * Florana enemy update (an AI state machine on the moby state byte +0x20 with a phase switch on
 * +0x95 first), 15,032 bytes, one place (level 02). No rac1/rac2/rac4 twin; written from retail.
 * Needs -mvu0-use-vf0-vf2 on this file's line (vec_add/vec_sub/qzero/fabs_asm/abs_asm from
 * include/vu0.h). State 40's ground test is the game's integer abs (abs_asm: retail's blezl/neg
 * pair) applied to the comparison, (pos.z - ground < 0.1f), as the original wrote it.
 */
#include "structs/shared_gameplay_records.h"
#include "vu0.h"


typedef struct FloranaEnemyMoby FloranaEnemyMoby;
typedef struct FloranaEnemyVarsLocal FloranaEnemyVars;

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
    /* 0x068 */ FloranaEnemyVars *pvar;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 previous_state;
    /* 0x095 */ u8 substate;
    /* 0x096 */ u8 pad96[2];
    /* 0x098 */ s32 collision;
    /* 0x09C */ u8 pad9C[0xA8 - 0x9C];
    /* 0x0A8 */ u8 hit;
    /* 0x0A9 */ u8 padA9;
    /* 0x0AA */ u16 oclass;
    /* 0x0AC */ u8 padAC[0xBC - 0xAC];
    /* 0x0BC */ u8 class_byte;
    /* 0x0BD */ u8 padBD[3];
    /* 0x0C0 */ vu0_v4 matrix;
    /* 0x0D0 */ vu0_v4 unk_D0;
    /* 0x0E0 */ vu0_v4 unk_E0;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ f32 rotation_z;
    /* 0x0FC */ u8 padFC[4];
};

typedef struct FloranaThrownVars {
    vu0_v4 unk_00;
    u8 pad10[4];
    f32 unk_14;
    u8 pad18[8];
    FloranaEnemyMoby *target;
    u8 pad24[0x30 - 0x24];
    vu0_v4 target_position;
} FloranaThrownVars;


struct FloranaEnemyVarsLocal {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x90];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 pad2D4[2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ FloranaEnemyMoby *held_moby;
    /* 0x2E4 */ u8 pad2E4[0x958 - 0x2E4];
    /* 0x958 */ f32 unk_958;
    /* 0x95C */ u8 pad95C[0x9D8 - 0x95C];
    /* 0x9D8 */ f32 unk_9D8;
    /* 0x9DC */ u8 pad9DC[0x9F0 - 0x9DC];
    /* 0x9F0 */ vu0_v4 unk_9F0;
    /* 0xA00 */ vu0_v4 home;
    /* 0xA10 */ vu0_v4 unk_A10;
    /* 0xA20 */ s32 unk_A20;
    /* 0xA24 */ u8 unk_A24[8];
    /* 0xA2C */ s32 unk_A2C;
    /* 0xA30 */ s32 map_path_index;
    /* 0xA34 */ u8 padA34[4];
    /* 0xA38 */ s32 unk_A38;
    /* 0xA3C */ f32 unk_A3C;
    /* 0xA40 */ u8 padA40[4];
    /* 0xA44 */ s32 unk_A44;
    /* 0xA48 */ s32 unk_A48;
    /* 0xA4C */ s32 map_path_index2;
    /* 0xA50 */ s32 unk_A50;
    /* 0xA54 */ s32 path_index;
    /* 0xA58 */ s32 unk_A58;
    /* 0xA5C */ s32 unk_A5C;
    /* 0xA60 */ s32 unk_A60;
    /* 0xA64 */ s32 unk_A64;
    /* 0xA68 */ s32 unk_A68;
    /* 0xA6C */ u8 padA6C[4];
    /* 0xA70 */ s32 unk_A70;
    /* 0xA74 */ s32 unk_A74;
    /* 0xA78 */ s32 unk_A78;
    /* 0xA7C */ u8 padA7C[4];
    /* 0xA80 */ struct NavGoal nav_goal;
    /* 0xB00 */ s32 unk_B00;
    /* 0xB04 */ s32 unk_B04;
    /* 0xB08 */ s32 unk_B08;
    /* 0xB0C */ s32 unk_B0C;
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

extern s32 game_mode_current;
__asm__(".extern D_001D6694_sda, 4");
extern s32 hero_state[];
extern u8 hero_position[];
extern FloranaEnemyMoby *moby_array;
extern Cuboid *cuboids;
extern FloranaPathEntry *map_path_table[];
extern f32 florana_enemy_run_speed;
__asm__(".extern D_L02_001DCF70, 4");
extern f32 florana_enemy_walk_speed;
__asm__(".extern D_L02_001DCF74, 4");

extern struct DamageRecord *moby_damage_record(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void approach_float(f32 *, f32, f32);
extern void approach_eased(f32 *, f32, void *, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern s32 collision_hit_material(void);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern void death_list_add(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern s32 anim_frame_reached(void *, f32);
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
extern void particle_spawn_falling(void *, void *, s32, s32);
extern void particle_spawn_ripple(void *, void *, s32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 florana_enemy_pre_update(void *);
extern void florana_enemy_die(struct Moby *);
extern void florana_enemy_post_update(struct Moby *);
extern s32 drop_ahead_check(void *);
extern void florana_enemy_projectile_trail_draw(void);
extern void florana_enemy_projectile_trail_record(void *);
extern void florana_enemy_projectile_trail_reset(void *);
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);

/*
 * Update of the enemy of Florana: it waits, walks to its target, attacks, and is knocked back or
 * killed. What it took: no pointer locals for field addresses except state 37's `approach_eased`
 * call, whose first and third arguments are block locals (its a1 is set before the f12 move);
 * case-local temporaries; argument order decides precomputation; callees that return a value
 * (`walker_turn_towards` returns s32) free v0 differently; in states 25 and 30 the ~1 mask comes
 * before the f080 store.
 */
void florana_enemy_update(FloranaEnemyMoby *moby) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    FloranaEnemyHitRecord hit;
    FloranaEnemyVars *pvars;
    f32 angle;
    f32 distance;
    s32 i;
    s32 j;
    s32 n;

    pvars = moby->pvar;
    if (florana_enemy_pre_update(moby)) {
        moby_remove(moby);
        return;
    }
    if (game_mode_current == 2) {
        if ((moby->unk_34.b ^ 1) & 1) {
            moby->collision = 0;
            moby->unk_34.H = (moby->unk_34.H | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->unk_B1C = 1;
        }
        return;
    }
    if (pvars->unk_B1C) {
        moby->unk_34.H &= 0xFFBE;
        moby->unk_34.H |= moby->pclass->H044 & 0x1000;
        moby->collision = moby->pclass->unk_10;
        pvars->unk_B1C = 0;
    }
    if (hero_state[0] == 0x74) {
        return;
    }

    /* First the substate (+0x95) decides whether to leave the current behavior; the second
       switch, on the state (+0x20), then runs that behavior. */
    switch (moby->substate) {
    case 0: {
        struct Moby *m;
        struct DamageRecord *health;
        s32 wake;
        if (moby_substate_entered(moby) && pvars->unk_2D6 == 0) {
            pvars->unk_2D6 = (rand_int(0, 30) * 5 + 2) / 6;
        }
        wake = 0;
        if (pvars->unk_A50 == -1 || (m = &moby_array[pvars->unk_A50], health = moby_damage_record(m), m == 0) ||
            m->state == 0xFE || m->state == 0xFD || (health != 0 && health->health <= 0.0f) ||
            point_in_shape_group(hero_position, pvars->unk_A48)) {
            wake = 1;
        }
        if (pvars->unk_A64 != 0xFF && moby_group_count(pvars->unk_A64, -1, 1)) {
            wake = 0;
        }
        if (wake && pvars->target_info.valid == 1 && timer_tick_short(&pvars->unk_2D6)) {
            if (pvars->unk_A60) {
                moby->hit = 0xFF;
                moby_set_state(moby, 0x18, 2);
                if (moby->cur_seq != 0xE) {
                    moby_anim_blend(moby, 0xE, 0, 5);
                }
            } else {
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, rand_int(0, 5), (rand_int(6, 10) * 5 + 2) / 6);
                }
                moby_set_state(moby, 8, 2);
                if (pvars->unk_2DC != -1) {
                    moby_set_state(moby, 0xA, -1);
                }
                if (pvars->map_path_index != -1) {
                    moby_set_state(moby, 0x23, -1);
                    if (moby->cur_seq != 7) {
                        moby_anim_blend(moby, 7, 0, 8);
                    }
                    if (vec_distance_xy(&moby->position, &map_path_table[pvars->map_path_index][1]) > 0.5f) {
                        if (moby->cur_seq != 6) {
                            moby_anim_blend(moby, 6, 0, 8);
                        }
                        moby_set_state(moby, 0x27, -1);
                    }
                }
                if (pvars->unk_A44 != -1) {
                    moby_set_state(moby, 0xB, -1);
                }
                if (pvars->unk_A58) {
                    pvars->unk_A58 = 0;
                    moby->unk_34.H &= 0xFFBE;
                    moby->unk_34.H |= moby->pclass->H044 & 0x1000;
                    moby->collision = moby->pclass->unk_10;
                    if (moby->cur_seq != 0xC) {
                        moby_anim_blend(moby, 0xC, 0, 8);
                    }
                    moby_set_state(moby, 0x20, -1);
                    if (pvars->unk_A58 == 2) {
                        moby_set_state(moby, 0x21, -1);
                    }
                }
            }
        } else if (pvars->unk_2D8 && timer_tick_short(&pvars->unk_2D6) && wake) {
            if (pvars->unk_A60) {
                moby->hit = 0xFF;
                moby_set_state(moby, 0x18, 2);
                if (moby->cur_seq != 0xE) {
                    moby_anim_blend(moby, 0xE, 0, 5);
                }
            } else {
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, rand_int(0, 5), (rand_int(6, 10) * 5 + 2) / 6);
                }
                moby_set_state(moby, 8, 2);
                if (pvars->unk_2DC != -1) {
                    moby_set_state(moby, 0xA, -1);
                }
                if (pvars->map_path_index != -1) {
                    moby_set_state(moby, 0x23, -1);
                    if (moby->cur_seq != 7) {
                        moby_anim_blend(moby, 7, 0, 8);
                    }
                    if (vec_distance_xy(&moby->position, &map_path_table[pvars->map_path_index][1]) > 0.5f) {
                        if (moby->cur_seq != 6) {
                            moby_anim_blend(moby, 6, 0, 8);
                        }
                        moby_set_state(moby, 0x27, -1);
                    }
                }
                if (pvars->unk_A44 != -1) {
                    moby_set_state(moby, 0xB, -1);
                }
                if (pvars->unk_A58) {
                    pvars->unk_A58 = 0;
                    moby->unk_34.H &= 0xFFBE;
                    moby->unk_34.H |= moby->pclass->H044 & 0x1000;
                    moby->collision = moby->pclass->unk_10;
                    if (moby->cur_seq != 0xC) {
                        moby_anim_blend(moby, 0xC, 0, 8);
                    }
                    moby_set_state(moby, 0x20, -1);
                    if (pvars->unk_A58 == 2) {
                        moby_set_state(moby, 0x21, -1);
                    }
                }
            }
            pvars->unk_2D8 = 0;
            if (pvars->unk_2D0 < 0xFA) {
                pvars->unk_2D0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 1:
        if (pvars->target_info.valid == 1) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, rand_int(0, 5), (rand_int(6, 10) * 5 + 2) / 6);
            }
            moby_set_state(moby, 8, 2);
            if (pvars->unk_A44 != -1) {
                moby_set_state(moby, 0xB, -1);
            }
            if (pvars->map_path_index != -1) {
                moby_set_state(moby, 0x23, -1);
                if (moby->cur_seq != 7) {
                    moby_anim_blend(moby, 7, 0, 8);
                }
                if (vec_distance_xy(&moby->position, &map_path_table[pvars->map_path_index][1]) > 0.5f) {
                    if (moby->cur_seq != 6) {
                        moby_anim_blend(moby, 6, 0, 8);
                    }
                    moby_set_state(moby, 0x27, -1);
                }
            }
        }
        break;
    case 4:
        moby->position.z -= 0.24000001f;
        break;
    case 2:
        if (pvars->target_info.valid != 1 && !moby_substate_entered(moby) && moby->state < 0x1F && rand_below(20) == 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 7, 1);
            if (pvars->unk_A78 || pvars->unk_A74 != -1) {
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, rand_below(2), (rand_int(7, 15) * 5 + 2) / 6);
                }
                moby_set_state(moby, 6, 0);
            }
            pvars->unk_2D0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3: {
        s32 n;
        if (moby_substate_entered(moby)) {
            pvars->map_path_index = -1;
        }
        n = enemy_knockback_update(moby, &pvars->reaction.pulse.timer);
        if (pvars->unk_B18 == 0 && pvars->reaction.contact_age == 0 &&
            fabs_asm(raycast_down_height_front(&moby->position, 0, moby, 0.5f) - moby->position.z) > 7.0f) {
            moby_play_sound(10, 0, moby);
            pvars->unk_B18 = 1;
        }
        if (pvars->unk_B24 == 0 && pvars->reaction.contact_age) {
            pvars->unk_B24 = 1;
            moby_play_sound(11, 0, moby);
        }
        if (n & 1) {
            florana_enemy_die(moby);
            death_list_add(moby, 0, 0);
            return;
        }
        if (n & 2) {
            if (pvars->target_info.valid == 1) {
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, rand_int(0, 5), (rand_int(8, 10) * 5 + 2) / 6);
                }
                moby_set_state(moby, 8, 2);
                if (pvars->unk_A44 != -1) {
                    moby_set_state(moby, 0xB, -1);
                } else if (moby->class_byte) {
                    if (moby->cur_seq != 0x12) {
                        moby_anim_blend(moby, 0x12, 0, 8);
                    }
                    moby_set_state(moby, 0x10, 2);
                } else if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 8.0f) {
                    moby_set_state(moby, 9, -1);
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, (rand_int(10, 12) * 5 + 2) / 6);
                    }
                }
            } else {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
                moby_set_state(moby, 7, 1);
                if (pvars->unk_A78) {
                    if (moby->cur_seq != 5) {
                        moby_anim_blend(moby, 5, 0, 8);
                    }
                    moby_set_state(moby, 6, 0);
                }
                pvars->unk_2D0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case 1:
        break;
    case 3: {
        FloranaPathEntry *path;
        f32 t;
        s32 n;
        walker_step_in_place_yaw(moby, moby->rotation_z);
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, 0, 8);
            }
            if (pvars->path_index != -1) {
                path = map_path_table[pvars->path_index];
                t = vec_distance_xy(&moby->position, &path[1]);
                if (vec_distance_xy(&moby->position, &path[path[0].path_index]) < t) {
                    walker_set_path(moby, map_path_table[pvars->path_index], 0, path[0].path_index - 1);
                } else {
                    walker_set_path(moby, map_path_table[pvars->path_index], path[0].path_index - 1, 0);
                }
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    }
    case 5:
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.0064000003f, florana_enemy_walk_speed * 0.020000001f, 0.010053097f, 0.50265485f);
            if (pvars->unk_B04 && moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        if (walker_follow_path(moby, map_path_table[pvars->path_index])) {
            if (moby->cur_seq != rand_below(2) + 1) {
                moby_anim_blend(moby, rand_below(2) + 1, 0, 8);
            }
            moby_set_state(moby, 3, -1);
        }
        break;
    case 6: {
        if (moby_state_entered(moby)) {
            a = pvars->home;
            nav_goal_set_point(moby, &a, &pvars->nav_goal.waypoint);
            pvars->map_path_index = -1;
            if (pvars->unk_A74 != -1) {
                pvars->home = ((Cuboid *)((u8 *)cuboids + (pvars->unk_A74 << 7)))->position;
            }
        }
        walker_set_params(moby, 0.0064000003f, florana_enemy_walk_speed * 0.020000001f, 0.0050265486f, 0.50265485f);
        if (vec_distance_xy(&moby->position, &pvars->nav_goal.waypoint) < 0.75f) {
            pvars->nav_goal.searched_goal = pvars->nav_goal.waypoint = pvars->nav_goal.goal;
            nav_find_waypoint(moby, &pvars->nav_goal.waypoint, 1, 0, 6.0f);
            pvars->nav_goal.search_position = moby->position;
            pvars->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy(&moby->position, &pvars->nav_goal.search_position) > 4.0f) {
            pvars->nav_goal.searched_goal = pvars->nav_goal.waypoint = pvars->nav_goal.goal;
            nav_find_waypoint(moby, &pvars->nav_goal.waypoint, 1, 0, 6.0f);
            pvars->nav_goal.search_position = moby->position;
            pvars->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy(&moby->position, &pvars->home) > 5.0f) {
            walker_step_facing_point(moby, &pvars->nav_goal.waypoint);
        } else {
            walker_step_facing_point(moby, &pvars->home);
        }
        if (drop_ahead_check(moby) == 1) {
            moby_set_state(moby, 0x1F, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 5, 5);
            }
        }
        if (vec_distance_xy(&moby->position, &pvars->home) <= 0.5f) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 4: {
        f32 angle;
        f32 distance;
        if (moby_state_entered(moby)) {
            angle = rand_angle();
            distance = rand_range(2.0f, 5.0f);
            qzero(&pvars->unk_A10);
            pvars->unk_A10.x = fast_cos(angle) * distance;
            pvars->unk_A10.y = fast_sin(angle) * distance;
            vec_add_ab(&pvars->unk_A10, &pvars->unk_A10, &pvars->home);
            pvars->unk_A20 = rand_int(300, 530);
            if (pvars->unk_B00 != -1 && !point_in_shape_group(&pvars->unk_A10, pvars->unk_B00)) {
                pvars->unk_A10 = pvars->home;
            }
            walker_set_params(moby, 0.0064000003f, florana_enemy_walk_speed * 0.020000001f, 0.0018151426f, 0.12566371f);
        }
        angle_approach(&moby->rotation_z, fast_atan2(pvars->unk_A10.x - moby->position.x, pvars->unk_A10.y - moby->position.y), pvars->unk_A24, 0,
                          0.0018151426f, 0.0018151426f, 0.02792527f);
        walker_step(moby, &pvars->unk_A10, moby->rotation_z);
        if (vec_distance_xy(&moby->position, &pvars->unk_A10) < 0.75f) {
            angle = rand_angle();
            distance = rand_range(2.0f, 6.0f);
            qzero(&pvars->unk_A10);
            pvars->unk_A10.x = fast_cos(angle) * distance;
            pvars->unk_A10.y = fast_sin(angle) * distance;
            vec_add_ab(&pvars->unk_A10, &pvars->unk_A10, &pvars->home);
        }
        if (timer_tick(&pvars->unk_A20)) {
            if (moby->cur_seq != rand_below(2) + 1) {
                moby_anim_blend(moby, rand_below(2) + 1, 0, 8);
            }
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 8: {
        if (moby_state_entered(moby)) {
            nav_goal_set_moby(moby, pvars->target_info.target, &pvars->nav_goal.waypoint);
            walker_set_params(moby, 0.016f, florana_enemy_run_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        if (pvars->unk_A5C && pvars->unk_B08 != -1 && pvars->unk_B0C != -1 && point_in_shape_group(&pvars->target_info.position, pvars->unk_B08)) {
            moby_set_state(moby, 0x1D, -1);
        }
        if (pvars->target_info.target != pvars->nav_goal.goal_moby) {
            nav_goal_set_moby(moby, pvars->target_info.target, &pvars->nav_goal.waypoint);
        }
        if (pvars->nav_goal.goal_moby != 0) {
            pvars->nav_goal.goal = pvars->nav_goal.goal_moby->position;
            a = pvars->nav_goal.goal_moby->position;
        } else {
            a = pvars->nav_goal.goal;
        }
        if (vec_distance_xy(&pvars->nav_goal.searched_goal, &a) > 1.0f) {
            pvars->nav_goal.searched_goal = pvars->nav_goal.waypoint = pvars->nav_goal.goal;
            nav_find_waypoint(moby, &pvars->nav_goal.waypoint, 1, 0, 6.0f);
            pvars->nav_goal.search_position = moby->position;
            pvars->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy(&moby->position, &pvars->nav_goal.waypoint) < 0.75f) {
            pvars->nav_goal.searched_goal = pvars->nav_goal.waypoint = pvars->nav_goal.goal;
            nav_find_waypoint(moby, &pvars->nav_goal.waypoint, 1, 0, 6.0f);
            pvars->nav_goal.search_position = moby->position;
            pvars->nav_goal.stuck_frames = 0;
        }
        if (vec_distance_xy(&moby->position, &pvars->nav_goal.search_position) > 4.0f || pvars->nav_goal.stuck_frames >= 9) {
            pvars->nav_goal.searched_goal = pvars->nav_goal.waypoint = pvars->nav_goal.goal;
            nav_find_waypoint(moby, &pvars->nav_goal.waypoint, 1, 0, 6.0f);
            pvars->nav_goal.search_position = moby->position;
            pvars->nav_goal.stuck_frames = 0;
        }
        walker_step_facing_point(moby, &pvars->nav_goal.waypoint);
        if (pvars->walker.speed < pvars->walker.max_speed * 0.8f) {
            pvars->nav_goal.stuck_frames++;
        }
        if (drop_ahead_check(moby) == 1 &&
            angle_between(moby->rotation_z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 1.3962634f) {
            moby_set_state(moby, 0x1F, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 5, 5);
            }
        }
        if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 10.0f &&
            angle_between(moby->rotation_z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.2617994f &&
            pvars->unk_A5C == 0) {
            if (coll_line(&moby->position, &pvars->target_info.position, 2, moby, 0) == 0) {
                moby_set_state(moby, 0xD, -1);
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, (rand_int(6, 8) * 5 + 2) / 6);
                }
            }
            if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 3.0f) {
                moby_set_state(moby, 0x14, -1);
                if (moby->cur_seq != 0x16) {
                    moby_anim_blend(moby, 0x16, 2, 6);
                }
            }
        }
        if (pvars->unk_A5C && vec_distance_xy(&moby->position, &pvars->target_info.position) < 3.0f &&
            angle_between(moby->rotation_z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.2617994f) {
            moby_set_state(moby, 0x14, -1);
            if (moby->cur_seq != 0x16) {
                moby_anim_blend(moby, 0x16, 2, 6);
            }
        }
        break;
    }
    case 29: {
        vu0_v4 *goal;
        goal = &((Cuboid *)((u8 *)cuboids + (pvars->unk_B0C << 7)))->position;
        if (vec_distance_xy(&moby->position, goal) > 0.75f) {
            walker_step_facing_point(moby, goal);
        } else {
            walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            if (angle_between(moby->rotation_z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.2617994f) {
                moby_set_state(moby, 0xD, -1);
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, (rand_int(6, 8) * 5 + 2) / 6);
                }
            }
        }
        if (!point_in_shape_group(&pvars->target_info.position, pvars->unk_B08)) {
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
        }
        break;
    }
    case 9: {
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.0064000003f, florana_enemy_walk_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        walker_set_params(moby, 0.0064000003f, florana_enemy_walk_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        walker_step_facing_point(moby, &pvars->target_info.position);
        if (drop_ahead_check(moby) == 1) {
            moby_set_state(moby, 0x1F, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 5, 5);
            }
        }
        if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 3.0f &&
            angle_between(moby->rotation_z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.2617994f) {
            moby_set_state(moby, 0x14, -1);
            if (moby->cur_seq != 0x16) {
                moby_anim_blend(moby, 0x16, 2, 6);
            }
        }
        break;
    }
    case 24:
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.0064000003f, florana_enemy_walk_speed * 0.020000001f, 0.0018151426f, 0.12566371f);
            pvars->walker.flags |= 4;
            pvars->walker.step_down = pvars->walker.step_up = 0.7f;
            moby->unk_34.H |= 0x100;
            pvars->walker.max_slope = 12.566371f;
            pvars->walker.flags |= 1;
        }
        vec_set_length(&a, &moby->matrix, 4.0f);
        vec_add_ab(&a, &a, &moby->position);
        walker_frame_move_to(moby, &a);
        b = moby->position;
        vec_set_length(&c, &moby->unk_E0, 0.25f);
        vec_add_ab(&b, &b, &c);
        if (fabs_asm(raycast_down_height_front(&b, 0, moby, 0.5f) - moby->position.z) < 5.0f) {
            if (moby->cur_seq != 0xF) {
                moby_anim_blend(moby, 0xF, 0, 8);
            }
            moby_set_state(moby, 0x19, -1);
        }
        break;
    case 25: {
        f32 t;
        if (moby_state_entered(moby)) {
            pvars->walker.flags &= ~4;
            moby->unk_34.H &= 0xFEFF;
            pvars->walker.flags &= ~1;
            pvars->walker.max_slope = 12.566371f;
            moby->unk_F0 = 0;
            moby->unk_F4 = 0;
            moby->rotation_z = angle_add(moby->rotation_z, 3.1415927f);
        }
        if (moby_anim_frame_number(moby) > 3.0f && moby->prev_seq == 0xF) {
            c = moby->position;
            vec_set_length(&d, &moby->unk_E0, 0.25f);
            vec_add_ba(&c, &c, &d);
            t = raycast_down_height_front(&c, 0, moby, 0.5f);
            a = moby->position;
            approach_eased(&a.z, t, &pvars->unk_A2C, 0.16666667f, 2.0f, 1.5f);
            vec_sub_ab(&b, &a, &moby->position);
            walker_move_by(moby, &b);
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 5);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    }
    case 30:
        if (moby_state_entered(moby) && (u32)(moby->previous_state - 0x17) < 3) {
            pvars->walker.flags &= ~4;
            moby->unk_34.H &= 0xFEFF;
            pvars->walker.flags &= ~1;
            pvars->walker.max_slope = 12.566371f;
            moby->unk_F0 = 0;
            moby->unk_F4 = 0;
            moby->rotation_z = angle_add(moby->rotation_z, 3.1415927f);
        }
        break;
    case 11: {
        Cuboid *cuboid;
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.016f, florana_enemy_run_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        cuboid = (Cuboid *)((u8 *)cuboids + (pvars->unk_A44 << 7));
        walker_step_facing_point(moby, &cuboid->position);
        if (drop_ahead_check(moby) == 1) {
            moby_set_state(moby, 0x1F, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 5, 5);
            }
        }
        if (vec_distance_xy(&moby->position, &cuboid->position) < 0.5f) {
            moby_set_state(moby, 0xC, -1);
        }
        break;
    }
    case 12: {
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (angle_between(moby->rotation_z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.2617994f) {
            if (pvars->unk_A48 == -1 && coll_line(&moby->position, &pvars->target_info.position, 2, moby, 0) == 0) {
                moby_set_state(moby, 0xD, -1);
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, 5);
                }
            } else if (point_in_shape_group(&pvars->target_info.position, pvars->unk_A48) && coll_line(&moby->position, &pvars->target_info.position, 2, moby, 0) == 0) {
                moby_set_state(moby, 0xD, -1);
                if (moby->cur_seq != 0x11) {
                    moby_anim_blend(moby, 0x11, 0, 5);
                }
                if (pvars->unk_A5C) {
                    pvars->unk_A44 = -1;
                    moby_set_state(moby, 8, -1);
                    if (moby->cur_seq != 6) {
                        moby_anim_blend(moby, 6, 0, 8);
                    }
                }
            } else {
                moby_set_state(moby, 0x16, -1);
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            }
        }
        break;
    }
    case 22: {
        if (point_in_shape_group(&pvars->target_info.position, pvars->unk_A48) && rand_below(5) == 0 && coll_line(&moby->position, &pvars->target_info.position, 2, moby, 0) == 0) {
            moby_set_state(moby, 0xD, -1);
            if (moby->cur_seq != 0x11) {
                moby_anim_blend(moby, 0x11, 0, (rand_int(6, 8) * 5 + 2) / 6);
            }
            if (pvars->unk_A5C) {
                pvars->unk_A44 = -1;
                moby_set_state(moby, 8, -1);
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        }
        a = moby->position;
        a.z += pvars->damage.aim_height;
        if (pvars->unk_A48 == -1 && coll_line(&a, &pvars->target_info.position, 2, moby, 0) == 0) {
            moby_set_state(moby, 0xD, -1);
            if (moby->cur_seq != 0x11) {
                moby_anim_blend(moby, 0x11, 0, (rand_int(6, 8) * 5 + 2) / 6);
            }
            if (pvars->unk_A5C) {
                pvars->unk_A44 = -1;
                moby_set_state(moby, 8, -1);
                if (moby->cur_seq != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            }
        }
        break;
    }
    case 10:
        if (moby_state_entered(moby)) {
            walker_set_params(moby, 0.016f, florana_enemy_run_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        if (walker_follow_path_by_index(moby, pvars->unk_2DC) ||
            (vec_distance_xy(&moby->position, &pvars->target_info.position) < 10.0f && pvars->unk_A5C == 0 && pvars->unk_A68 == 0) ||
            (pvars->unk_A5C && vec_distance_xy(&moby->position, &pvars->target_info.position) < 4.0f && pvars->unk_A68 == 0)) {
            moby_set_state(moby, 8, -1);
        }
        if (drop_ahead_check(moby) == 1) {
            moby_set_state(moby, 0x1F, -1);
            if (moby->cur_seq != 0xC) {
                moby_anim_blend(moby, 0xC, 5, 5);
            }
        }
        break;
    case 13: {
        FloranaThrownVars *held_pvars;
        if (anim_frame_reached(moby, 18.0f) && moby->prev_seq == 0x11) {
            held_pvars = (FloranaThrownVars *)pvars->held_moby->pvar;
            moby->class_byte = 1;
            pvars->held_moby->state = 0;
            moby_joint_matrix(moby, 0, &a);
            held_pvars->unk_14 = 0.25f;
            if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 6.0f) {
                held_pvars->unk_14 = 0.32f;
            }
            held_pvars->unk_00 = b;
            held_pvars->target_position = pvars->target_info.position;
            held_pvars->target = pvars->target_info.target;
            vec_set_length(held_pvars, held_pvars, -1.0f);
            vec_set_length(held_pvars, held_pvars, 0.50000006f);
            pvars->held_moby->unk_34.H &= 0xFFFD;
            pvars->held_moby->unk_34.H &= 0xFFFB;
        }
        if (anim_frame_reached(moby, 23.0f)) {
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0x11, -1);
            if (rand_below(2)) {
                if (moby->cur_seq != 0x14) {
                    moby_anim_blend(moby, 0x14, 0, 8);
                }
                moby_set_state(moby, 0x12, -1);
            }
            if (pvars->unk_A70) {
                if (moby->cur_seq != 0x12) {
                    moby_anim_blend(moby, 0x12, 0, 8);
                }
                moby_set_state(moby, 0x10, -1);
            }
        }
        break;
    }
    case 17: {
        struct Moby *m;
        f32 t;
        walker_set_params(moby, 0.0064000003f, 0.020000001f, 0.0018151426f, 0.12566371f);
        m = pvars->held_moby;
        t = angle_sub(fast_atan2(m->position.x - moby->position.x, m->position.y - moby->position.y), moby->rotation_z) * 0.5f;
        pvars->unk_958 = pvars->unk_9D8 = t;
        a = moby->unk_D0;
        vec_set_length(&a, &a, 5.0f);
        vec_add_ab(&a, &a, &moby->position);
        walker_step_with_params(moby, &a, 0x10, fast_atan2(a.x - moby->position.x, a.y - moby->position.y), -1.0f, -1.0f, -1.0f);
        if (moby->class_byte == 0) {
            moby_set_state(moby, 0x13, -1);
            if (moby->cur_seq != 0x15) {
                moby_anim_blend(moby, 0x15, 1, 2);
            }
            pvars->held_moby->unk_34.H |= 2;
        }
        break;
    }
    case 18: {
        struct Moby *m;
        f32 t;
        walker_set_params(moby, 0.0064000003f, 0.020000001f, 0.0018151426f, 0.12566371f);
        m = pvars->held_moby;
        t = angle_sub(fast_atan2(m->position.x - moby->position.x, m->position.y - moby->position.y), moby->rotation_z) * 0.5f;
        pvars->unk_958 = pvars->unk_9D8 = t;
        a = moby->unk_D0;
        vec_set_length(&a, &a, -5.0f);
        vec_add_ab(&a, &a, &moby->position);
        walker_step_with_params(moby, &a, 0x10, fast_atan2(a.x - moby->position.x, a.y - moby->position.y), -1.0f, -1.0f, -1.0f);
        if (moby->class_byte == 0) {
            moby_set_state(moby, 0x13, -1);
            if (moby->cur_seq != 0x15) {
                moby_anim_blend(moby, 0x15, 1, 2);
            }
            pvars->held_moby->unk_34.H |= 2;
        }
        break;
    }
    case 14: {
        f32 angle;
        f32 distance;
        if (moby_state_entered(moby)) {
            angle = rand_range_signed(0.0f, 30.0f) * 0.017453292f;
            angle = angle_add(angle_add(moby->rotation_z, 3.1415927f), angle);
            distance = rand_range(7.0f, 8.0f);
            qzero(&pvars->unk_9F0);
            pvars->unk_9F0.x = fast_cos(angle) * distance;
            pvars->unk_9F0.y = fast_sin(angle) * distance;
            vec_add_ab(&pvars->unk_9F0, &moby->position, &pvars->unk_9F0);
        }
        walker_step_facing_point(moby, &pvars->unk_9F0);
        if (vec_distance_xy(&moby->position, &pvars->unk_9F0) < 1.0f ||
            (pvars->held_moby->state == 1 && vec_distance_xy(&moby->position, &pvars->held_moby->position) < 12.0f)) {
            moby_set_state(moby, 0xF, -1);
        }
        break;
    }
    case 15: {
        struct Moby *m;
        m = pvars->held_moby;
        walker_turn_towards(moby, fast_atan2(m->position.x - moby->position.x, m->position.y - moby->position.y));
        if (angle_between(moby->rotation_z, fast_atan2(pvars->held_moby->position.x - moby->position.x, pvars->held_moby->position.y - moby->position.y)) < 0.61086524f) {
            moby_set_state(moby, 0x10, -1);
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 8);
            }
        }
        break;
    }
    case 16: {
        struct Moby *m;
        f32 t;
        m = pvars->held_moby;
        t = angle_sub(fast_atan2(m->position.x - moby->position.x, m->position.y - moby->position.y), moby->rotation_z) * 0.5f;
        pvars->unk_958 = pvars->unk_9D8 = t;
        if (moby->class_byte == 0) {
            moby_set_state(moby, 0x13, -1);
            if (moby->cur_seq != 0x15) {
                moby_anim_blend(moby, 0x15, 1, 2);
            }
            pvars->held_moby->unk_34.H |= 2;
        }
        break;
    }
    case 19:
        florana_enemy_projectile_trail_record(pvars->held_moby);
        draw_callback2_add(florana_enemy_projectile_trail_draw, pvars->held_moby);
        moby_attach_to_joint(moby, pvars->held_moby, 0, 0);
        if (anim_frame_reached(moby, 27.0f) && moby->prev_seq == 0x15) {
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            if (pvars->unk_A44 != -1) {
                if (vec_distance_xy(&moby->position, &((Cuboid *)((u8 *)cuboids + (pvars->unk_A44 << 7)))->position) > 5.0f) {
                    if (moby->cur_seq != 6) {
                        moby_anim_blend(moby, 6, 0, 8);
                    }
                    moby_set_state(moby, 0xB, -1);
                } else {
                    moby_set_state(moby, 0xD, -1);
                    if (moby->cur_seq != 0x11) {
                        moby_anim_blend(moby, 0x11, 0, (rand_int(6, 8) * 5 + 2) / 6);
                    }
                }
            }
            florana_enemy_projectile_trail_reset(pvars->held_moby);
        }
        break;
    case 20:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 0x1C, -1);
        }
        if (moby_anim_frame_number(moby) > 15.0f) {
            moby_point_position(pvars->held_moby, 0, &a);
            vec_set_length(&b, &moby->matrix, 0.5f);
            vec_scale(&b, &b, 2.0f);
            b.w = 5627.925f;
            if (pvars->damage.infected == 0) {
                damage_info_fill(&hit, moby, 1, pvars->damage.damage, &b);
            } else {
                damage_info_fill(&hit, moby, 0x10001, pvars->damage.damage, &b);
            }
            hit.unk_19 = 1;
            hit.H1A = moby->oclass;
            hit.unk_18 = 0;
            ball_damage(&a, 0, moby, &hit, 0.6f);
        }
        break;
    case 28:
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    case 31: {
        f32 t;
        if (moby_state_entered(moby)) {
            pvars->unk_A10.z = moby->position.z;
        }
        if (moby->prev_seq == 0xC) {
            t = moby_anim_frame_number(moby);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length(&c, &moby->matrix, 0.21875f);
                vec_add_ba(&a, &moby->position, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased(&a.z, pvars->unk_A10.z + 1.5f, &pvars->unk_A2C, 0.1875f, 0.375f, 0.1875f);
            }
            if (t == 16.0f) {
                pvars->unk_A2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased(&a.z, raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->unk_A2C, 0.03125f, 0.375f, 0.28125f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &moby->position);
                walker_move_by(moby, &b);
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            if (moby->previous_state == 0xA) {
                moby_set_state(moby, 0xA, -1);
            } else if (moby->previous_state == 0xB) {
                moby_set_state(moby, 0xB, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
            if (moby->previous_state == 6 || moby->substate == 0) {
                moby_set_state(moby, 6, -1);
                if (moby->cur_seq != 5) {
                    moby_anim_blend(moby, 5, 0, 8);
                }
            }
        }
        break;
    }
    case 32: {
        f32 t;
        if (moby_state_entered(moby)) {
            pvars->unk_A10.z = moby->position.z;
        }
        if (moby->prev_seq == 0xC) {
            t = moby_anim_frame_number(moby);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length(&c, &moby->matrix, 0.21875f);
                vec_add_ba(&a, &moby->position, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased(&a.z, pvars->unk_A10.z + 1.5f + 3.0f, &pvars->unk_A2C, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                pvars->unk_A2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased(&a.z, raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->unk_A2C, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &moby->position);
                walker_move_by(moby, &b);
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            if (moby->previous_state == 0xA) {
                moby_set_state(moby, 0xA, -1);
            } else if (moby->previous_state == 0xB) {
                moby_set_state(moby, 0xB, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
        }
        break;
    }
    case 33: {
        f32 t;
        if (moby_state_entered(moby)) {
            pvars->unk_A10.z = moby->position.z;
        }
        if (moby->prev_seq == 0xC) {
            t = moby_anim_frame_number(moby);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length(&c, &moby->matrix, 0.21875f);
                vec_add_ba(&a, &moby->position, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased(&a.z, pvars->unk_A10.z + 1.5f, &pvars->unk_A2C, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                pvars->unk_A2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased(&a.z, raycast_down_height_front(&moby->position, 0, 0, 0.5f), &pvars->unk_A2C, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &moby->position);
                walker_move_by(moby, &b);
            }
        }
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            if (moby->previous_state == 0xA) {
                moby_set_state(moby, 0xA, -1);
            } else if (moby->previous_state == 0xB) {
                moby_set_state(moby, 0xB, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
        }
        break;
    }
    case 35: {
        FloranaPathEntry *path;
        if (moby_anim_frame_number(moby) > 5.0f && moby->prev_seq == 7) {
            path = map_path_table[pvars->map_path_index];
            approach_float(&moby->position.z, path[1].goal.z - 3.75f, 0.40000004f);
            walker_turn_towards(moby, fast_atan2(path[2].goal.x - moby->position.x, path[2].goal.y - moby->position.y));
        }
        if (moby->anim_flags & 2) {
            pvars->unk_A38 = 0;
            moby_set_state(moby, 0x24, -1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 8);
            }
            pvars->unk_A3C = 0.080000006f;
        }
        break;
    }
    case 36: {
        FloranaPathEntry *path;
        ball_damage_pushed(moby, &moby->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        path = map_path_table[pvars->map_path_index];
        b = moby->position;
        b.z += 4.5f;
        vec_sub_ba(&a, &path[pvars->unk_A38 + 2], &path[pvars->unk_A38 + 1]);
        vec_set_length(&a, &a, pvars->unk_A3C);
        vec_add_ba(&moby->position, &a, &moby->position);
        pvars->unk_A3C += 0.0024f;
        if (pvars->unk_A3C > 0.28000003f) {
            pvars->unk_A3C = 0.28000003f;
        }
        vec_distance_xy(&moby->position, &path[pvars->unk_A38 + 2]);
        if (vec_distance_xy(&moby->position, &path[pvars->unk_A38 + 2]) < 0.35f) {
            pvars->unk_A38++;
            if (pvars->unk_A38 >= path[0].path_index - 1) {
                moby_set_state(moby, 0x25, -1);
                if (moby->cur_seq != 0xB) {
                    moby_anim_blend(moby, 0xB, 0, 3);
                }
                raycast_down_height_front(&moby->position, 0, 0, 0.5f);
            }
        }
        break;
    }
    case 37: {
        if (moby_state_entered(moby)) {
            pvars->unk_A2C = 0;
        }
        ball_damage_pushed(moby, &moby->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (moby_anim_frame_number(moby) < 16.0f || moby->prev_seq != 0xB) {
            {f32 *z = &moby->position.z; void *goal = &pvars->unk_A2C; approach_eased(z, raycast_down_height_front(&moby->position, 0, 0, 0.5f), goal, 0.008f, 0.0156000005f, 0.42000002f);}
            a.x = fast_cos(moby->rotation_z) * pvars->unk_A3C;
            a.y = fast_sin(moby->rotation_z) * pvars->unk_A3C;
            a.z = 0.0f;
            pvars->unk_A3C -= 0.0024f;
            vec_add_ba(&moby->position, &a, &moby->position);
        }
        anim_frame_reached(moby, 10.0f);
        if (anim_frame_reached(moby, 18.0f) && moby->prev_seq == 0xB) {
            pvars->map_path_index = -1;
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 5);
            }
            if (pvars->unk_2DC != -1) {
                moby_set_state(moby, 0xA, -1);
            }
            if (pvars->map_path_index2 == -1) {
                if (angle_between(moby->rotation_z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.34906584f &&
                    pvars->unk_A5C == 0 && coll_line(&moby->position, &pvars->target_info.position, 2, moby, 0) == 0) {
                    if (moby->cur_seq != 0x11) {
                        moby_anim_blend(moby, 0x11, 0, 5);
                    }
                    moby_set_state(moby, 0xD, -1);
                }
            } else {
                moby_set_state(moby, 0x27, -1);
                pvars->map_path_index = pvars->map_path_index2;
            }
        }
        break;
    }
    case 40: {
        ball_damage_pushed(moby, &moby->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        approach_float(&moby->position.z, raycast_down_height_front(&moby->position, 0, 0, 0.5f), 0.70000005f);
        a.x = fast_cos(moby->rotation_z) * pvars->unk_A3C;
        a.y = fast_sin(moby->rotation_z) * pvars->unk_A3C;
        a.z = 0.0f;
        vec_add_ba(&moby->position, &a, &moby->position);
        if (abs_asm(moby->position.z - raycast_down_height_front(&moby->position, 0, 0, 0.5f) < 0.1f)) {
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 2);
            }
            moby_set_state(moby, 0x26, -1);
        }
        break;
    }
    case 38: {
        ball_damage_pushed(moby, &moby->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (moby_anim_frame_number(moby) < 5.0f || moby->prev_seq != 0xB) {
            approach_float(&moby->position.z, raycast_down_height_front(&moby->position, 0, 0, 0.5f), 0.16000001f);
            a.x = fast_cos(moby->rotation_z) * pvars->unk_A3C;
            a.y = fast_sin(moby->rotation_z) * pvars->unk_A3C;
            a.z = 0.0f;
            vec_add_ba(&moby->position, &a, &moby->position);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 8, -1);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            if (pvars->unk_2DC != -1) {
                moby_set_state(moby, 0xA, -1);
            }
            if (pvars->map_path_index2 != -1) {
                moby_set_state(moby, 0x27, -1);
                pvars->map_path_index = pvars->map_path_index2;
            }
        }
        break;
    }
    case 39: {
        vu0_v4 *goal;
        goal = &map_path_table[pvars->map_path_index][1].goal;
        walker_step_facing_point(moby, goal);
        if (vec_distance_xy(&moby->position, goal) <= pvars->walker.stop_distance) {
            pvars->map_path_index2 = -1;
            moby_set_state(moby, 0x23, -1);
            if (moby->cur_seq != 7) {
                moby_anim_blend(moby, 7, 0, 8);
            }
        }
        break;
    }
    }

    /* Touching ground with material 0 or 1 (probably water): change to state 0x1B with a ring,
       ripples and droplets. */
    if ((u32)(moby->state - 0x20) >= 2 && height_above_ground(&moby->position, 0, 0) < 0.1f && moby->substate != 4 && moby->substate != 3 &&
        (collision_hit_material() == 0 || collision_hit_material() == 1)) {
        moby_set_state(moby, 0x1B, 4);
        if (moby->cur_seq != 0xA) {
            moby_anim_blend(moby, 0xA, 0, 5);
        }
        a = moby->position;
        fx_ring_spawn_level(&a, 3, 3.25f, 1.025f);
        for (i = 0; i < 3; i++) {
            b.x = moby->position.x + rand_range(-0.3f, 0.3f);
            b.y = moby->position.y + rand_range(-0.3f, 0.3f);
            b.z = moby->position.z;
            particle_spawn_ripple(&b, &moby->position.z, -1, rand_range(0.5f, 0.75f), 5250.0f);
        }
        for (j = 0; j < 16; j++) {
            angle = rand_angle();
            distance = rand_range(0.0f, 0.060000002f);
            b.x = fast_cos(angle) * distance;
            b.y = fast_sin(angle) * distance;
            b.z = rand_range(0.060000002f, 0.16000001f);
            c.x = moby->position.x + b.x * 8.0f;
            c.y = moby->position.y + b.x * 8.0f;
            c.z = moby->position.z - rand_range(0.0f, 0.2f);
            n = rand_below(2);
            particle_spawn_falling(&c, &b, n, rand_int(90, 120));
        }
    }
    florana_enemy_post_update(moby);
}
/* localdecomp:end func_L02_003484D8 */

/* localdecomp:start func_L02_0034BF90 */
extern u8 zero_vector;
extern u8 camera_transform_florana[];
__asm__(".extern D_L02_001E1300, 16");
s32 florana_enemy_init(void *);
void florana_enemy_die(struct Moby *);
void moby_update_bounds(void *);
void moby_attach_to_joint(void *, void *, s32, s32);
s32 enemy_take_hit(void *, void *, s32, s32, s32);
void tyhrranoid_saucer_alert_group(void *);
void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
s32 enemy_infection_update(void *, void *, s32);
void enemy_roster_add(void *, s32);
void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);

/* Common start of the level 2 enemy's frame: sets it up on state 0, handles hits, infection,
   debris and target search. Returns 1 if the enemy died this frame (or setup asks to stop), else
   0. */
s32 florana_enemy_pre_update(void *arg) {
    struct Moby *moby = arg;
    struct FloranaEnemyVars *pvars = moby->pvar;
    if (moby->state == 0 && florana_enemy_init(moby) != 0) return 1;
    if (pvars->linked_moby != 0) {
        ((struct Moby *)pvars->linked_moby)->collision = ((struct MobyClass *)((struct Moby *)pvars->linked_moby)->pclass)->collision;
        moby_update_bounds(pvars->linked_moby);
    }
    if (pvars->damage.life_state == 2) {
        florana_enemy_die(moby);
        return 1;
    }
    if (moby->class_byte == 0) moby_attach_to_joint(moby, &pvars->part->bsphere, 0, 0);
    if (moby->state != 0x17) {
        if (enemy_take_hit(moby, pvars->unk_160, 0, 0, 0) != 0) {
            if (pvars->unk_A30 != -1) pvars->unk_A30 = -1;
            tyhrranoid_saucer_alert_group(moby);
        }
    }
    if (moby->bangles != 0) {
        if (pvars->damage.health <= 2.0f) {
            crate_debris_spawn(moby, 0x38, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby->bangles = 0;
        }
    }
    if (pvars->damage.swallowed != 0) {
        florana_enemy_die(moby);
        return 1;
    }
    if (moby->position.z < 309.0f && 309.0f < pvars->ignore_hero_state.z) {
        florana_enemy_die(moby);
        return 1;
    }
    if (pvars->ignore_hero_state.z < 309.0f && moby->position.z < 25.0f) {
        florana_enemy_die(moby);
        return 1;
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0)
            enemy_find_target(moby, pvars->zone_2C0, pvars->position_2C4, &pvars->ignore_hero_state, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        else
            enemy_find_target(moby, pvars->zone_2C8, pvars->position_2CC, &pvars->ignore_hero_state, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
    } else {
        if (moby->state != 0x1A) enemy_roster_add(moby, 3);
        if (moby->behavior == 0)
            enemy_find_target(moby, pvars->zone_2C0, pvars->position_2C4, &pvars->ignore_hero_state, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        else
            enemy_find_target(moby, pvars->zone_2C8, pvars->position_2CC, &pvars->ignore_hero_state, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_florana, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_0034BF90 */

/* localdecomp:start func_L02_0034C308 */

extern void *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern u8 coll_hit_point_florana[];
__asm__(".extern D_L02_001E8060, 16");
__asm__(".extern D_L02_001DCF70, 4");

/* Sets up the level 2 enemy: hit and walker parameters, its held moby of class 0x175C, a
   starting state from its path or flags, and optionally snaps it to the ground. Always returns
   0. */
s32 florana_enemy_init(void *arg) {
    struct Moby *moby = arg;
    struct FloranaEnemyVars *pvars = moby->pvar;
    vu0_v4 probe_end;
    f32 one;

    if (rand_below(2) != 0) moby->mode_flags |= 0x8000;
    if (pvars->moby_index != -1) {
        pvars->linked_moby = (u8 *)moby_array + (pvars->moby_index << 8);
        ((struct Moby *)pvars->linked_moby)->mode_flags |= 0x41;
        ((struct Moby *)pvars->linked_moby)->mode_flags &= 0xEFFF;
        ((struct Moby *)pvars->linked_moby)->collision = 0;
        moby_sounds_stop(pvars->linked_moby, 1);
    }
    pvars->ignore_hero_state = moby->position;
    pvars->state = 0x1E;
    pvars->behavior = 3;
    pvars->light_hit_sequence = 0x18;
    pvars->heavy_hit_sequence = 0x18;
    pvars->death_sequence = 0x1A;
    pvars->death_stop_frame = 9;
    pvars->probe_range = 0.5f;
    pvars->probe_offset = 0.75f;
    pvars->repel = 0.15f;
    pvars->light_hit_key = 2;
    pvars->finish_frame = 0x16;
    pvars->unk_1CC = 8;
    pvars->death_end_frame = 0x10;
    pvars->unk_1CD = 0x10;
    pvars->hit_speed = 0.3f;
    pvars->hit_acceleration = 0.010000001f;
    pvars->hit_fall_acceleration = 0.014f;
    pvars->damping = 0.00080000004f;
    one = 1.0f;
    pvars->walker_radius = 0.6f;
    pvars->clearance = 0.25f;
    pvars->step_up = 0.4f;
    pvars->stop_distance = 0.1f;
    pvars->max_slope = 1.4835298f;
    pvars->turn_limit = 0.34906584f;
    pvars->gravity = 0.00392f;
    pvars->unk_B8 = &pvars->layer_970;
    pvars->unk_BC = &pvars->layer_8F0;
    pvars->hit_up_speed = 0.020000001f;
    pvars->heavy_hit_key = 0;
    pvars->death_key = 0;
    pvars->step_down = one;
    pvars->boundary_path = pvars->unk_B20;
    walker_set_params(moby, 0.016f, florana_enemy_run_speed * 0.020000001f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    moby->bangles = 1 << rand_below(3);
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 4;
        pvars->damage.health = 4.0f;
    }
    pvars->damage.aim_height = one;
    pvars->damage.hit_sound = 1;
    pvars->damage.suckable = 0;
    pvars->damage.life_state = 1;
    pvars->part = moby_spawn(0x175C, 0x80);
    moby_follow_parent(&pvars->part->bsphere, moby);
    pvars->part->parent = moby;
    moby_attach_to_joint(moby, &pvars->part->bsphere, 0, 0);
    pvars->part->draw_dist = moby->draw_dist;
    moby_set_state(moby, 4, 0);
    if (moby->cur_seq != 5) moby_anim_blend(moby, 5, rand_int(0, 10), 0);
    if (pvars->unk_A30 != -1) {
        pvars->unk_A34 = 1;
        if (pvars->home_cuboid_index == -1) pvars->unk_A78 = 0;
    }
    if (pvars->unk_A34 != 0) {
        s32 keyframe;
        moby_set_state(moby, 1, -1);
        keyframe = rand_int(1, 4) * 3;
        if (moby->cur_seq != 0x1C) moby_anim_blend(moby, 0x1C, keyframe, (rand_int(0, 10) * 5 + 2) / 6);
    }
    if (pvars->unk_A54 != -1) {
        moby_set_state(moby, 5, -1);
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, rand_int(0, 10), 0);
    }
    if (pvars->unk_A60 != 0) {
        if (moby->cur_seq != 0xD) moby_anim_blend(moby, 0xD, 0, 0);
        moby_set_state(moby, 0x17, -1);
        vec_set_length(&probe_end, &moby->matrix[2], -1.0f);
        vec_add_ab(&probe_end, &probe_end, &moby->position);
        if (coll_line(&moby->position, &probe_end, 0, moby, 0) != 0) moby->position = *(vu0_v4 *)coll_hit_point_florana;
    }
    if (pvars->unk_A58 != 0) {
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        moby_set_state(moby, 0x1A, -1);
    }
    return 0;
}
/* localdecomp:end func_L02_0034C308 */

/* localdecomp:start func_L02_0034C7B8 */
void moby_remove(void *);
void moby_update_bounds(void *);
void moby_killed(void *, s32, s32);

/* Removes the enemy's held moby and that moby's two attachments, then reports the enemy as
   killed. */
void florana_enemy_die(struct Moby *moby) {
    void *first_attachment;
    void *second_attachment;
    struct FloranaEnemyDieHeldPvars *held_pvars;
    struct FloranaEnemyVars *pvars;
    struct Moby *linked_moby;

    pvars = moby->pvar;
    held_pvars = pvars->part->pvar;
    first_attachment = held_pvars->first_attachment;
    if (first_attachment != 0) {
        moby_remove(first_attachment);
        held_pvars->first_attachment = 0;
    }
    second_attachment = held_pvars->second_attachment;
    if (second_attachment != 0) {
        moby_remove(second_attachment);
        held_pvars->second_attachment = 0;
    }
    moby_remove((&pvars->part->bsphere));
    linked_moby = pvars->linked_moby;
    if (linked_moby != 0) {
        linked_moby->collision = 0;
        moby_update_bounds((pvars->linked_moby));
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L02_0034C7B8 */

/* localdecomp:start func_L02_0034C858 */
s32 timer_tick(void *);
s32 timer_tick_short(void *);
void joint_layer_drive(void *, void *, s32, f32, f32);
void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
void moby_update_bounds(void *);

/*
 * End of the level 2 enemy's frame: ticks its timers, advances the counter, drives its joint
 * layers and updates the bounds of its linked moby.
 */
void florana_enemy_post_update(struct Moby *moby) {
    struct FloranaEnemyVars *pvars = moby->pvar;
    struct Moby *linked_moby;
    timer_tick(pvars->give_up_timer);
    timer_tick_short(pvars->unk_2D4);
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    joint_layer_drive(moby, &pvars->layer_970, 2, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, &pvars->layer_8F0, 1, 0.0432f, 0.43200004f);
    joint_layer_target_scale_by_flag(moby, pvars->layer, 2, 1, 2.5f);
    linked_moby = pvars->linked_moby;
    if (linked_moby != 0) {
        linked_moby->collision = 0;
        moby_update_bounds(pvars->linked_moby);
    }
}
/* localdecomp:end func_L02_0034C858 */
