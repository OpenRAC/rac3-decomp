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
    /* 0x010 */ vu0_v4 pos;
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 pad21[3];
    /* 0x024 */ FloranaEnemyMobyClass *unk_24;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ union { u16 H; u8 b; } unk_34;
    /* 0x036 */ u8 pad36[0x42 - 0x36];
    /* 0x042 */ u8 unk_42;
    /* 0x043 */ u8 unk_43;
    /* 0x044 */ u8 pad44[0x60 - 0x44];
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 pad61[0x68 - 0x61];
    /* 0x068 */ FloranaEnemyVars *pv;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 unk_94;
    /* 0x095 */ u8 state2;
    /* 0x096 */ u8 pad96[2];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ u8 pad9C[0xA8 - 0x9C];
    /* 0x0A8 */ u8 unk_A8;
    /* 0x0A9 */ u8 padA9;
    /* 0x0AA */ u16 HAA;
    /* 0x0AC */ u8 padAC[0xBC - 0xAC];
    /* 0x0BC */ u8 unk_BC;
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
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 pad2D4[2];
    /* 0x2D6 */ s16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ FloranaEnemyMoby *unk_2E0;
    /* 0x2E4 */ u8 pad2E4[0x958 - 0x2E4];
    /* 0x958 */ f32 unk_958;
    /* 0x95C */ u8 pad95C[0x9D8 - 0x95C];
    /* 0x9D8 */ f32 unk_9D8;
    /* 0x9DC */ u8 pad9DC[0x9F0 - 0x9DC];
    /* 0x9F0 */ vu0_v4 unk_9F0;
    /* 0xA00 */ vu0_v4 unk_A00;
    /* 0xA10 */ vu0_v4 unk_A10;
    /* 0xA20 */ s32 unk_A20;
    /* 0xA24 */ u8 unk_A24[8];
    /* 0xA2C */ s32 unk_A2C;
    /* 0xA30 */ s32 unk_A30;
    /* 0xA34 */ u8 padA34[4];
    /* 0xA38 */ s32 unk_A38;
    /* 0xA3C */ f32 unk_A3C;
    /* 0xA40 */ u8 padA40[4];
    /* 0xA44 */ s32 unk_A44;
    /* 0xA48 */ s32 unk_A48;
    /* 0xA4C */ s32 unk_A4C;
    /* 0xA50 */ s32 unk_A50;
    /* 0xA54 */ s32 unk_A54;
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
    /* 0xA80 */ vu0_v4 unk_A80;
    /* 0xA90 */ vu0_v4 unk_A90;
    /* 0xAA0 */ vu0_v4 unk_AA0;
    /* 0xAB0 */ u8 padAB0[0x10];
    /* 0xAC0 */ s32 unk_AC0;
    /* 0xAC4 */ u8 padAC4[0xAD0 - 0xAC4];
    /* 0xAD0 */ FloranaEnemyMoby *unk_AD0;
    /* 0xAD4 */ u8 padAD4[0xAF0 - 0xAD4];
    /* 0xAF0 */ vu0_v4 unk_AF0;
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
            s->unk_98 = 0;
            s->unk_34.H = (s->unk_34.H | 0x41) & 0xEFFF;
            moby_sounds_stop(s, 1);
            v->unk_B1C = 1;
        }
        return;
    }
    if (v->unk_B1C) {
        s->unk_34.H &= 0xFFBE;
        s->unk_34.H |= s->unk_24->H044 & 0x1000;
        s->unk_98 = s->unk_24->unk_10;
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
        if (moby_substate_entered(s) && v->unk_2D6 == 0) {
            v->unk_2D6 = rand_int_us(0, 30);
        }
        flag = 0;
        if (v->unk_A50 == -1 || (m = &moby_array_base_l02_us[v->unk_A50], hp = moby_damage_record_us(m), m == 0) ||
            m->state == 0xFE || m->state == 0xFD || (hp != 0 && hp->health <= 0.0f) ||
            point_in_shape_group(hero_position_us, v->unk_A48)) {
            flag = 1;
        }
        if (v->unk_A64 != 0xFF && moby_group_count(v->unk_A64, -1, 1)) {
            flag = 0;
        }
        if (flag && v->unk_234 == 1 && timer_tick_short_us(&v->unk_2D6)) {
            if (v->unk_A60) {
                s->unk_A8 = 0xFF;
                moby_set_state(s, 0x18, 2);
                if (s->unk_43 != 0xE) {
                    moby_anim_blend_us(s, 0xE, 0, 6);
                }
            } else {
                if (s->unk_43 != 6) {
                    moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(6, 10));
                }
                moby_set_state(s, 8, 2);
                if (v->unk_2DC != -1) {
                    moby_set_state(s, 0xA, -1);
                }
                if (v->unk_A30 != -1) {
                    moby_set_state(s, 0x23, -1);
                    if (s->unk_43 != 7) {
                        moby_anim_blend_us(s, 7, 0, 10);
                    }
                    if (vec_distance_xy_us(&s->pos, &map_path_table_florana_us[v->unk_A30][1]) > 0.5f) {
                        if (s->unk_43 != 6) {
                            moby_anim_blend_us(s, 6, 0, 10);
                        }
                        moby_set_state(s, 0x27, -1);
                    }
                }
                if (v->unk_A44 != -1) {
                    moby_set_state(s, 0xB, -1);
                }
                if (v->unk_A58) {
                    v->unk_A58 = 0;
                    s->unk_34.H &= 0xFFBE;
                    s->unk_34.H |= s->unk_24->H044 & 0x1000;
                    s->unk_98 = s->unk_24->unk_10;
                    if (s->unk_43 != 0xC) {
                        moby_anim_blend_us(s, 0xC, 0, 10);
                    }
                    moby_set_state(s, 0x20, -1);
                    if (v->unk_A58 == 2) {
                        moby_set_state(s, 0x21, -1);
                    }
                }
            }
        } else if (v->unk_2D8 && timer_tick_short_us(&v->unk_2D6) && flag) {
            if (v->unk_A60) {
                s->unk_A8 = 0xFF;
                moby_set_state(s, 0x18, 2);
                if (s->unk_43 != 0xE) {
                    moby_anim_blend_us(s, 0xE, 0, 6);
                }
            } else {
                if (s->unk_43 != 6) {
                    moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(6, 10));
                }
                moby_set_state(s, 8, 2);
                if (v->unk_2DC != -1) {
                    moby_set_state(s, 0xA, -1);
                }
                if (v->unk_A30 != -1) {
                    moby_set_state(s, 0x23, -1);
                    if (s->unk_43 != 7) {
                        moby_anim_blend_us(s, 7, 0, 10);
                    }
                    if (vec_distance_xy_us(&s->pos, &map_path_table_florana_us[v->unk_A30][1]) > 0.5f) {
                        if (s->unk_43 != 6) {
                            moby_anim_blend_us(s, 6, 0, 10);
                        }
                        moby_set_state(s, 0x27, -1);
                    }
                }
                if (v->unk_A44 != -1) {
                    moby_set_state(s, 0xB, -1);
                }
                if (v->unk_A58) {
                    v->unk_A58 = 0;
                    s->unk_34.H &= 0xFFBE;
                    s->unk_34.H |= s->unk_24->H044 & 0x1000;
                    s->unk_98 = s->unk_24->unk_10;
                    if (s->unk_43 != 0xC) {
                        moby_anim_blend_us(s, 0xC, 0, 10);
                    }
                    moby_set_state(s, 0x20, -1);
                    if (v->unk_A58 == 2) {
                        moby_set_state(s, 0x21, -1);
                    }
                }
            }
            v->unk_2D8 = 0;
            if (v->unk_2D0 < 0x12C) {
                v->unk_2D0 = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    }
    case 1:
        if (v->unk_234 == 1) {
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(6, 10));
            }
            moby_set_state(s, 8, 2);
            if (v->unk_A44 != -1) {
                moby_set_state(s, 0xB, -1);
            }
            if (v->unk_A30 != -1) {
                moby_set_state(s, 0x23, -1);
                if (s->unk_43 != 7) {
                    moby_anim_blend_us(s, 7, 0, 10);
                }
                if (vec_distance_xy_us(&s->pos, &map_path_table_florana_us[v->unk_A30][1]) > 0.5f) {
                    if (s->unk_43 != 6) {
                        moby_anim_blend_us(s, 6, 0, 10);
                    }
                    moby_set_state(s, 0x27, -1);
                }
            }
        }
        break;
    case 4:
        s->pos.z -= 0.20000002f;
        break;
    case 2:
        if (v->unk_234 != 1 && !moby_substate_entered(s) && s->state < 0x1F && rand_below_us(20) == 0) {
            if (s->unk_43 != 0) {
                moby_anim_blend_us(s, 0, 0, 10);
            }
            moby_set_state(s, 7, 1);
            if (v->unk_A78 || v->unk_A74 != -1) {
                if (s->unk_43 != 5) {
                    moby_anim_blend_us(s, 5, rand_below_us(2), rand_int_us(7, 15));
                }
                moby_set_state(s, 6, 0);
            }
            v->unk_2D0 = rand_int_us(0x244, 0x258);
        }
        break;
    case 3: {
        s32 n;
        if (moby_substate_entered(s)) {
            v->unk_A30 = -1;
        }
        n = enemy_knockback_update(s, v->unk_160);
        if (v->unk_B18 == 0 && v->unk_17B == 0 &&
            fabs_asm(raycast_down_height_us(&s->pos, 0, s, 0.5f) - s->pos.z) > 7.0f) {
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
                if (s->unk_43 != 6) {
                    moby_anim_blend_us(s, 6, rand_int_us(0, 5), rand_int_us(8, 10));
                }
                moby_set_state(s, 8, 2);
                if (v->unk_A44 != -1) {
                    moby_set_state(s, 0xB, -1);
                } else if (s->unk_BC) {
                    if (s->unk_43 != 0x12) {
                        moby_anim_blend_us(s, 0x12, 0, 10);
                    }
                    moby_set_state(s, 0x10, 2);
                } else if (vec_distance_xy_us(&s->pos, &v->unk_220) < 8.0f) {
                    moby_set_state(s, 9, -1);
                    if (s->unk_43 != 5) {
                        moby_anim_blend_us(s, 5, 0, rand_int_us(10, 12));
                    }
                }
            } else {
                if (s->unk_43 != 0) {
                    moby_anim_blend_us(s, 0, 0, 10);
                }
                moby_set_state(s, 7, 1);
                if (v->unk_A78) {
                    if (s->unk_43 != 5) {
                        moby_anim_blend_us(s, 5, 0, 10);
                    }
                    moby_set_state(s, 6, 0);
                }
                v->unk_2D0 = rand_int_us(0x244, 0x258);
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
        if (s->unk_60 & 2) {
            moby_set_state(s, 4, -1);
            if (s->unk_43 != 5) {
                moby_anim_blend_us(s, 5, 0, 10);
            }
            if (v->unk_A54 != -1) {
                pa = map_path_table_florana_us[v->unk_A54];
                t = vec_distance_xy_us(&s->pos, &pa[1]);
                if (vec_distance_xy_us(&s->pos, &pa[pa[0].path_index]) < t) {
                    walker_set_path(s, map_path_table_florana_us[v->unk_A54], 0, pa[0].path_index - 1);
                } else {
                    walker_set_path(s, map_path_table_florana_us[v->unk_A54], pa[0].path_index - 1, 0);
                }
                moby_set_state(s, 5, -1);
            }
        }
        break;
    }
    case 5:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * 0.016666668f, 0.0069813174f, 0.41887906f);
            if (v->unk_B04 && s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
        }
        if (walker_follow_path(s, map_path_table_florana_us[v->unk_A54])) {
            if (s->unk_43 != rand_below_us(2) + 1) {
                moby_anim_blend_us(s, rand_below_us(2) + 1, 0, 10);
            }
            moby_set_state(s, 3, -1);
        }
        break;
    case 6: {
        if (moby_state_entered(s)) {
            a = v->unk_A00;
            nav_goal_set_point(s, &a, &v->unk_A80);
            v->unk_A30 = -1;
            if (v->unk_A74 != -1) {
                v->unk_A00 = ((Cuboid *)((u8 *)cuboids_florana_us + (v->unk_A74 << 7)))->position;
            }
        }
        walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * 0.016666668f, 0.0034906587f, 0.41887906f);
        if (vec_distance_xy_us(&s->pos, &v->unk_A80) < 0.75f) {
            v->unk_AA0 = v->unk_A80 = v->unk_A90;
            nav_find_waypoint(s, &v->unk_A80, 1, 0, 6.0f);
            v->unk_AF0 = s->pos;
            v->unk_AC0 = 0;
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_AF0) > 4.0f) {
            v->unk_AA0 = v->unk_A80 = v->unk_A90;
            nav_find_waypoint(s, &v->unk_A80, 1, 0, 6.0f);
            v->unk_AF0 = s->pos;
            v->unk_AC0 = 0;
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_A00) > 5.0f) {
            walker_step_facing_point(s, &v->unk_A80);
        } else {
            walker_step_facing_point(s, &v->unk_A00);
        }
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->unk_43 != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_A00) <= 0.5f) {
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
            v->unk_A20 = rand_int_us(300, 530);
            if (v->unk_B00 != -1 && !point_in_shape_group(&v->unk_A10, v->unk_B00)) {
                v->unk_A10 = v->unk_A00;
            }
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * 0.016666668f, 0.0012605157f, 0.104719765f);
        }
        angle_approach(&s->angle, fast_atan2_us(v->unk_A10.x - s->pos.x, v->unk_A10.y - s->pos.y), v->unk_A24, 0,
                          0.0012605157f, 0.0012605157f, 0.023271058f);
        walker_step(s, &v->unk_A10, s->angle);
        if (vec_distance_xy_us(&s->pos, &v->unk_A10) < 0.75f) {
            ang = rand_angle_us();
            r = rand_range_us(2.0f, 6.0f);
            qzero(&v->unk_A10);
            v->unk_A10.x = fast_cos_us(ang) * r;
            v->unk_A10.y = fast_sin_us(ang) * r;
            vec_add_ab(&v->unk_A10, &v->unk_A10, &v->unk_A00);
        }
        if (timer_tick_us(&v->unk_A20)) {
            if (s->unk_43 != rand_below_us(2) + 1) {
                moby_anim_blend_us(s, rand_below_us(2) + 1, 0, 10);
            }
            moby_set_state(s, 3, -1);
        }
        break;
    }
    case 8: {
        if (moby_state_entered(s)) {
            nav_goal_set_moby(s, v->unk_230, &v->unk_A80);
            walker_set_params(s, 0.011111111f, florana_enemy_run_speed_us * 0.016666668f, 0.0069813174f, 0.20943953f);
        }
        if (v->unk_A5C && v->unk_B08 != -1 && v->unk_B0C != -1 && point_in_shape_group(&v->unk_220, v->unk_B08)) {
            moby_set_state(s, 0x1D, -1);
        }
        if (v->unk_230 != v->unk_AD0) {
            nav_goal_set_moby(s, v->unk_230, &v->unk_A80);
        }
        if (v->unk_AD0 != 0) {
            v->unk_A90 = v->unk_AD0->pos;
            a = v->unk_AD0->pos;
        } else {
            a = v->unk_A90;
        }
        if (vec_distance_xy_us(&v->unk_AA0, &a) > 1.0f) {
            v->unk_AA0 = v->unk_A80 = v->unk_A90;
            nav_find_waypoint(s, &v->unk_A80, 1, 0, 6.0f);
            v->unk_AF0 = s->pos;
            v->unk_AC0 = 0;
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_A80) < 0.75f) {
            v->unk_AA0 = v->unk_A80 = v->unk_A90;
            nav_find_waypoint(s, &v->unk_A80, 1, 0, 6.0f);
            v->unk_AF0 = s->pos;
            v->unk_AC0 = 0;
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_AF0) > 4.0f || v->unk_AC0 >= 11) {
            v->unk_AA0 = v->unk_A80 = v->unk_A90;
            nav_find_waypoint(s, &v->unk_A80, 1, 0, 6.0f);
            v->unk_AF0 = s->pos;
            v->unk_AC0 = 0;
        }
        walker_step_facing_point(s, &v->unk_A80);
        if (v->unk_120 < v->unk_98 * 0.8f) {
            v->unk_AC0++;
        }
        if (drop_ahead_check(s) == 1 &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < 1.3962634f) {
            moby_set_state(s, 0x1F, -1);
            if (s->unk_43 != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_220) < 10.0f &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < 0.2617994f &&
            v->unk_A5C == 0) {
            if (coll_line_us(&s->pos, &v->unk_220, 2, s, 0) == 0) {
                moby_set_state(s, 0xD, -1);
                if (s->unk_43 != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
                }
            }
            if (vec_distance_xy_us(&s->pos, &v->unk_220) < 3.0f) {
                moby_set_state(s, 0x14, -1);
                if (s->unk_43 != 0x16) {
                    moby_anim_blend_us(s, 0x16, 2, 7);
                }
            }
        }
        if (v->unk_A5C && vec_distance_xy_us(&s->pos, &v->unk_220) < 3.0f &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < 0.2617994f) {
            moby_set_state(s, 0x14, -1);
            if (s->unk_43 != 0x16) {
                moby_anim_blend_us(s, 0x16, 2, 7);
            }
        }
        break;
    }
    case 29: {
        vu0_v4 *p;
        p = &((Cuboid *)((u8 *)cuboids_florana_us + (v->unk_B0C << 7)))->position;
        if (vec_distance_xy_us(&s->pos, p) > 0.75f) {
            walker_step_facing_point(s, p);
        } else {
            walker_turn_towards(s, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y));
            if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < 0.2617994f) {
                moby_set_state(s, 0xD, -1);
                if (s->unk_43 != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
                }
            }
        }
        if (!point_in_shape_group(&v->unk_220, v->unk_B08)) {
            moby_set_state(s, 8, -1);
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
        }
        break;
    }
    case 9: {
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * 0.016666668f, 0.0069813174f, 0.20943953f);
        }
        walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * 0.016666668f, 0.0069813174f, 0.20943953f);
        walker_step_facing_point(s, &v->unk_220);
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->unk_43 != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->pos, &v->unk_220) < 3.0f &&
            angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < 0.2617994f) {
            moby_set_state(s, 0x14, -1);
            if (s->unk_43 != 0x16) {
                moby_anim_blend_us(s, 0x16, 2, 7);
            }
        }
        break;
    }
    case 24:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.0044444446f, florana_enemy_walk_speed_us * 0.016666668f, 0.0012605157f, 0.104719765f);
            v->unk_A8 |= 4;
            v->unk_7C = v->unk_78 = 0.7f;
            s->unk_34.H |= 0x100;
            v->unk_80 = 12.566371f;
            v->unk_A8 |= 1;
        }
        vec_set_length_us(&a, &s->unk_C0, 4.0f);
        vec_add_ab(&a, &a, &s->pos);
        walker_frame_move_to(s, &a);
        b = s->pos;
        vec_set_length_us(&c, &s->unk_E0, 0.25f);
        vec_add_ab(&b, &b, &c);
        if (fabs_asm(raycast_down_height_us(&b, 0, s, 0.5f) - s->pos.z) < 5.0f) {
            if (s->unk_43 != 0xF) {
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
            v->unk_80 = 12.566371f;
            s->unk_F0 = 0;
            s->unk_F4 = 0;
            s->angle = angle_add_us(s->angle, 3.1415927f);
        }
        if (moby_anim_frame_number(s) > 3.0f && s->unk_42 == 0xF) {
            c = s->pos;
            vec_set_length_us(&d, &s->unk_E0, 0.25f);
            vec_add_ba(&c, &c, &d);
            t = raycast_down_height_us(&c, 0, s, 0.5f);
            a = s->pos;
            approach_eased_us(&a.z, t, &v->unk_A2C, 0.16666667f, 2.0f, 1.5f);
            vec_sub_ab(&b, &a, &s->pos);
            walker_move_by(s, &b);
        }
        if (s->unk_60 & 2) {
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 6);
            }
            moby_set_state(s, 8, -1);
        }
        break;
    }
    case 30:
        if (moby_state_entered(s) && (u32)(s->unk_94 - 0x17) < 3) {
            v->unk_A8 &= ~4;
            s->unk_34.H &= 0xFEFF;
            v->unk_A8 &= ~1;
            v->unk_80 = 12.566371f;
            s->unk_F0 = 0;
            s->unk_F4 = 0;
            s->angle = angle_add_us(s->angle, 3.1415927f);
        }
        break;
    case 11: {
        Cuboid *rec;
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.011111111f, florana_enemy_run_speed_us * 0.016666668f, 0.0069813174f, 0.20943953f);
        }
        rec = (Cuboid *)((u8 *)cuboids_florana_us + (v->unk_A44 << 7));
        walker_step_facing_point(s, &rec->position);
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->unk_43 != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        if (vec_distance_xy_us(&s->pos, &rec->position) < 0.5f) {
            moby_set_state(s, 0xC, -1);
        }
        break;
    }
    case 12: {
        walker_turn_towards(s, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y));
        if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < 0.2617994f) {
            if (v->unk_A48 == -1 && coll_line_us(&s->pos, &v->unk_220, 2, s, 0) == 0) {
                moby_set_state(s, 0xD, -1);
                if (s->unk_43 != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, 6);
                }
            } else if (point_in_shape_group(&v->unk_220, v->unk_A48) && coll_line_us(&s->pos, &v->unk_220, 2, s, 0) == 0) {
                moby_set_state(s, 0xD, -1);
                if (s->unk_43 != 0x11) {
                    moby_anim_blend_us(s, 0x11, 0, 6);
                }
                if (v->unk_A5C) {
                    v->unk_A44 = -1;
                    moby_set_state(s, 8, -1);
                    if (s->unk_43 != 6) {
                        moby_anim_blend_us(s, 6, 0, 10);
                    }
                }
            } else {
                moby_set_state(s, 0x16, -1);
                if (s->unk_43 != 3) {
                    moby_anim_blend_us(s, 3, 0, 10);
                }
            }
        }
        break;
    }
    case 22: {
        if (point_in_shape_group(&v->unk_220, v->unk_A48) && rand_below_us(5) == 0 && coll_line_us(&s->pos, &v->unk_220, 2, s, 0) == 0) {
            moby_set_state(s, 0xD, -1);
            if (s->unk_43 != 0x11) {
                moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
            }
            if (v->unk_A5C) {
                v->unk_A44 = -1;
                moby_set_state(s, 8, -1);
                if (s->unk_43 != 6) {
                    moby_anim_blend_us(s, 6, 0, 10);
                }
            }
        }
        a = s->pos;
        a.z += v->unk_40;
        if (v->unk_A48 == -1 && coll_line_us(&a, &v->unk_220, 2, s, 0) == 0) {
            moby_set_state(s, 0xD, -1);
            if (s->unk_43 != 0x11) {
                moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
            }
            if (v->unk_A5C) {
                v->unk_A44 = -1;
                moby_set_state(s, 8, -1);
                if (s->unk_43 != 6) {
                    moby_anim_blend_us(s, 6, 0, 10);
                }
            }
        }
        break;
    }
    case 10:
        if (moby_state_entered(s)) {
            walker_set_params(s, 0.011111111f, florana_enemy_run_speed_us * 0.016666668f, 0.0069813174f, 0.20943953f);
        }
        if (walker_follow_path_by_index(s, v->unk_2DC) ||
            (vec_distance_xy_us(&s->pos, &v->unk_220) < 10.0f && v->unk_A5C == 0 && v->unk_A68 == 0) ||
            (v->unk_A5C && vec_distance_xy_us(&s->pos, &v->unk_220) < 4.0f && v->unk_A68 == 0)) {
            moby_set_state(s, 8, -1);
        }
        if (drop_ahead_check(s) == 1) {
            moby_set_state(s, 0x1F, -1);
            if (s->unk_43 != 0xC) {
                moby_anim_blend_us(s, 0xC, 5, 6);
            }
        }
        break;
    case 13: {
        FloranaThrownVars *ch;
        if (anim_frame_reached_us(s, 18.0f) && s->unk_42 == 0x11) {
            ch = (FloranaThrownVars *)v->unk_2E0->pv;
            s->unk_BC = 1;
            v->unk_2E0->state = 0;
            moby_joint_matrix_us(s, 0, &a);
            ch->unk_14 = 0.25f;
            if (vec_distance_xy_us(&s->pos, &v->unk_220) < 6.0f) {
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
            if (s->unk_43 != 0x13) {
                moby_anim_blend_us(s, 0x13, 0, 10);
            }
            moby_set_state(s, 0x11, -1);
            if (rand_below_us(2)) {
                if (s->unk_43 != 0x14) {
                    moby_anim_blend_us(s, 0x14, 0, 10);
                }
                moby_set_state(s, 0x12, -1);
            }
            if (v->unk_A70) {
                if (s->unk_43 != 0x12) {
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
        walker_set_params(s, 0.0044444446f, 0.016666668f, 0.0012605157f, 0.104719765f);
        m = v->unk_2E0;
        t = angle_sub_us(fast_atan2_us(m->position.x - s->pos.x, m->position.y - s->pos.y), s->angle) * 0.5f;
        v->unk_958 = v->unk_9D8 = t;
        a = s->unk_D0;
        vec_set_length_us(&a, &a, 5.0f);
        vec_add_ab(&a, &a, &s->pos);
        walker_step_with_params(s, &a, 0x10, fast_atan2_us(a.x - s->pos.x, a.y - s->pos.y), -1.0f, -1.0f, -1.0f);
        if (s->unk_BC == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->unk_43 != 0x15) {
                moby_anim_blend_us(s, 0x15, 1, 3);
            }
            v->unk_2E0->unk_34.H |= 2;
        }
        break;
    }
    case 18: {
        struct Moby *m;
        f32 t;
        walker_set_params(s, 0.0044444446f, 0.016666668f, 0.0012605157f, 0.104719765f);
        m = v->unk_2E0;
        t = angle_sub_us(fast_atan2_us(m->position.x - s->pos.x, m->position.y - s->pos.y), s->angle) * 0.5f;
        v->unk_958 = v->unk_9D8 = t;
        a = s->unk_D0;
        vec_set_length_us(&a, &a, -5.0f);
        vec_add_ab(&a, &a, &s->pos);
        walker_step_with_params(s, &a, 0x10, fast_atan2_us(a.x - s->pos.x, a.y - s->pos.y), -1.0f, -1.0f, -1.0f);
        if (s->unk_BC == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->unk_43 != 0x15) {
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
            ang = rand_range_signed_us(0.0f, 30.0f) * 0.017453292f;
            ang = angle_add_us(angle_add_us(s->angle, 3.1415927f), ang);
            r = rand_range_us(7.0f, 8.0f);
            qzero(&v->unk_9F0);
            v->unk_9F0.x = fast_cos_us(ang) * r;
            v->unk_9F0.y = fast_sin_us(ang) * r;
            vec_add_ab(&v->unk_9F0, &s->pos, &v->unk_9F0);
        }
        walker_step_facing_point(s, &v->unk_9F0);
        if (vec_distance_xy_us(&s->pos, &v->unk_9F0) < 1.0f ||
            (v->unk_2E0->state == 1 && vec_distance_xy_us(&s->pos, &v->unk_2E0->pos) < 12.0f)) {
            moby_set_state(s, 0xF, -1);
        }
        break;
    }
    case 15: {
        struct Moby *m;
        m = v->unk_2E0;
        walker_turn_towards(s, fast_atan2_us(m->position.x - s->pos.x, m->position.y - s->pos.y));
        if (angle_between_us(s->angle, fast_atan2_us(v->unk_2E0->pos.x - s->pos.x, v->unk_2E0->pos.y - s->pos.y)) < 0.61086524f) {
            moby_set_state(s, 0x10, -1);
            if (s->unk_43 != 0x12) {
                moby_anim_blend_us(s, 0x12, 0, 10);
            }
        }
        break;
    }
    case 16: {
        struct Moby *m;
        f32 t;
        m = v->unk_2E0;
        t = angle_sub_us(fast_atan2_us(m->position.x - s->pos.x, m->position.y - s->pos.y), s->angle) * 0.5f;
        v->unk_958 = v->unk_9D8 = t;
        if (s->unk_BC == 0) {
            moby_set_state(s, 0x13, -1);
            if (s->unk_43 != 0x15) {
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
        if (anim_frame_reached_us(s, 27.0f) && s->unk_42 == 0x15) {
            moby_set_state(s, 8, -1);
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (v->unk_A44 != -1) {
                if (vec_distance_xy_us(&s->pos, &((Cuboid *)((u8 *)cuboids_florana_us + (v->unk_A44 << 7)))->position) > 5.0f) {
                    if (s->unk_43 != 6) {
                        moby_anim_blend_us(s, 6, 0, 10);
                    }
                    moby_set_state(s, 0xB, -1);
                } else {
                    moby_set_state(s, 0xD, -1);
                    if (s->unk_43 != 0x11) {
                        moby_anim_blend_us(s, 0x11, 0, rand_int_us(6, 8));
                    }
                }
            }
            florana_enemy_projectile_trail_reset(v->unk_2E0);
        }
        break;
    case 20:
        if (s->unk_60 & 2) {
            if (s->unk_43 != 4) {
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
        if (s->unk_60 & 2) {
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            moby_set_state(s, 8, -1);
        }
        break;
    case 31: {
        f32 t;
        if (moby_state_entered(s)) {
            v->unk_A10.z = s->pos.z;
        }
        if (s->unk_42 == 0xC) {
            t = moby_anim_frame_number(s);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length_us(&c, &s->unk_C0, 0.21875f);
                vec_add_ba(&a, &s->pos, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased_us(&a.z, v->unk_A10.z + 1.5f, &v->unk_A2C, 0.1875f, 0.375f, 0.1875f);
            }
            if (t == 16.0f) {
                v->unk_A2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased_us(&a.z, raycast_down_height_us(&s->pos, 0, 0, 0.5f), &v->unk_A2C, 0.03125f, 0.375f, 0.28125f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &s->pos);
                walker_move_by(s, &b);
            }
        }
        if (s->unk_60 & 2) {
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (s->unk_94 == 0xA) {
                moby_set_state(s, 0xA, -1);
            } else if (s->unk_94 == 0xB) {
                moby_set_state(s, 0xB, -1);
            } else {
                moby_set_state(s, 8, -1);
            }
            if (s->unk_94 == 6 || s->state2 == 0) {
                moby_set_state(s, 6, -1);
                if (s->unk_43 != 5) {
                    moby_anim_blend_us(s, 5, 0, 10);
                }
            }
        }
        break;
    }
    case 32: {
        f32 t;
        if (moby_state_entered(s)) {
            v->unk_A10.z = s->pos.z;
        }
        if (s->unk_42 == 0xC) {
            t = moby_anim_frame_number(s);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length_us(&c, &s->unk_C0, 0.21875f);
                vec_add_ba(&a, &s->pos, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased_us(&a.z, v->unk_A10.z + 1.5f + 3.0f, &v->unk_A2C, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                v->unk_A2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased_us(&a.z, raycast_down_height_us(&s->pos, 0, 0, 0.5f), &v->unk_A2C, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &s->pos);
                walker_move_by(s, &b);
            }
        }
        if (s->unk_60 & 2) {
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (s->unk_94 == 0xA) {
                moby_set_state(s, 0xA, -1);
            } else if (s->unk_94 == 0xB) {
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
            v->unk_A10.z = s->pos.z;
        }
        if (s->unk_42 == 0xC) {
            t = moby_anim_frame_number(s);
            if (t > 8.0f && t < 24.0f) {
                vec_set_length_us(&c, &s->unk_C0, 0.21875f);
                vec_add_ba(&a, &s->pos, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                approach_eased_us(&a.z, v->unk_A10.z + 1.5f, &v->unk_A2C, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                v->unk_A2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                approach_eased_us(&a.z, raycast_down_height_us(&s->pos, 0, 0, 0.5f), &v->unk_A2C, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &s->pos);
                walker_move_by(s, &b);
            }
        }
        if (s->unk_60 & 2) {
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (s->unk_94 == 0xA) {
                moby_set_state(s, 0xA, -1);
            } else if (s->unk_94 == 0xB) {
                moby_set_state(s, 0xB, -1);
            } else {
                moby_set_state(s, 8, -1);
            }
        }
        break;
    }
    case 35: {
        FloranaPathEntry *pa;
        if (moby_anim_frame_number(s) > 5.0f && s->unk_42 == 7) {
            pa = map_path_table_florana_us[v->unk_A30];
            approach_float_us(&s->pos.z, pa[1].goal.z - 3.75f, 0.33333334f);
            walker_turn_towards(s, fast_atan2_us(pa[2].goal.x - s->pos.x, pa[2].goal.y - s->pos.y));
        }
        if (s->unk_60 & 2) {
            v->unk_A38 = 0;
            moby_set_state(s, 0x24, -1);
            if (s->unk_43 != 8) {
                moby_anim_blend_us(s, 8, 0, 10);
            }
            v->unk_A3C = 0.06666667f;
        }
        break;
    }
    case 36: {
        FloranaPathEntry *pa;
        ball_damage_pushed(s, &s->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        pa = map_path_table_florana_us[v->unk_A30];
        b = s->pos;
        b.z += 4.5f;
        vec_sub_ba(&a, &pa[v->unk_A38 + 2], &pa[v->unk_A38 + 1]);
        vec_set_length_us(&a, &a, v->unk_A3C);
        vec_add_ba(&s->pos, &a, &s->pos);
        v->unk_A3C += 0.0016666667f;
        if (v->unk_A3C > 0.23333335f) {
            v->unk_A3C = 0.23333335f;
        }
        vec_distance_xy_us(&s->pos, &pa[v->unk_A38 + 2]);
        if (vec_distance_xy_us(&s->pos, &pa[v->unk_A38 + 2]) < 0.25f) {
            v->unk_A38++;
            if (v->unk_A38 >= pa[0].path_index - 1) {
                moby_set_state(s, 0x25, -1);
                if (s->unk_43 != 0xB) {
                    moby_anim_blend_us(s, 0xB, 0, 4);
                }
                raycast_down_height_us(&s->pos, 0, 0, 0.5f);
            }
        }
        break;
    }
    case 37: {
        if (moby_state_entered(s)) {
            v->unk_A2C = 0;
        }
        ball_damage_pushed(s, &s->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (moby_anim_frame_number(s) < 16.0f || s->unk_42 != 0xB) {
            {f32 *z = &s->pos.z; void *p = &v->unk_A2C; approach_eased_us(z, raycast_down_height_us(&s->pos, 0, 0, 0.5f), p, 0.0055555557f, 0.010833333f, 0.35000002f);}
            a.x = fast_cos_us(s->angle) * v->unk_A3C;
            a.y = fast_sin_us(s->angle) * v->unk_A3C;
            a.z = 0.0f;
            v->unk_A3C -= 0.0016666667f;
            vec_add_ba(&s->pos, &a, &s->pos);
        }
        anim_frame_reached_us(s, 10.0f);
        if (anim_frame_reached_us(s, 18.0f) && s->unk_42 == 0xB) {
            v->unk_A30 = -1;
            moby_set_state(s, 8, -1);
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 6);
            }
            if (v->unk_2DC != -1) {
                moby_set_state(s, 0xA, -1);
            }
            if (v->unk_A4C == -1) {
                if (angle_between_us(s->angle, fast_atan2_us(v->unk_220.x - s->pos.x, v->unk_220.y - s->pos.y)) < 0.34906584f &&
                    v->unk_A5C == 0 && coll_line_us(&s->pos, &v->unk_220, 2, s, 0) == 0) {
                    if (s->unk_43 != 0x11) {
                        moby_anim_blend_us(s, 0x11, 0, 6);
                    }
                    moby_set_state(s, 0xD, -1);
                }
            } else {
                moby_set_state(s, 0x27, -1);
                v->unk_A30 = v->unk_A4C;
            }
        }
        break;
    }
    case 40: {
        ball_damage_pushed(s, &s->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        approach_float_us(&s->pos.z, raycast_down_height_us(&s->pos, 0, 0, 0.5f), 0.5833334f);
        a.x = fast_cos_us(s->angle) * v->unk_A3C;
        a.y = fast_sin_us(s->angle) * v->unk_A3C;
        a.z = 0.0f;
        vec_add_ba(&s->pos, &a, &s->pos);
        if (abs_asm(s->pos.z - raycast_down_height_us(&s->pos, 0, 0, 0.5f) < 0.1f)) {
            if (s->unk_43 != 0xB) {
                moby_anim_blend_us(s, 0xB, 0, 3);
            }
            moby_set_state(s, 0x26, -1);
        }
        break;
    }
    case 38: {
        ball_damage_pushed(s, &s->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (moby_anim_frame_number(s) < 5.0f || s->unk_42 != 0xB) {
            approach_float_us(&s->pos.z, raycast_down_height_us(&s->pos, 0, 0, 0.5f), 0.13333334f);
            a.x = fast_cos_us(s->angle) * v->unk_A3C;
            a.y = fast_sin_us(s->angle) * v->unk_A3C;
            a.z = 0.0f;
            vec_add_ba(&s->pos, &a, &s->pos);
        }
        if (s->unk_60 & 2) {
            moby_set_state(s, 8, -1);
            if (s->unk_43 != 6) {
                moby_anim_blend_us(s, 6, 0, 10);
            }
            if (v->unk_2DC != -1) {
                moby_set_state(s, 0xA, -1);
            }
            if (v->unk_A4C != -1) {
                moby_set_state(s, 0x27, -1);
                v->unk_A30 = v->unk_A4C;
            }
        }
        break;
    }
    case 39: {
        vu0_v4 *p;
        p = &map_path_table_florana_us[v->unk_A30][1].goal;
        walker_step_facing_point(s, p);
        if (vec_distance_xy_us(&s->pos, p) <= v->unk_A4) {
            v->unk_A4C = -1;
            moby_set_state(s, 0x23, -1);
            if (s->unk_43 != 7) {
                moby_anim_blend_us(s, 7, 0, 10);
            }
        }
        break;
    }
    }

    if ((u32)(s->state - 0x20) >= 2 && height_above_ground(&s->pos, 0, 0) < 0.1f && s->state2 != 4 && s->state2 != 3 &&
        (collision_hit_material_us() == 0 || collision_hit_material_us() == 1)) {
        moby_set_state(s, 0x1B, 4);
        if (s->unk_43 != 0xA) {
            moby_anim_blend_us(s, 0xA, 0, 6);
        }
        a = s->pos;
        fx_ring_spawn_level(&a, 3, 3.25f, 1.025f);
        for (i = 0; i < 3; i++) {
            b.x = s->pos.x + rand_range_us(-0.3f, 0.3f);
            b.y = s->pos.y + rand_range_us(-0.3f, 0.3f);
            b.z = s->pos.z;
            particle_spawn_ripple(&b, &s->pos.z, -1, rand_range_us(0.5f, 0.75f), 5250.0f);
        }
        for (j = 0; j < 16; j++) {
            ang = rand_angle_us();
            r = rand_range_us(0.0f, 0.050000004f);
            b.x = fast_cos_us(ang) * r;
            b.y = fast_sin_us(ang) * r;
            b.z = rand_range_us(0.050000004f, 0.13333334f);
            c.x = s->pos.x + b.x * 8.0f;
            c.y = s->pos.y + b.x * 8.0f;
            c.z = s->pos.z - rand_range_us(0.0f, 0.2f);
            n = rand_below_us(2);
            particle_spawn_falling_us(&c, &b, n, rand_int_us(90, 120));
        }
    }
    florana_enemy_post_update_us(s);
}
/* localdecomp:end func_L02_00347610 */
