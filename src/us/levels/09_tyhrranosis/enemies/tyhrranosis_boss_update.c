#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/enemies_types.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L09_003B6D38 */
#include "vu0.h"


typedef union VI_T {
    vu0_v4 v;
    I2_T i;
} VI_T;

typedef struct Moby_T Moby_T;
typedef struct Pv_T Pv_T;

typedef struct Cls_T {
    u8 pad0[0x10];
    s32 unk_10;
    u8 pad14[0x44 - 0x14];
    u16 H044;
} Cls_T;

struct Moby_T {
    u8 pad0[8];
    f32 unk_08;
    u8 padC[4];
    vu0_v4 pos;
    u8 unk_20;
    u8 pad21[2];
    u8 unk_23;
    Cls_T *cls;
    u8 pad28[0x34 - 0x28];
    u16 H034;
    u8 pad36[0x42 - 0x36];
    u8 unk_42;
    u8 unk_43;
    u8 pad44[0x48 - 0x44];
    f32 unk_48;
    u8 pad4C[0x60 - 0x4C];
    u8 unk_60;
    u8 pad61[0x68 - 0x61];
    Pv_T *pv;
    u8 pad6C[0x94 - 0x6C];
    u8 unk_94;
    u8 unk_95;
    u8 pad96[2];
    s32 unk_98;
    u8 pad9C[0xBC - 0x9C];
    u8 unk_BC;
    u8 padBD;
    u8 unk_BE;
    u8 padBF;
    u8 padC0[0xD0 - 0xC0];
    vu0_v4 unk_D0;
    u8 padE0[0x10];
    vu0_v4 facing;
};

struct Pv_T {
    u8 pad0[0x30 - 0x0];
    /* 0x030 */ f32 health;
    u8 pad34[0xD0 - 0x34];
    u8 unk_D0[1];
    u8 padD1[0x12C - 0xD1];
    /* 0x12C */ f32 heavy_hit_share;
    u8 pad130[0x1B4 - 0x130];
    /* 0x1B4 */ f32 brake;
    u8 pad1B8[0x1C4 - 0x1B8];
    /* 0x1C4 */ f32 stop_distance;
    /* 0x1C8 */ s32 walker_flags;
    u8 pad1CC[0x254 - 0x1CC];
    /* 0x254 */ PathEnt_T * P254;
    /* 0x258 */ s16 path_point;
    /* 0x25A */ s16 path_end_point;
    /* 0x25C */ f32 goal_distance;
    u8 pad260[0xBE8 - 0x260];
    /* 0xBE8 */ f32 unk_BE8;
    u8 padBEC[0xC30 - 0xBEC];
    /* 0xC30 */ f32 unk_C30;
    u8 padC34[0xC50 - 0xC34];
    u8 unk_C50[1];
    u8 padC51[0xC80 - 0xC51];
    u8 unk_C80[1];
    u8 padC81[0xC98 - 0xC81];
    /* 0xC98 */ s32 path_index;
    u8 unk_C9C[1];
    u8 padC9D[0xCC8 - 0xC9D];
    /* 0xCC8 */ f32 unk_CC8;
    /* 0xCCC */ f32 unk_CCC;
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ s32 area_index;
    u8 goal[1];
    u8 padCD9[0xCDC - 0xCD9];
    /* 0xCDC */ f32 unk_CDC;
    /* 0xCE0 */ s32 unk_CE0;
    /* 0xCE4 */ s32 unk_CE4;
    /* 0xCE8 */ s32 unk_CE8;
    /* 0xCEC */ s32 unk_CEC;
    /* 0xCF0 */ s32 unk_CF0;
    /* 0xCF4 */ s32 unk_CF4;
    /* 0xCF8 */ s32 unk_CF8;
    /* 0xCFC */ s32 cuboid_index;
    /* 0xD00 */ s32 unk_D00;
    /* 0xD04 */ s32 unk_D04;
    /* 0xD08 */ s32 unk_D08;
    /* 0xD0C */ s32 cuboid_index2;
    /* 0xD10 */ s32 cuboid_index3;
    /* 0xD14 */ s32 cuboid_index4;
    /* 0xD18 */ s32 unk_D18;
    /* 0xD1C */ s32 cuboid_index5;
    /* 0xD20 */ s32 moby_group;
    u8 padD24[0xD28 - 0xD24];
    /* 0xD28 */ s32 moby_group2;
    /* 0xD2C */ s8 unk_D2C;
    /* 0xD2D */ u8 unk_D2D;
    /* 0xD2E */ u8 unk_D2E;
    /* 0xD2F */ s8 unk_D2F;
    /* 0xD30 */ s16 timer;
    u8 padD32[0xD34 - 0xD32];
    /* 0xD34 */ s16 timer2;
    /* 0xD36 */ s16 timer3;
    /* 0xD38 */ s16 unk_D38;
    u8 padD3A[0xD3C - 0xD3A];
    /* 0xD3C */ f32 unk_D3C;
    /* 0xD40 */ u8 unk_D40;
    /* 0xD41 */ u8 unk_D41;
    /* 0xD42 */ u8 unk_D42;
    u8 padD43[0xD4C - 0xD43];
    /* 0xD4C */ f32 unk_D4C;
    /* 0xD50 */ s32 moby_group3;
    /* 0xD54 */ s32 area_index2;
    u8 padD58[0xD5A - 0xD58];
    /* 0xD5A */ s16 unk_D5A;
    u8 padD5C[0xD60 - 0xD5C];
    /* 0xD60 */ vu0_v4 unk_D60;
};


typedef struct Snd_T {
    u8 pad0[0x1034];
    u32 unk_1034;
    u8 pad1038[0x1040 - 0x1038];
    u32 unk_1040;
    u8 pad1044[0x104C - 0x1044];
    u32 unk_104C;
    u8 pad1050[0x12480 - 0x1050];
    u16 H12480;
    u8 pad12482[0x1248C - 0x12482];
    u16 H1248C;
    u8 pad1248E[0x12498 - 0x1248E];
    u16 H12498;
} Snd_T;


extern struct Hero hero_us;
extern u8 hero_position_us[];
extern Snd_T help_slots_us;
extern s32 player_bolts_us[];
extern u8 story_flags_us[];
extern s32 D_00142C38[];
extern Ptr_T *D_001A73E8[];
extern s32 no_look_timer_us[];
extern s32 level_current_us;
extern u8 *moby_array_base_tyhrranosis_us;
extern s32 moby_group_last_index_tyhrranosis_us;
extern Rec80_T *cuboids_tyhrranosis_us;
extern struct CameraTransform camera_transform_tyhrranosis_us[];
__asm__(".extern D_L09_001E2C00, 16");
extern u16 *moby_groups_tyhrranosis_us[];
extern s32 *map_path_table_tyhrranosis_us[];
__asm__(".extern D_L09_0021E6C0, 16");
extern u8 boss_path_links_five_us[];
extern u8 boss_path_links_ten_us[];
extern vu0_v4 D_L09_001D66B0_003B6D38 __attribute__((section(".sdata")));
extern s32 boss_attack_state_choices_us[];
extern s32 boss_attack_repeat_counts_us[];
extern vu0_v4 D_L09_001DE6E0_003B6D38 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6E0_003B6D38, 8");
extern vu0_v4 D_L09_001DE6F0_003B6D38 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6F0_003B6D38, 8");
extern vu0_v4 D_L09_001DE710_003B6D38 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE710_003B6D38, 8");
extern f32 D_L09_001DE720_003B6D38;
__asm__(".extern D_L09_001DE720_003B6D38, 4");
extern f32 boss_walk_first_footfall_frame_us;
__asm__(".extern D_L09_001DE724, 4");
extern f32 boss_run_second_footfall_frame_us;
__asm__(".extern D_L09_001DE728, 4");
extern f32 boss_run_first_footfall_frame_us;
__asm__(".extern D_L09_001DE72C, 4");

extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 timer_tick_short_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void objectives_refresh_all_us(void);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void matrix_from_angles_xyz_us(void *, void *);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void moby_update_bounds_us(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern void help_show(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_substate(void *, s32);
extern void moby_set_phase(u8 *, u8);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_phase_entered(void *);
extern s32 point_in_shape_group(void *, s32);
extern s32 walker_step_facing_point(void *, void *);
extern void walker_step_in_place(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path(void *, void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void class_sounds_stop(s32, void *);
extern void moby_sounds_stop(void *, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void hero_move_to(void *, s32, f32);
extern void hero_state_stop_or_run_us(void);
extern void item_machine_init(void *);
extern void item_machine_request_item(u8 *a0, s32 a1);
extern void camera_flythrough_reset(s32);
extern s32 camera_flythrough_ending(s32);
extern s32 boss_common_update_us(u8 *);
extern void boss_defeat_us(u8 *);
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 boss_at_health_threshold(void *);
extern void boss_redirect_walker(void *, void *, s32, void *);
extern void boss_stomp_damage(void *);
extern void boss_front_damage(void *);
extern void boss_front_damage_push(void *);
extern s32 boss_enter_aim_pose_us(void *, void *);
extern s32 boss_leave_aim_pose_us(void *);
extern void boss_fire_homing_shot_us(void *, s32, s32, s32, s32);
extern void boss_fire_bolts_us(void *, s32, s32);
extern s32 boss_start_chase_us(void *, void *, s32, void *);
extern void boss_start_retreat_us(void *, void *, s32, void *, s32);
extern s32 boss_advance_stage(void *);
extern s32 boss_movement_states(void *, void *, s32, void *, s32);
extern void func_L09_003BD860_003B6D38(void *, void *, s32, void *, void *, void *, s32);
extern void boss_sweep_aim_us(void *);
extern void boss_chase_camera_update_us(void *);
extern void boss_set_chase_speed_us(void *);
extern s32 boss_is_hero_close_ahead(void *);
extern void boss_landing_dust_us(void *);
extern void boss_footstep_dust_us(void *, s32, f32, f32);
extern s32 tyhrranosis_boss_linked_moby_trigger(void *, s32);
extern s32 tyhrranosis_boss_linked_moby_finish(void *);
extern void tyhrranosis_boss_group_activate(void *);
extern void camera_set_class_data_byte_tyhrranosis(s32, s32);

/* Per-frame update of a large armed enemy, probably the level's boss. The sub-state picks the
   stage of the fight (which starts its attacks), the state runs movement, cutscenes and jumps,
   and the phase runs the current attack with the linked weapon moby. */
void tyhrranosis_boss_update_us(struct Moby *s) {
    VI_T a;
    VI_T b;
    VI_T c;
    VI_T d;
    VI_T e;
    VI_T f;
    VI_T g;
    Pv_T *v;
    struct Moby *bm;

    if (boss_common_update_us((u8 *)s)) {
        return;
    }
    v = s->pvar;
    bm = &((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CD0];
    switch (s->behavior) {
    case 0:
        if (moby_substate_entered(s)) {
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups_tyhrranosis_us[v->moby_group2];
                while ((v->moby_group2 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->moby_group2 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->moby_group2])) {
                    m = &((struct Moby *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    item_machine_request_item((u8 *)m, 0);
                    lp++;
                }
            }
            v->heavy_hit_share = 1.5f;
            s->position.z = 340.0f;
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CF0], 1);
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CE8], 1);
            s->mode_flags |= 0x41;
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups_tyhrranosis_us[v->moby_group];
                while ((v->moby_group & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->moby_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->moby_group])) {
                    m = &((struct Moby *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->collision = 0;
                    lp++;
                    m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    m->mode_flags |= 2;
                }
            }
            hero_us.health = player_bolts_us[2];
            moby_set_state(s, 2, -1);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    case 1: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (moby_substate_entered(s)) {
            v->unk_D42 &= 0xFE;
            v->unk_D4C = 0.85f;
            moby_set_state(s, 0xD, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 0xD && (v->unk_D42 & 2)) {
            if (boss_start_chase_us(s, v->unk_C80, 5, boss_path_links_five_us)) {
                moby_set_state(s, 0xE, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->state == 0xC && (v->unk_D42 & 2)) {
            boss_start_retreat_us(s, v->unk_C80, 5, boss_path_links_five_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->unk_C80, 5, boss_path_links_five_us, 6)) {
            func_L09_003BD860_003B6D38(s, v->unk_C80, 5, boss_path_links_five_us, &t0, &t1, 1);
        }
        if (timer_tick_short_us(&v->timer) ||
            (D_001A73E8[0] != 0 && (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33)) ||
            boss_at_health_threshold(s)) {
            v->unk_D42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 2);
            v->unk_D4C = 0.65f;
        }
        break;
    }
    case 2: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (moby_substate_entered(s)) {
            v->unk_D42 &= 0xFE;
        } else if (s->state == 0xD && (v->unk_D42 & 2)) {
            if (boss_start_chase_us(s, v->unk_C80, 5, boss_path_links_five_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->state == 0xC && (v->unk_D42 & 2)) {
            boss_start_retreat_us(s, v->unk_C80, 5, boss_path_links_five_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->unk_C80, 5, boss_path_links_five_us, 5)) {
            func_L09_003BD860_003B6D38(s, v->unk_C80, 5, boss_path_links_five_us, &t0, &t1, 1);
        }
        if (s->class_byte != 5 &&
            (timer_tick_short_us(&v->timer) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33)) ||
             boss_at_health_threshold(s))) {
            v->unk_D42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 3);
            v->unk_D4C = 0.5f;
        }
        break;
    }
    case 3: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (moby_substate_entered(s)) {
            v->unk_D42 &= 0xFE;
        } else if (s->state == 0xD && (v->unk_D42 & 2)) {
            if (boss_start_chase_us(s, v->unk_C80, 5, boss_path_links_five_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->state == 0xC && (v->unk_D42 & 2)) {
            boss_start_retreat_us(s, v->unk_C80, 5, boss_path_links_five_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->unk_C80, 5, boss_path_links_five_us, 4)) {
            func_L09_003BD860_003B6D38(s, v->unk_C80, 5, boss_path_links_five_us, &t0, &t1, 1);
        }
        if (s->class_byte != 5 &&
            (timer_tick_short_us(&v->timer) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33)) ||
             boss_at_health_threshold(s))) {
            v->unk_D42 |= 1;
        }
        if (boss_at_health_threshold(s) && hero_us.health > 0 && hero_us.state != 0x6A && hero_us.state != 0x7D) {
            moby_set_state(s, 1, 4);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    }
    case 4:
        if (moby_substate_entered(s)) {
            if (v->unk_D5A != -1) {
                sound_stop_us(v->unk_D5A);
                v->unk_D5A = -1;
            }
            moby_set_state(s, 5, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 5 && camera_flythrough_finished(v->unk_D00)) {
            v->unk_D42 &= 0xFE;
            moby_set_state(s, 6, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 6 && s->class_byte == 0xB && camera_flythrough_finished(v->unk_D04)) {
            v->unk_D42 &= 0xFE;
            moby_set_state(s, 7, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 7 && camera_flythrough_finished(v->unk_D08)) {
            hero_state_stop_or_run_us();
            v->unk_D42 &= 0xFE;
            moby_set_state(s, 0x14, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 0x14 && ((v->unk_D42 & 2) || point_in_cuboid_us(hero_position_us, v->cuboid_index4, 0))) {
            class_sounds_stop(8, s);
            moby_set_state(s, 8, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 8 && camera_flythrough_finished(v->unk_D18)) {
            Rec80_T *r;

            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups_tyhrranosis_us[v->moby_group3];
                while ((v->moby_group3 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->moby_group3 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->moby_group3])) {
                    m = &((struct Moby *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->collision = 0;
                    lp++;
                    m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    m->collision = 0;
                    m->mode_flags |= 2;
                }
            }
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->cuboid_index5 << 7));
            hero_state_stop_or_run_us();
            hero_teleport(&r->position, &r->angles, 0, 0);
            moby_set_state(s, 1, 5);
            moby_set_phase((u8 *)s, 0);
            v->unk_D4C = 0.35f;
        }
        break;
    case 5: {
        a.i = *(I2_T *)boss_attack_state_choices_us;
        b.i = *(I2_T *)boss_attack_repeat_counts_us;

        if (moby_substate_entered(s)) {
            v->unk_D42 &= 0xFE;
            moby_set_state(s, 0xD, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 0xD && (v->unk_D42 & 2)) {
            if (boss_start_chase_us(s, v->unk_C9C, 10, boss_path_links_ten_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->state == 0xC && (v->unk_D42 & 2)) {
            boss_start_retreat_us(s, v->unk_C9C, 10, boss_path_links_ten_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->unk_C9C, 10, boss_path_links_ten_us, 3)) {
            func_L09_003BD860_003B6D38(s, v->unk_C9C, 10, boss_path_links_ten_us, &a.i, &b.i, 2);
        }
        if (s->class_byte != 6 &&
            (timer_tick_short_us(&v->timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33 || D_001A73E8[0]->oclass == 0x1C0C)) ||
             boss_at_health_threshold(s))) {
            v->unk_D42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 6);
            v->unk_D4C = 0.15f;
        }
        break;
    }
    case 6: {
        a.i = *(I2_T *)boss_attack_state_choices_us;
        c.i = *(I2_T *)boss_attack_repeat_counts_us;

        if (moby_substate_entered(s)) {
            v->unk_D42 &= 0xFE;
        } else if (s->state == 0xD && (v->unk_D42 & 2)) {
            if (boss_start_chase_us(s, v->unk_C9C, 10, boss_path_links_ten_us)) {
                moby_set_state(s, 0xF, -1);
                moby_set_phase((u8 *)s, 1);
            }
        } else if (s->state == 0xC && (v->unk_D42 & 2)) {
            boss_start_retreat_us(s, v->unk_C9C, 10, boss_path_links_ten_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_advance_stage(s) && !boss_movement_states(s, v->unk_C9C, 10, boss_path_links_ten_us, 2)) {
            func_L09_003BD860_003B6D38(s, v->unk_C9C, 10, boss_path_links_ten_us, &a.i, &c.i, 2);
        }
        if (s->class_byte != 6 &&
            (timer_tick_short_us(&v->timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33 || D_001A73E8[0]->oclass == 0x1C0C)) ||
             boss_at_health_threshold(s))) {
            v->unk_D42 |= 1;
        }
        if (boss_at_health_threshold(s)) {
            moby_set_substate(s, 7);
            v->unk_D4C = 0.0f;
        }
        break;
    }
    case 7: {
        a.i = *(I2_T *)boss_attack_state_choices_us;
        d.i = *(I2_T *)boss_attack_repeat_counts_us;

        if (moby_substate_entered(s)) {
            v->unk_D42 &= 0xFE;
        } else if (s->state == 0xD && (v->unk_D42 & 2)) {
            boss_plan_route((u8 *)s, (s32)v->unk_C9C, 10, (s32)boss_path_links_ten_us, 0);
            v->unk_D38 = rand_int_us(5, 10) * 60.0f;
            v->timer = rand_int_us(15, 25) * 60.0f;
            v->timer2 = 0;
            v->unk_D40 = 0;
            if (camera_transform_tyhrranosis_us->unk_144 == bm) {
                camera_transform_tyhrranosis_us->unk_144 = 0;
            }
            if (camera_transform_tyhrranosis_us->unk_144 == 0) {
                camera_transform_tyhrranosis_us->unk_144 = s;
                camera_transform_tyhrranosis_us->unk_148 = 0;
            }
            moby_set_state(s, 0xE, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (s->state == 0xC && (v->unk_D42 & 2)) {
            boss_start_retreat_us(s, v->unk_C9C, 10, boss_path_links_ten_us, 1);
            moby_set_state(s, 0x10, -1);
            moby_set_phase((u8 *)s, 1);
        } else if (!boss_movement_states(s, v->unk_C9C, 10, boss_path_links_ten_us, 1)) {
            func_L09_003BD860_003B6D38(s, v->unk_C9C, 10, boss_path_links_ten_us, &a.i, &d.i, 2);
        }
        if (s->class_byte != 6 &&
            (timer_tick_short_us(&v->timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33 || D_001A73E8[0]->oclass == 0x1C0C)) ||
             boss_at_health_threshold(s))) {
            v->unk_D42 |= 1;
        }
        break;
    }
    case 9:
        if (moby_substate_entered(s)) {
            if (v->unk_D40 == 0) {
                moby_anim_blend_us(s, 4, 0, 5);
            } else {
                moby_anim_blend_us(s, 5, 0, 5);
            }
            moby_anim_blend_us(bm, 0, 0, 5);
        }
        s->class_byte = 0;
        s->state = 1;
        if (D_00142C38[0] & 0x01000000) {
            tyhrranosis_boss_group_activate(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CE0]);
            tyhrranosis_boss_group_activate(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CE4]);
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CE0]);
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups_tyhrranosis_us[v->moby_group2];
                while ((v->moby_group2 & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->moby_group2 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->moby_group2])) {
                    m = &((struct Moby *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    lp++;
                    item_machine_init(m);
                    m->collision = 0;
                    m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                }
            }
            moby_remove_us(s);
            return;
        }
        break;
    }

    v->unk_D42 &= 0xF9;
    switch (s->state) {
    case 2:
        if (v->area_index != -1 && point_in_shape_group(hero_position_us, v->area_index)) {
            s32 i;

            if (story_flags_us[0x3C] & 1) {
                camera_flythrough_start(v->unk_CF4);
                moby_set_state(s, 3, -1);
            } else {
                camera_flythrough_reset(v->unk_CF8);
                camera_flythrough_start(v->unk_CF8);
                moby_set_state(s, 4, -1);
            }
            for (i = 0; i < 7; i++) {
                if ((u32)i < 8 && ((story_flags_us[0x3C] >> i) & 1)) {
                    story_flags_us[0x3C] &= ~(1 << i);
                    objectives_refresh_all_us();
                    if ((u32)(i + 1) < 8) {
                        story_flags_us[0x3C] |= 1 << (i + 1);
                    }
                    objectives_refresh_all_us();
                    break;
                }
            }
        }
        break;
    case 3:
        if (((s->pending_flags ^ 1) & 1) && camera_flythrough_ending(v->unk_CF4)) {
            Rec80_T *r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->cuboid_index << 7));

            hero_teleport(&r->position, &r->angles, 0x74, 0);
            moby_play_sound_us(8, 4, s);
            moby_state_entered(s);
        } else if (camera_flythrough_finished(v->unk_CF4)) {
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CF0]);
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CE8]);
            s->mode_flags &= 0xFFBE;
            class_sounds_stop(8, s);
            if (camera_transform_tyhrranosis_us->unk_144 == 0) {
                camera_transform_tyhrranosis_us->unk_144 = s;
                camera_transform_tyhrranosis_us->unk_148 = 0;
            }
            moby_set_state(s, 1, 1);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    case 4:
        if (camera_flythrough_ending(v->unk_CF8)) {
            Rec80_T *r;

            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CF0]);
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CE8]);
            s->mode_flags &= 0xFFBE;
            if (camera_transform_tyhrranosis_us->unk_144 == 0) {
                camera_transform_tyhrranosis_us->unk_144 = s;
                camera_transform_tyhrranosis_us->unk_148 = 0;
            }
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->cuboid_index << 7));
            hero_teleport(&r->position, &r->angles, 0x74, 0);
            moby_set_state(s, 1, 1);
            moby_set_phase((u8 *)s, 0);
        }
        break;
    case 5:
        if (moby_state_entered(s)) {
            v->unk_D42 &= 0xFE;
            camera_flythrough_reset(v->unk_D00);
            camera_flythrough_start(v->unk_D00);
            v->timer3 = 0x3C;
            v->unk_D4C = 0.5f;
        } else if (timer_tick_short_us(&v->timer3)) {
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CE8], 0);
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CEC], 0);
        } else if (((v->unk_D42 ^ 1) & 1) && camera_flythrough_ending(v->unk_D00)) {
            Rec80_T *r;

            moby_sounds_stop(s, 1);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->cuboid_index2 << 7));
            hero_teleport(&r->position, &r->angles, 0x74, 0);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->cuboid_index3 << 7));
            s->position = r->position;
            s->rotation = r->angles;
            moby_anim_blend_us(s, 8, 0, 0);
            v->unk_D41 = 0;
            v->unk_C30 = 0.0f;
            v->unk_D40 = 1;
            matrix_from_angles_xyz_us(v->unk_C50, &D_L09_001D66B0_003B6D38);
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups_tyhrranosis_us[v->moby_group];
                while ((v->moby_group & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->moby_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->moby_group])) {
                    m = &((struct Moby *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
                    lp++;
                    if (m == 0) {
                        break;
                    }
                    m->mode_flags &= 0xFFBE;
                    m->mode_flags |= m->pclass->mode_flags & 0x1000;
                    m->collision = m->pclass->collision;
                    m->mode_flags &= 0xFFFD;
                }
            }
            v->unk_D42 |= 1;
        }
        break;
    case 6:
        if (moby_state_entered(s)) {
            moby_anim_blend_us(s, 8, 0, 0);
        } else if (s->class_byte == 1) {
            v->unk_BE8 = DEG_TO_RAD(90.0f);
            if (timer_tick_short_us(&v->timer3)) {
                v->timer3 = 0xB4;
                moby_set_phase((u8 *)s, 0xB);
            }
        }
        break;
    case 7:
        if (moby_state_entered(s)) {
            bm->rotation.z = 0.0f;
            hero_move_to(&D_L09_001DE710_003B6D38, 0, -DEG_TO_RAD(179.914f));
            v->unk_C30 = 0.0f;
            matrix_from_angles_xyz_us(v->unk_C50, &D_L09_001D66B0_003B6D38);
            v->timer2 = 0x1AE;
            v->timer3 = 0x14;
            v->timer = 0x3E;
            v->unk_D42 |= 1;
        }
        boss_fire_homing_shot_us(s, 0, 0, 0, 1);
        no_look_timer_us[0] = 3;
        break;
    case 8:
        if (moby_state_entered(s)) {
            v->unk_D42 &= 0xFE;
            camera_flythrough_reset(v->unk_D18);
            camera_flythrough_start(v->unk_D18);
        } else if (((v->unk_D42 ^ 1) & 1) && camera_flythrough_ending(v->unk_D18)) {
            Rec80_T *r;
            PathEnt_T *pa;

            bm->rotation.z = 0.0f;
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array_base_tyhrranosis_us)[v->unk_CEC]);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->cuboid_index4 << 7));
            hero_teleport(&r->position, &r->angles, 0, 0);
            r = (Rec80_T *)((u8 *)cuboids_tyhrranosis_us + (v->cuboid_index5 << 7));
            hero_move_to(&r->position, 0, r->angles.z);
            pa = (PathEnt_T *)map_path_table_tyhrranosis_us[v->path_index];
            s->position = pa[pa[0].n].v;
            s->rotation.z = DEG_TO_RAD(270.0f);
            v->timer2 = 0x2D;
            s->mode_flags &= 0xFFBE;
            v->unk_D2C = 1;
            v->unk_CDC = 0.0f;
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups_tyhrranosis_us[v->moby_group];
                while ((v->moby_group & 0xFF) != 0xFF && moby_group_last_index_tyhrranosis_us >= v->moby_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups_tyhrranosis_us[v->moby_group])) {
                    m = &((struct Moby *)moby_array_base_tyhrranosis_us)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->collision = 0;
                    lp++;
                    m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(m, 1);
                    m->mode_flags |= 2;
                }
            }
            v->P254 = 0;
            moby_anim_blend_us(s, 8, 0, 0);
            v->unk_C30 = 0.0f;
            matrix_from_angles_xyz_us(v->unk_C50, &D_L09_001D66B0_003B6D38);
            v->unk_D42 |= 1;
        } else if ((v->unk_D42 & 1) && s->class_byte == 1) {

            v->unk_BE8 = DEG_TO_RAD(25.0f);
            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = -DEG_TO_RAD(1.0f);
            a.v.x = v->unk_CDC;
            {
                f32 t = angle_sub_us(s->rotation.z, DEG_TO_RAD(97.5f));

                angle_approach(&a.v, angle_sub_us(fast_atan2_us(hero_us.pos.x - bm->position.x, hero_us.pos.y - bm->position.y), t),
                              v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            }
            v->unk_CDC = a.v.x;
            matrix_from_angles_xyz_us(v->unk_C50, &a.v);
            hero_us.look_lockout = 3;
            if (timer_tick_short_us(&v->timer2)) {
                moby_set_phase((u8 *)s, 0xC);
            }
        }
        break;
    case 9:
        if (moby_state_entered(s) || (s->anim_flags & 2)) {
            moby_anim_blend_us(s, 0, 0, 10);
            s->anim_speed = 1.0f;
            if (s->anim_flags & 2) {
                v->unk_D42 |= 2;
            }
        }
        break;
    case 10:
        if (moby_state_entered(s) || (s->anim_flags & 2)) {
            moby_anim_blend_us(s, 8, 0, 10);
            s->anim_speed = 0.5f;
            if (s->anim_flags & 2) {
                v->unk_D42 |= 2;
            }
        }
        break;
    case 11:
        if (moby_state_entered(s)) {
            moby_anim_blend_us(s, 1, 0, 10);
            s->anim_speed = 1.0f;
        }
        walker_step_in_place(s);
        if (anim_frame_reached_us(s, 15.0f)) {
            moby_play_sound_us(1, 4, s);
        }
        if (s->anim_flags & 2) {
            class_sounds_stop(1, s);
            v->unk_D42 |= 2;
        }
    case 12:
        if (moby_state_entered(s)) {
            moby_anim_blend_us(s, 1, 0, 10);
            s->anim_speed = 1.0f;
        }
        if (s->cur_seq == 1) {
            walker_step_in_place(s);
            if (anim_frame_reached_us(s, 15.0f)) {
                moby_play_sound_us(1, 4, s);
            }
            if (s->anim_flags & 2) {
                v->walker_flags &= ~0x404;
                class_sounds_stop(1, s);
                moby_anim_blend_us(s, 0xA, 0, 10);
                s->anim_speed = 1.0f;
            }
        } else if (s->cur_seq == 0xA) {
            f32 t = moby_anim_frame_number(s);

            if (t >= 14.0f && t <= 22.0f) {
                s->position.z += 0.5f;
            }
            if (s->anim_flags & 2) {
                moby_anim_blend_us(s, 8, 0, 0);
                s->position.z = 340.0f;
                v->unk_D42 |= 2;
            }
        }
        break;
    case 13:
        if (moby_state_entered(s)) {
            v->walker_flags &= ~0x404;
            s->position.z = 340.0f;
            moby_anim_blend_us(s, 6, 0, 10);
            s->anim_speed = 1.0f;
        }
        if (s->cur_seq == 6) {
            f32 t = moby_anim_frame_number(s);

            if (t >= 9.0f && t <= 17.0f) {
                s->position.z -= 0.5f;
            }
            boss_landing_dust_us(s);
            boss_front_damage_push(s);
            if (s->anim_flags & 2) {
                moby_anim_blend_us(s, 1, 0, 10);
                s->anim_speed = 1.0f;
            }
        } else if (s->cur_seq == 1) {
            walker_step_in_place(s);
            if (anim_frame_reached_us(s, 15.0f)) {
                moby_play_sound_us(1, 4, s);
            }
            if (s->anim_flags & 2) {
                class_sounds_stop(1, s);
                v->unk_D42 |= 2;
            }
        }
        break;
    case 14:
        if (moby_state_entered(s)) {
            v->walker_flags &= ~0x404;
            walker_set_params(s, 0.004861111287027597f, 0.09166666865348816f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            v->brake = 1.0f;
            moby_anim_blend_us(s, 2, 0, 10);
            s->anim_speed = 1.0f;
        }
        boss_front_damage(s);
        boss_footstep_dust_us(s, 0, boss_walk_first_footfall_frame_us, D_L09_001DE720_003B6D38);
        v->stop_distance = 4.0f;
        if (walker_follow_path(s, v->P254)) {
            v->unk_D42 |= 2;
        }
        v->stop_distance = 1.0f;
        break;
    case 15:
        if (moby_state_entered(s)) {
            v->walker_flags &= ~0x404;
            walker_set_params(s, 0.009999999776482582f, 0.20000001788139343f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(240.0f) * NTSC_FRAME_TIME);
            v->brake = 1.0f;
            moby_anim_blend_us(s, 3, 0, 10);
            s->anim_speed = 1.0f;
        }
        boss_front_damage(s);
        boss_footstep_dust_us(s, 1, boss_run_first_footfall_frame_us, boss_run_second_footfall_frame_us);
        v->stop_distance = 4.0f;
        if (walker_follow_path(s, v->P254)) {
            v->unk_D42 |= 2;
        }
        v->stop_distance = 1.0f;
        break;
    case 16:
        if (moby_state_entered(s)) {
            v->walker_flags |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            v->brake = 1.0f;
            moby_anim_blend_us(s, 7, 0, 10);
            s->anim_speed = 1.0f;
        }
        v->stop_distance = 4.0f;
        if (walker_follow_path(s, v->P254)) {
            v->unk_D42 |= 2;
        }
        v->stop_distance = 1.0f;
        break;
    case 17:
        if (moby_state_entered(s)) {
            v->walker_flags |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            v->brake = 1.0f;
            moby_anim_blend_us(s, 7, 0, 10);
            s->anim_speed = 1.0f;
        }
        if (v->P254 != 0) {
            v->stop_distance = 4.0f;
            if (walker_follow_path(s, v->P254)) {
                v->unk_D42 |= 2;
            }
            v->stop_distance = 1.0f;
        } else if (v->unk_D41 != 2) {

            a.v.x = v->unk_CC8;
            a.v.y = v->unk_CCC;
            a.v.z = 340.0f;
            a.v.w = 0.0f;
            if (walker_step_facing_point(s, &a.v)) {
                v->unk_D42 |= 2;
            }
        }
        break;
    case 18: {

        if (moby_state_entered(s)) {
            v->walker_flags |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            v->brake = 1.0f;
            moby_anim_blend_us(s, 7, 0, 10);
            s->anim_speed = 1.0f;
            v->unk_CC8 = s->position.x;
            v->unk_CCC = s->position.y;
        }
        a.v.x = v->unk_CC8;
        a.v.y = v->unk_CCC;
        a.v.z = 340.0f;
        a.v.w = 0.0f;
        if (vec_distance_xy_us(&s->position, &a.v) < v->stop_distance) {
            f32 ang = rand_angle_us();
            f32 r = rand_range_us(5.0f, 10.0f);

            a.v.x = fast_cos_us(ang) * r;
            a.v.y = fast_sin_us(ang) * r;
            vec_add_ab(&a.v, &a.v, &D_L09_001DE6F0_003B6D38);
            if (!point_in_shape_group(&a.v, v->area_index2)) {
                a.v = D_L09_001DE6F0_003B6D38;
            }
            v->unk_CC8 = a.v.x;
            v->unk_CCC = a.v.y;
        }
        walker_step_facing_point(s, &a.v);
        break;
    }
    case 19:
        if (moby_state_entered(s)) {
            v->walker_flags |= 0x404;
            walker_set_params(s, 0.015000000596046448f, 0.30000001192092896f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            v->brake = 1.0f;
            moby_anim_blend_us(s, 7, 0, 10);
            s->anim_speed = 1.0f;
            walker_set_path(s, v->P254, v->path_point, v->path_point);
            walker_follow_path(s, v->P254);
            v->timer3 = 10;
            v->unk_D3C = 0.1f;
        }
        if (v->goal_distance > v->stop_distance) {
            walker_follow_path(s, v->P254);
        } else if (!timer_tick_short_us(&v->timer3)) {
            f32 t = (f32)v->timer3 * v->unk_D3C;

            a.v = v->P254[v->path_end_point + 1].v;
            b.v = s->position;
            math_lerp_vec4_us(&s->position, &a.v, &b.v, t);
        } else {
            v->unk_D42 |= 2;
        }
        break;
    case 20:
        if (moby_state_entered(s)) {
            PathEnt_T *pa;

            s->opacity = 0x80;
            pa = (PathEnt_T *)map_path_table_tyhrranosis_us[v->path_index];
            walker_set_path(s, pa, pa[0].n - 1, 0);
            camera_scripted_set(0, &s->position, &s->rotation, 1, 0, 0);
            camera_set_class_data_byte_tyhrranosis(0, 1);
            s->mode_flags |= 0x41;
            v->unk_D2C = 0;
            v->walker_flags |= 0x404;
            walker_set_params(s, 0.004861111287027597f, 0.09166666865348816f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            v->timer2 = 0x78;
            v->unk_D2D = 0;
            v->timer = 0;
            help_slots_us.H1248C = 0;
            help_slots_us.H12498 = 0;
            help_slots_us.H12480 = 0;
            moby_play_sound_us(1, 4, s);
            v->unk_D5A = -1;
            v->unk_D60 = s->rotation;
        }
        hero_us.look_lockout = 3;
        boss_chase_camera_update_us(s);
        boss_set_chase_speed_us(s);
        if (s->class_byte != 0xA) {
            moby_set_phase((u8 *)s, 0xA);
        }
        if (timer_tick_short_us(&v->timer2) && v->unk_D5A == -1) {
            class_sounds_stop(1, s);
            v->unk_D5A = moby_play_sound_us(8, 4, s);
        }
        if (hero_us.pos.x > 265.0f && timer_tick_short_us(&v->timer)) {
            if (help_slots_us.H1248C == 0) {
                if (!(help_slots_us.unk_1040 & (1 << level_current_us))) {
                    help_show(0x1861, 0x15A);
                }
            } else if (help_slots_us.H12498 == 0) {
                if (!(help_slots_us.unk_104C & (1 << level_current_us))) {
                    help_show(0x1862, 0x15B);
                }
            } else if (help_slots_us.H12480 == 0 && !(help_slots_us.unk_1034 & (1 << level_current_us))) {
                help_show(0x1860, 0x159);
            }
            v->timer = 0xB4;
        }
        if (walker_follow_path(s, v->P254)) {
            v->unk_D42 |= 2;
        }
        break;
    case 21: {
        s32 n;
        f32 t;

        if (moby_state_entered(s)) {
            v->walker_flags &= ~0x404;
            walker_set_params(s, 0.005833333358168602f, 0.11666667461395264f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
            v->brake = 1.0f;
            moby_anim_blend_us(s, 9, 0, 10);
            s->anim_speed = 0.75f;
        }
        n = 0;
        t = moby_anim_frame_number(s);
        v->stop_distance = 4.0f;
        if (t > 0.0f && t < 31.0f) {
            n = walker_follow_path(s, v->P254);
            boss_front_damage(s);
        } else if (t > 31.0f && t < 40.0f) {
            walker_step_in_place(s);
            boss_stomp_damage(s);
            boss_front_damage(s);
        } else if (t > 40.0f && t < 54.0f) {
            n = walker_follow_path(s, v->P254);
            boss_front_damage(s);
        } else if (t > 54.0f && t < 71.0f) {
            walker_step_in_place(s);
            boss_stomp_damage(s);
            boss_front_damage(s);
        } else if (t > 71.0f) {
            n = walker_follow_path(s, v->P254);
            boss_front_damage(s);
        }
        if (n) {
            u8 *x = s->behavior < 4 ? v->unk_C80 : v->unk_C9C;
            u8 *tb = s->behavior < 4 ? boss_path_links_five_us : boss_path_links_ten_us;

            boss_redirect_walker(s, x, s->behavior < 4 ? 5 : 10, tb);
        }
        v->stop_distance = 1.0f;
        if (s->anim_flags & 2) {
            v->unk_D42 |= 2;
        }
        break;
    }
    case 22: {
        s32 n;

        if (moby_state_entered(s)) {
            v->heavy_hit_share = 1.5f;
        }
        n = enemy_knockback_update(s, v->unk_D0);
        if (((n & 1) || v->health <= 0.0f) && hero_us.health > 0 && hero_us.state != 0x6A && hero_us.state != 0x7D) {
            boss_defeat_us((u8 *)s);
        } else if (n & 2) {
            v->heavy_hit_share = 0.05f;
            moby_set_state(s, s->prev_state, -1);
        }
        break;
    }
    case 23: {
        s32 n;

        if (moby_state_entered(s)) {
            v->heavy_hit_share = 1.5f;
        }
        n = enemy_knockback_update(s, v->unk_D0);
        if ((n & 1) || v->health <= 0.0f) {
            boss_defeat_us((u8 *)s);
        } else if (n & 2) {
            v->heavy_hit_share = 0.05f;
            moby_set_state(s, s->prev_state, -1);
        }
        break;
    }
    }

    switch (s->class_byte) {
    case 1:
        if (moby_phase_entered(s) || (bm->anim_flags & 2)) {
            moby_anim_blend_us(bm, 0, 0, 5);
        }
        break;
    case 2:
        if (moby_phase_entered(s) || (bm->anim_flags & 2)) {
            moby_anim_blend_us(bm, 0, 0, 5);
        }
        if (boss_leave_aim_pose_us(s)) {
            v->unk_D42 |= 4;
            moby_set_phase((u8 *)s, 1);
        }
        break;
    case 3:
    case 4: {
        vu0_v4 *p;

        if (moby_phase_entered(s)) {
            v->timer3 = 3;
            v->unk_D2E = 0;
            if (v->unk_D41 == 0) {
                v->unk_CDC = 0.0f;
            }
            vec_sub_ab(&a.v, &bm->position, hero_position_us);
            v->unk_D2F = vec3_dot_us(&bm->matrix[1], &a.v) > 0.0f ? -1 : 1;
            moby_anim_blend_us(bm, 0, 0, 10);
        }
        p = 0;
        if (v->unk_D41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = -DEG_TO_RAD(1.0f);
            a.v.x = v->unk_CDC;
            {
                f32 t = angle_sub_us(s->rotation.z, DEG_TO_RAD(90.0f));

                angle_approach(&a.v, angle_sub_us(fast_atan2_us(hero_us.pos.x - bm->position.x, hero_us.pos.y - bm->position.y), t),
                              v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            }
            p = &a.v;
            v->unk_CDC = a.v.x;
        }
        if (boss_enter_aim_pose_us(s, p)) {
            boss_sweep_aim_us(s);
            boss_fire_bolts_us(s, s->class_byte == 4, 0);
            v->unk_D42 |= 4;
        }
        break;
    }
    case 5:
    case 6: {
        vu0_v4 *p;
        s32 i;
        f32 ang;
        f32 r0;
        f32 r1;
        f32 best;

        if (moby_phase_entered(s)) {
            v->timer3 = 3;
            v->unk_D2E = 0;
            if (v->unk_D41 == 0) {
                v->unk_CDC = 0.0f;
            }
            moby_anim_blend_us(bm, 0, 0, 10);
        }
        p = 0;
        if (v->unk_D41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            b.v = s->behavior < 4 ? D_L09_001DE6E0_003B6D38 : D_L09_001DE6F0_003B6D38;
            vec_sub_ab(&e.v, &bm->position, &b.v);
            f.v.x = v->unk_CC8;
            f.v.y = v->unk_CCC;
            f.v.z = 340.0f;
            f.v.w = 0.0f;
            vec_sub_ab(&f.v, &f.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * DEG_TO_RAD(1.0f);
                g.v.x = fast_cos_us(ang);
                g.v.y = fast_sin_us(ang);
                g.v.z = 0.0f;
                r0 = vec3_dot_us(&g.v, &e.v);
                r1 = vec3_dot_us(&g.v, &f.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = angle_add_us((f32)i * 90.0f * DEG_TO_RAD(1.0f), DEG_TO_RAD(180.0f));
                    break;
                }
            }
            a.v.y = -DEG_TO_RAD(1.0f);
            a.v.x = v->unk_CDC;
            angle_approach(&a.v, angle_sub_us(s->rotation.z, best), v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME,
                              DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            p = &a.v;
            v->unk_CDC = a.v.x;
        }
        if (boss_enter_aim_pose_us(s, p)) {
            boss_fire_bolts_us(s, s->class_byte == 6, 0);
            v->unk_D42 |= 4;
        }
        break;
    }
    case 7: {

        if (moby_phase_entered(s)) {
            v->timer3 = 0x2D;
            v->unk_D2D = 0;
            if (v->unk_D41 == 0) {
                v->unk_CDC = 0.0f;
            }
            moby_anim_blend_us(bm, 0, 0, 10);
        }
        a.v = D_L09_001D66B0_003B6D38;
        a.v.y = -DEG_TO_RAD(1.0f);
        a.v.x = v->unk_CDC;
        angle_approach(&a.v,
                          angle_sub_us(fast_atan2_us(hero_us.pos.x - bm->position.x, hero_us.pos.y - bm->position.y), s->rotation.z),
                          v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
        v->unk_CDC = a.v.x;
        if (boss_enter_aim_pose_us(s, &a.v)) {
            matrix_from_angles_xyz_us(v->unk_C50, &a.v);
            boss_fire_homing_shot_us(s, 0, 0, 0, 0);
            v->unk_D42 |= 4;
        }
        break;
    }
    case 8: {
        vu0_v4 *p;

        if (moby_phase_entered(s)) {
            v->timer3 = 0x2D;
            v->unk_D2E = 0;
            if (v->unk_D41 == 0) {
                v->unk_CDC = 0.0f;
            }
            vec_sub_ab(&a.v, &bm->position, hero_position_us);
            v->unk_D2F = vec3_dot_us(&bm->matrix[1], &a.v) > 0.0f ? -1 : 1;
            moby_anim_blend_us(bm, 0, 0, 10);
        }
        p = 0;
        if (v->unk_D41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = -DEG_TO_RAD(1.0f);
            a.v.x = v->unk_CDC;
            {
                f32 t = angle_sub_us(s->rotation.z, DEG_TO_RAD(90.0f));

                angle_approach(&a.v, angle_sub_us(fast_atan2_us(hero_us.pos.x - bm->position.x, hero_us.pos.y - bm->position.y), t),
                              v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            }
            p = &a.v;
            v->unk_CDC = a.v.x;
        }
        if (boss_enter_aim_pose_us(s, p)) {
            boss_sweep_aim_us(s);
            boss_fire_homing_shot_us(s, 0, 0, 0, 1);
            v->unk_D42 |= 4;
        }
        break;
    }
    case 9: {
        vu0_v4 *p;
        s32 i;
        f32 ang;
        f32 r0;
        f32 r1;
        f32 best;

        if (moby_phase_entered(s)) {
            v->timer3 = 0x2D;
            if (v->unk_D41 == 0) {
                v->unk_CDC = 0.0f;
            }
            moby_anim_blend_us(bm, 0, 0, 10);
        }
        p = 0;
        if (v->unk_D41 == 2) {
            a.v = D_L09_001D66B0_003B6D38;
            b.v = s->behavior < 4 ? D_L09_001DE6E0_003B6D38 : D_L09_001DE6F0_003B6D38;
            vec_sub_ab(&c.v, &bm->position, &b.v);
            d.v.x = v->unk_CC8;
            d.v.y = v->unk_CCC;
            d.v.z = 340.0f;
            d.v.w = 0.0f;
            vec_sub_ab(&d.v, &d.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * DEG_TO_RAD(1.0f);
                e.v.x = fast_cos_us(ang);
                e.v.y = fast_sin_us(ang);
                e.v.z = 0.0f;
                r0 = vec3_dot_us(&e.v, &c.v);
                r1 = vec3_dot_us(&e.v, &d.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = angle_add_us((f32)i * 90.0f * DEG_TO_RAD(1.0f), DEG_TO_RAD(180.0f));
                    break;
                }
            }
            a.v.y = -DEG_TO_RAD(1.0f);
            a.v.x = v->unk_CDC;
            angle_approach(&a.v, angle_sub_us(s->rotation.z, best), v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME,
                              DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            p = &a.v;
            v->unk_CDC = a.v.x;
        }
        if (boss_enter_aim_pose_us(s, p)) {
            boss_fire_homing_shot_us(s, 0, 0, 0, 0);
            v->unk_D42 |= 4;
        }
        break;
    }
    case 10:
        if (moby_phase_entered(s)) {
            v->unk_D2D = 0;
            v->timer3 = 0x2D;
            moby_anim_blend_us(bm, 4, 0, 0);
        }
        if (v->unk_D2D >= 2) {
            s32 n = boss_is_hero_close_ahead(s);

            if (rand_below_us(5) || n) {
                boss_fire_homing_shot_us(s, 0, (n ^ 1) & 0xFF, n, 0);
                break;
            }
        }
        boss_fire_homing_shot_us(s, 0, 0, 0, 1);
        break;
    case 11:
        if (moby_phase_entered(s)) {
            moby_anim_blend_us(bm, 0, 0, 10);
        }
        v->unk_BE8 = DEG_TO_RAD(90.0f);
        if (anim_frame_reached_us(bm, 1.0f)) {
            boss_fire_homing_shot_us(s, 1, 0, 0, 0);
        } else if (anim_frame_reached_us(bm, 8.0f)) {
            moby_anim_blend_us(bm, (bm->prev_seq ^ 3) ? 3 : 4, 0, 10);
        }
        break;
    case 12:
        if (moby_phase_entered(s)) {
            v->unk_D2E = 0;
            v->unk_D2F = -1;
            moby_anim_blend_us(bm, 3, 0, 10);
        }
        if (v->unk_D2E == 0) {
            v->unk_BE8 = DEG_TO_RAD(25.0f);
            boss_sweep_aim_us(s);
            if (anim_frame_reached_us(bm, 1.0f)) {
                boss_fire_homing_shot_us(s, 0, 0, 0, 1);
            } else if (anim_frame_reached_us(bm, 8.0f)) {
                moby_anim_blend_us(bm, (bm->prev_seq ^ 3) ? 3 : 4, 0, 10);
            }
        } else {

            a.v = D_L09_001D66B0_003B6D38;
            a.v.y = 0.0f;
            a.v.x = v->unk_CDC;
            angle_approach(&a.v, a.v.y, v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            v->unk_CDC = a.v.x;
            matrix_from_angles_xyz_us(v->unk_C50, &a.v);
        }
        break;
    case 14:
        break;
    }

    if (v->health <= 0.0f && hero_us.health > 0 && hero_us.state != 0x6A && hero_us.state != 0x7D) {
        boss_defeat_us((u8 *)s);
    }
    moby_update_bounds_us(s);
    if (v->unk_D41 == 1) {
        s->bsphere.z += v->unk_C30 * 0.5f;
    }
}
/* localdecomp:end func_L09_003B6D38 */
