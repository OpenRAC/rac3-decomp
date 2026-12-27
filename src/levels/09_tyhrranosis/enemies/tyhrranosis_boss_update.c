#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/spline.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/tyhrranosis_path.h"
#include "structs/tyhrranosis_records.h"
#include "vu0.h"
#include "structs/enemies_types.h"
#include "structs/cuboid.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L09_003B8580 */
#include "vu0.h"


typedef union VI_T {
    vu0_v4 v;
    I2_T i;
} VI_T;

typedef struct Pv_T Pv_T;

typedef struct Cls_T {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x44 - 0x14];
    u16 H044;
} Cls_T;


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
    /* 0x1C4 */ f32 arrive_radius;
    /* 0x1C8 */ s32 walker_flags;
    u8 pad1CC[0x254 - 0x1CC];
    /* 0x254 */ PathEnt_T * path;
    /* 0x258 */ s16 path_point;
    /* 0x25A */ s16 path_end_point;
    /* 0x25C */ f32 goal_distance;
    u8 pad260[0xBE8 - 0x260];
    /* 0xBE8 */ f32 unk_BE8;
    u8 padBEC[0xC30 - 0xBEC];
    /* 0xC30 */ f32 body_offset;
    u8 padC34[0xC50 - 0xC34];
    u8 quat[1];
    u8 padC51[0xC80 - 0xC51];
    u8 unk_C80[1];
    u8 padC81[0xC98 - 0xC81];
    /* 0xC98 */ s32 path_index;
    u8 unk_C9C[1];
    u8 padC9D[0xCC8 - 0xC9D];
    /* 0xCC8 */ f32 wander_x;
    /* 0xCCC */ f32 wander_y;
    /* 0xCD0 */ s32 weapon_index;
    /* 0xCD4 */ s32 area_index;
    u8 goal[1];
    u8 padCD9[0xCDC - 0xCD9];
    /* 0xCDC */ f32 aim_angle;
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
    /* 0xD28 */ s32 item_machine_group;
    /* 0xD2C */ s8 weapon_attached;
    /* 0xD2D */ u8 shots_fired;
    /* 0xD2E */ u8 sweeps_done;
    /* 0xD2F */ s8 sweep_direction;
    /* 0xD30 */ s16 attack_timer;
    u8 padD32[0xD34 - 0xD32];
    /* 0xD34 */ s16 timer;
    /* 0xD36 */ s16 cooldown;
    /* 0xD38 */ s16 unk_D38;
    u8 padD3A[0xD3C - 0xD3A];
    /* 0xD3C */ f32 unk_D3C;
    /* 0xD40 */ u8 retreating;
    /* 0xD41 */ u8 aim_state;
    /* 0xD42 */ u8 ai_flags;
    u8 padD43[0xD4C - 0xD43];
    /* 0xD4C */ f32 health_threshold;
    /* 0xD50 */ s32 moby_group2;
    /* 0xD54 */ s32 area_index2;
    u8 padD58[0xD5A - 0xD58];
    /* 0xD5A */ s16 sound_slot;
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


extern struct Hero hero;
extern u8 hero_position[];
extern Snd_T help_slots;
extern s32 player_bolts[];
extern u8 story_flags[];
extern s32 D_00142C38[];
extern Ptr_T *D_001A73E8[];
extern s32 no_look_timer[];
extern s32 level_current;
extern u8 *moby_array;
extern s32 moby_group_last_index;
extern Cuboid *cuboids;
extern struct CameraTransform camera_transform_tyhrranosis[];
__asm__(".extern D_L09_001E2B80, 16");
extern u16 *moby_groups[];
extern s32 *map_path_table[];
__asm__(".extern D_L09_0021E640, 16");
extern u8 boss_path_links_five[];
extern u8 boss_path_links_ten[];
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern s32 boss_attack_state_choices[];
extern s32 boss_attack_repeat_counts[];
extern vu0_v4 boss_arena_center_early __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6A0, 8");
extern vu0_v4 boss_arena_center_late __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6B0, 8");
extern vu0_v4 boss_hero_goal_position __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6D0, 8");
extern f32 boss_walk_second_footfall_frame;
__asm__(".extern D_L09_001DE6E0, 4");
extern f32 boss_walk_first_footfall_frame;
__asm__(".extern D_L09_001DE6E4, 4");
extern f32 boss_run_second_footfall_frame;
__asm__(".extern D_L09_001DE6E8, 4");
extern f32 boss_run_first_footfall_frame;
__asm__(".extern D_L09_001DE6EC, 4");

extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void objectives_refresh_all(void);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void matrix_from_angles_xyz(void *, void *);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void moby_update_bounds(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern void help_show(s32, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_substate(void *, s32);
extern void moby_set_phase(struct Moby *, u8);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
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
extern void hero_state_stop_or_run(void);
extern void item_machine_init(void *);
extern void item_machine_request_item(u8 *a0, s32 a1);
extern void camera_flythrough_reset(s32);
extern s32 camera_flythrough_ending(s32);
extern s32 boss_common_update(struct BossCommonBoss *);
extern void boss_defeat(struct Moby *);
extern void boss_plan_route(u8 *, s32, s32, s32, s32);
extern s32 boss_at_health_threshold(void *);
extern void boss_redirect_walker(void *, void *, s32, void *);
extern void boss_stomp_damage(void *);
extern void boss_front_damage(void *);
extern void boss_front_damage_push(void *);
extern s32 boss_enter_aim_pose(void *, void *);
extern s32 boss_leave_aim_pose(void *);
extern void boss_fire_homing_shot(void *, s32, s32, s32, s32);
extern void boss_fire_bolts(void *, s32, s32);
extern s32 boss_start_chase(void *, void *, s32, void *);
extern void boss_start_retreat(void *, void *, s32, void *, s32);
extern s32 boss_advance_stage(void *);
extern s32 boss_movement_states(void *, void *, s32, void *, s32);
extern void boss_attack_states(void *, void *, s32, void *, void *, void *, s32);
extern void boss_sweep_aim(void *);
extern void boss_chase_camera_update(void *);
extern void boss_set_chase_speed(void *);
extern s32 boss_is_hero_close_ahead(void *);
extern void boss_landing_dust(void *);
extern void boss_footstep_dust(void *, s32, f32, f32);
extern s32 tyhrranosis_boss_linked_moby_trigger(void *, s32);
extern s32 tyhrranosis_boss_linked_moby_finish(void *);
extern void tyhrranosis_boss_group_activate(void *);
extern void camera_set_class_data_byte_tyhrranosis(s32, s32);

/* Per-frame update of a large armed enemy, probably the level's boss. The sub-state picks the
   stage of the fight (which starts its attacks), the state runs movement, cutscenes and jumps,
   and the phase runs the current attack with the linked weapon moby. */
void tyhrranosis_boss_update(struct Moby *boss) {
    VI_T scratch;
    VI_T b;
    VI_T c;
    VI_T d;
    VI_T e;
    VI_T f;
    VI_T g;
    Pv_T *pvars;
    struct Moby *weapon;

    if (boss_common_update(boss)) {
        return;
    }
    pvars = boss->pvar;
    weapon = &((struct Moby *)moby_array)[pvars->weapon_index];
    switch (boss->behavior) {
    case 0:
        if (moby_substate_entered(boss)) {
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups[pvars->item_machine_group];
                while ((pvars->item_machine_group & 0xFF) != 0xFF && moby_group_last_index >= pvars->item_machine_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->item_machine_group])) {
                    m = &((struct Moby *)moby_array)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    item_machine_request_item((u8 *)m, 0);
                    lp++;
                }
            }
            pvars->heavy_hit_share = 1.5f;
            boss->position.z = 340.0f;
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array)[pvars->unk_CF0], 1);
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array)[pvars->unk_CE8], 1);
            boss->mode_flags |= 0x41;
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups[pvars->moby_group];
                while ((pvars->moby_group & 0xFF) != 0xFF && moby_group_last_index >= pvars->moby_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->moby_group])) {
                    m = &((struct Moby *)moby_array)[*lp & 0x7FFF];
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
            hero.health = player_bolts[2];
            moby_set_state(boss, 2, -1);
            moby_set_phase(boss, 0);
        }
        break;
    case 1: {
        s32 attack_phase = 3;
        s32 attack_repeats = 4;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            pvars->health_threshold = 0.85f;
            moby_set_state(boss, 0xD, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->unk_C80, 5, boss_path_links_five)) {
                moby_set_state(boss, 0xE, -1);
                moby_set_phase(boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->unk_C80, 5, boss_path_links_five, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase(boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->unk_C80, 5, boss_path_links_five, 6)) {
            boss_attack_states(boss, pvars->unk_C80, 5, boss_path_links_five, &attack_phase, &attack_repeats, 1);
        }
        if (timer_tick_short(&pvars->attack_timer) ||
            (D_001A73E8[0] != 0 && (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33)) ||
            boss_at_health_threshold(boss)) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 2);
            pvars->health_threshold = 0.65f;
        }
        break;
    }
    case 2: {
        s32 attack_phase = 3;
        s32 attack_repeats = 4;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->unk_C80, 5, boss_path_links_five)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase(boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->unk_C80, 5, boss_path_links_five, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase(boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->unk_C80, 5, boss_path_links_five, 5)) {
            boss_attack_states(boss, pvars->unk_C80, 5, boss_path_links_five, &attack_phase, &attack_repeats, 1);
        }
        if (boss->class_byte != 5 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 3);
            pvars->health_threshold = 0.5f;
        }
        break;
    }
    case 3: {
        s32 attack_phase = 3;
        s32 attack_repeats = 4;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->unk_C80, 5, boss_path_links_five)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase(boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->unk_C80, 5, boss_path_links_five, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase(boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->unk_C80, 5, boss_path_links_five, 4)) {
            boss_attack_states(boss, pvars->unk_C80, 5, boss_path_links_five, &attack_phase, &attack_repeats, 1);
        }
        if (boss->class_byte != 5 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss) && hero.health > 0 && hero.state != 0x6A && hero.state != 0x7D) {
            moby_set_state(boss, 1, 4);
            moby_set_phase(boss, 0);
        }
        break;
    }
    case 4:
        if (moby_substate_entered(boss)) {
            if (pvars->sound_slot != -1) {
                sound_stop(pvars->sound_slot);
                pvars->sound_slot = -1;
            }
            moby_set_state(boss, 5, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 5 && camera_flythrough_finished(pvars->unk_D00)) {
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 6, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 6 && boss->class_byte == 0xB && camera_flythrough_finished(pvars->unk_D04)) {
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 7, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 7 && camera_flythrough_finished(pvars->unk_D08)) {
            hero_state_stop_or_run();
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 0x14, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 0x14 && ((pvars->ai_flags & 2) || point_in_cuboid(hero_position, pvars->cuboid_index4, 0))) {
            class_sounds_stop(8, boss);
            moby_set_state(boss, 8, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 8 && camera_flythrough_finished(pvars->unk_D18)) {
            Cuboid *r;

            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups[pvars->moby_group2];
                while ((pvars->moby_group2 & 0xFF) != 0xFF && moby_group_last_index >= pvars->moby_group2 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->moby_group2])) {
                    m = &((struct Moby *)moby_array)[*lp & 0x7FFF];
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
            r = ((u8 *)cuboids + (pvars->cuboid_index5 << 7));
            hero_state_stop_or_run();
            hero_teleport(&r->position, &r->angles, 0, 0);
            pvars->body_offset = 0.0f;
            matrix_from_angles_xyz(pvars->quat, &zero_vector);
            moby_set_state(boss, 1, 5);
            moby_set_phase(boss, 0);
            pvars->health_threshold = 0.35f;
        }
        break;
    case 5: {
        scratch.i = *(I2_T *)boss_attack_state_choices;
        b.i = *(I2_T *)boss_attack_repeat_counts;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            moby_set_state(boss, 0xD, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->unk_C9C, 10, boss_path_links_ten)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase(boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->unk_C9C, 10, boss_path_links_ten, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase(boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->unk_C9C, 10, boss_path_links_ten, 3)) {
            boss_attack_states(boss, pvars->unk_C9C, 10, boss_path_links_ten, &scratch.i, &b.i, 2);
        }
        if (boss->class_byte != 6 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33 || D_001A73E8[0]->oclass == 0x1C0C)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 6);
            pvars->health_threshold = 0.15f;
        }
        break;
    }
    case 6: {
        scratch.i = *(I2_T *)boss_attack_state_choices;
        c.i = *(I2_T *)boss_attack_repeat_counts;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            if (boss_start_chase(boss, pvars->unk_C9C, 10, boss_path_links_ten)) {
                moby_set_state(boss, 0xF, -1);
                moby_set_phase(boss, 1);
            }
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->unk_C9C, 10, boss_path_links_ten, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase(boss, 1);
        } else if (!boss_advance_stage(boss) && !boss_movement_states(boss, pvars->unk_C9C, 10, boss_path_links_ten, 2)) {
            boss_attack_states(boss, pvars->unk_C9C, 10, boss_path_links_ten, &scratch.i, &c.i, 2);
        }
        if (boss->class_byte != 6 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33 || D_001A73E8[0]->oclass == 0x1C0C)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        if (boss_at_health_threshold(boss)) {
            moby_set_substate(boss, 7);
            pvars->health_threshold = 0.0f;
        }
        break;
    }
    case 7: {
        scratch.i = *(I2_T *)boss_attack_state_choices;
        d.i = *(I2_T *)boss_attack_repeat_counts;

        if (moby_substate_entered(boss)) {
            pvars->ai_flags &= 0xFE;
        } else if (boss->state == 0xD && (pvars->ai_flags & 2)) {
            boss_plan_route(boss, pvars->unk_C9C, 10, boss_path_links_ten, 0);
            pvars->unk_D38 = rand_int(5, 10) * 50.0f;
            pvars->attack_timer = rand_int(15, 25) * 50.0f;
            pvars->timer = 0;
            pvars->retreating = 0;
            if (camera_transform_tyhrranosis->unk_144 == weapon) {
                camera_transform_tyhrranosis->unk_144 = 0;
            }
            if (camera_transform_tyhrranosis->unk_144 == 0) {
                camera_transform_tyhrranosis->unk_144 = boss;
                camera_transform_tyhrranosis->unk_148 = 0;
            }
            moby_set_state(boss, 0xE, -1);
            moby_set_phase(boss, 1);
        } else if (boss->state == 0xC && (pvars->ai_flags & 2)) {
            boss_start_retreat(boss, pvars->unk_C9C, 10, boss_path_links_ten, 1);
            moby_set_state(boss, 0x10, -1);
            moby_set_phase(boss, 1);
        } else if (!boss_movement_states(boss, pvars->unk_C9C, 10, boss_path_links_ten, 1)) {
            boss_attack_states(boss, pvars->unk_C9C, 10, boss_path_links_ten, &scratch.i, &d.i, 2);
        }
        if (boss->class_byte != 6 &&
            (timer_tick_short(&pvars->attack_timer) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->oclass == 0x19DF || D_001A73E8[0]->oclass == 0x1B33 || D_001A73E8[0]->oclass == 0x1C0C)) ||
             boss_at_health_threshold(boss))) {
            pvars->ai_flags |= 1;
        }
        break;
    }
    case 9:
        if (moby_substate_entered(boss)) {
            if (pvars->retreating == 0) {
                moby_anim_blend(boss, 4, 0, 4);
            } else {
                moby_anim_blend(boss, 5, 0, 4);
            }
            moby_anim_blend(weapon, 0, 0, 4);
        }
        boss->class_byte = 0;
        boss->state = 1;
        if (D_00142C38[0] & 0x01000000) {
            tyhrranosis_boss_group_activate(&((struct Moby *)moby_array)[pvars->unk_CE0]);
            tyhrranosis_boss_group_activate(&((struct Moby *)moby_array)[pvars->unk_CE4]);
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array)[pvars->unk_CE0]);
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups[pvars->item_machine_group];
                while ((pvars->item_machine_group & 0xFF) != 0xFF && moby_group_last_index >= pvars->item_machine_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->item_machine_group])) {
                    m = &((struct Moby *)moby_array)[*lp & 0x7FFF];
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
            moby_remove(boss);
            return;
        }
        break;
    }

    pvars->ai_flags &= 0xF9;
    switch (boss->state) {
    case 2:
        if (pvars->area_index != -1 && point_in_shape_group(hero_position, pvars->area_index)) {
            s32 i;

            if (story_flags[0x3C] & 1) {
                camera_flythrough_start(pvars->unk_CF4);
                moby_set_state(boss, 3, -1);
            } else {
                camera_flythrough_reset(pvars->unk_CF8);
                camera_flythrough_start(pvars->unk_CF8);
                moby_set_state(boss, 4, -1);
            }
            for (i = 0; i < 7; i++) {
                if ((u32)i < 8 && ((story_flags[0x3C] >> i) & 1)) {
                    story_flags[0x3C] &= ~(1 << i);
                    objectives_refresh_all();
                    if ((u32)(i + 1) < 8) {
                        story_flags[0x3C] |= 1 << (i + 1);
                    }
                    objectives_refresh_all();
                    break;
                }
            }
        }
        break;
    case 3:
        if (((boss->pending_flags ^ 1) & 1) && camera_flythrough_ending(pvars->unk_CF4)) {
            Cuboid *r = ((u8 *)cuboids + (pvars->cuboid_index << 7));

            hero_teleport(&r->position, &r->angles, 0x74, 0);
            moby_play_sound(8, 4, boss);
            moby_state_entered(boss);
        } else if (camera_flythrough_finished(pvars->unk_CF4)) {
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array)[pvars->unk_CF0]);
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array)[pvars->unk_CE8]);
            boss->mode_flags &= 0xFFBE;
            class_sounds_stop(8, boss);
            if (camera_transform_tyhrranosis->unk_144 == 0) {
                camera_transform_tyhrranosis->unk_144 = boss;
                camera_transform_tyhrranosis->unk_148 = 0;
            }
            moby_set_state(boss, 1, 1);
            moby_set_phase(boss, 0);
        }
        break;
    case 4:
        if (camera_flythrough_ending(pvars->unk_CF8)) {
            Cuboid *r;

            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array)[pvars->unk_CF0]);
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array)[pvars->unk_CE8]);
            boss->mode_flags &= 0xFFBE;
            if (camera_transform_tyhrranosis->unk_144 == 0) {
                camera_transform_tyhrranosis->unk_144 = boss;
                camera_transform_tyhrranosis->unk_148 = 0;
            }
            r = ((u8 *)cuboids + (pvars->cuboid_index << 7));
            hero_teleport(&r->position, &r->angles, 0x74, 0);
            moby_set_state(boss, 1, 1);
            moby_set_phase(boss, 0);
        }
        break;
    case 5:
        if (moby_state_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            camera_flythrough_reset(pvars->unk_D00);
            camera_flythrough_start(pvars->unk_D00);
            pvars->cooldown = 0x32;
            pvars->health_threshold = 0.5f;
        } else if (timer_tick_short(&pvars->cooldown)) {
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array)[pvars->unk_CE8], 0);
            tyhrranosis_boss_linked_moby_trigger(&((struct Moby *)moby_array)[pvars->unk_CEC], 0);
        } else if (((pvars->ai_flags ^ 1) & 1) && camera_flythrough_ending(pvars->unk_D00)) {
            Cuboid *r;

            moby_sounds_stop(boss, 1);
            r = ((u8 *)cuboids + (pvars->cuboid_index2 << 7));
            hero_teleport(&r->position, &r->angles, 0x74, 0);
            r = ((u8 *)cuboids + (pvars->cuboid_index3 << 7));
            boss->position = r->position;
            boss->rotation = r->angles;
            moby_anim_blend(boss, 8, 0, 0);
            pvars->aim_state = 0;
            pvars->body_offset = 0.0f;
            pvars->retreating = 1;
            matrix_from_angles_xyz(pvars->quat, &zero_vector);
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups[pvars->moby_group];
                while ((pvars->moby_group & 0xFF) != 0xFF && moby_group_last_index >= pvars->moby_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->moby_group])) {
                    m = &((struct Moby *)moby_array)[*lp & 0x7FFF];
                    lp++;
                    if (m == 0) {
                        break;
                    }
                    m->mode_flags &= 0xFFBE;
                    m->mode_flags |= ((struct Cls_T *)m->pclass)->H044 & 0x1000;
                    m->collision = ((struct Cls_T *)m->pclass)->collision;
                    m->mode_flags &= 0xFFFD;
                }
            }
            pvars->ai_flags |= 1;
        }
        break;
    case 6:
        if (moby_state_entered(boss)) {
            moby_anim_blend(boss, 8, 0, 0);
        } else if (boss->class_byte == 1) {
            pvars->unk_BE8 = 1.5707964f;
            if (timer_tick_short(&pvars->cooldown)) {
                pvars->cooldown = 0x96;
                moby_set_phase(boss, 0xB);
            }
        }
        break;
    case 7:
        if (moby_state_entered(boss)) {
            weapon->rotation.z = 0.0f;
            hero_move_to(&boss_hero_goal_position, 0, -3.1400917f);
            pvars->body_offset = 0.0f;
            matrix_from_angles_xyz(pvars->quat, &zero_vector);
            pvars->timer = 0x166;
            pvars->cooldown = 0x11;
            pvars->attack_timer = 0x34;
            pvars->ai_flags |= 1;
        }
        boss_fire_homing_shot(boss, 0, 0, 0, 1);
        no_look_timer[0] = 3;
        break;
    case 8:
        if (moby_state_entered(boss)) {
            pvars->ai_flags &= 0xFE;
            camera_flythrough_reset(pvars->unk_D18);
            camera_flythrough_start(pvars->unk_D18);
        } else if (((pvars->ai_flags ^ 1) & 1) && camera_flythrough_ending(pvars->unk_D18)) {
            Cuboid *r;
            PathEnt_T *pa;

            weapon->rotation.z = 0.0f;
            tyhrranosis_boss_linked_moby_finish(&((struct Moby *)moby_array)[pvars->unk_CEC]);
            r = ((u8 *)cuboids + (pvars->cuboid_index4 << 7));
            hero_teleport(&r->position, &r->angles, 0, 0);
            r = ((u8 *)cuboids + (pvars->cuboid_index5 << 7));
            hero_move_to(&r->position, 0, r->angles.z);
            pa = map_path_table[pvars->path_index];
            boss->position = pa[pa[0].n].v;
            boss->rotation.z = 4.712389f;
            pvars->timer = 0x25;
            boss->mode_flags &= 0xFFBE;
            pvars->weapon_attached = 1;
            pvars->aim_angle = 0.0f;
            {
                u16 *lp;
                struct Moby *m;

                lp = moby_groups[pvars->moby_group];
                while ((pvars->moby_group & 0xFF) != 0xFF && moby_group_last_index >= pvars->moby_group && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == moby_groups[pvars->moby_group])) {
                    m = &((struct Moby *)moby_array)[*lp & 0x7FFF];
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
            pvars->path = 0;
            moby_anim_blend(boss, 8, 0, 0);
            pvars->body_offset = 0.0f;
            matrix_from_angles_xyz(pvars->quat, &zero_vector);
            pvars->ai_flags |= 1;
        } else if ((pvars->ai_flags & 1) && boss->class_byte == 1) {

            pvars->unk_BE8 = 0.43633232f;
            scratch.v = zero_vector;
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            {
                f32 t = angle_sub(boss->rotation.z, 1.701696f);

                angle_approach(&scratch.v, angle_sub(fast_atan2(hero.pos.x - weapon->position.x, hero.pos.y - weapon->position.y), t),
                              pvars->goal, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            pvars->aim_angle = scratch.v.x;
            matrix_from_angles_xyz(pvars->quat, &scratch.v);
            hero.look_lockout = 3;
            if (timer_tick_short(&pvars->timer)) {
                moby_set_phase(boss, 0xC);
            }
        }
        break;
    case 9:
        if (moby_state_entered(boss) || (boss->anim_flags & 2)) {
            moby_anim_blend(boss, 0, 0, 8);
            boss->anim_speed = 1.0f;
            if (boss->anim_flags & 2) {
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 10:
        if (moby_state_entered(boss) || (boss->anim_flags & 2)) {
            moby_anim_blend(boss, 8, 0, 8);
            boss->anim_speed = 0.5f;
            if (boss->anim_flags & 2) {
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 11:
        if (moby_state_entered(boss)) {
            moby_anim_blend(boss, 1, 0, 8);
            boss->anim_speed = 1.0f;
        }
        walker_step_in_place(boss);
        if (anim_frame_reached(boss, 12.833333f)) {
            moby_play_sound(1, 4, boss);
        }
        if (boss->anim_flags & 2) {
            class_sounds_stop(1, boss);
            pvars->ai_flags |= 2;
        }
    case 12:
        if (moby_state_entered(boss)) {
            moby_anim_blend(boss, 1, 0, 8);
            boss->anim_speed = 1.0f;
        }
        if (boss->cur_seq == 1) {
            walker_step_in_place(boss);
            if (anim_frame_reached(boss, 12.833333f)) {
                moby_play_sound(1, 4, boss);
            }
            if (boss->anim_flags & 2) {
                pvars->walker_flags &= ~0x404;
                class_sounds_stop(1, boss);
                moby_anim_blend(boss, 0xA, 0, 8);
                boss->anim_speed = 1.0f;
            }
        } else if (boss->cur_seq == 0xA) {
            f32 t = moby_anim_frame_number(boss);

            if (t >= 14.0f && t <= 22.0f) {
                boss->position.z += 0.6f;
            }
            if (boss->anim_flags & 2) {
                moby_anim_blend(boss, 8, 0, 0);
                boss->position.z = 340.0f;
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 13:
        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            boss->position.z = 340.0f;
            moby_anim_blend(boss, 6, 0, 8);
            boss->anim_speed = 1.0f;
        }
        if (boss->cur_seq == 6) {
            f32 t = moby_anim_frame_number(boss);

            if (t >= 9.0f && t <= 17.0f) {
                boss->position.z -= 0.6f;
            }
            boss_landing_dust(boss);
            boss_front_damage_push(boss);
            if (boss->anim_flags & 2) {
                moby_anim_blend(boss, 1, 0, 8);
                boss->anim_speed = 1.0f;
            }
        } else if (boss->cur_seq == 1) {
            walker_step_in_place(boss);
            if (anim_frame_reached(boss, 12.833333f)) {
                moby_play_sound(1, 4, boss);
            }
            if (boss->anim_flags & 2) {
                class_sounds_stop(1, boss);
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 14:
        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            walker_set_params(boss, 0.007f, 0.11000001f, 0.0050265486f, 0.041887905f);
            pvars->brake = 1.0f;
            moby_anim_blend(boss, 2, 0, 8);
            boss->anim_speed = 1.0f;
        }
        boss_front_damage(boss);
        boss_footstep_dust(boss, 0, boss_walk_first_footfall_frame, boss_walk_second_footfall_frame);
        pvars->arrive_radius = 4.0f;
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        pvars->arrive_radius = 1.0f;
        break;
    case 15:
        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            walker_set_params(boss, 0.014400001f, 0.24000001f, 0.010053097f, 0.08377581f);
            pvars->brake = 1.0f;
            moby_anim_blend(boss, 3, 0, 8);
            boss->anim_speed = 1.0f;
        }
        boss_front_damage(boss);
        boss_footstep_dust(boss, 1, boss_run_first_footfall_frame, boss_run_second_footfall_frame);
        pvars->arrive_radius = 4.0f;
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        pvars->arrive_radius = 1.0f;
        break;
    case 16:
        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->brake = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
        }
        pvars->arrive_radius = 4.0f;
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        pvars->arrive_radius = 1.0f;
        break;
    case 17:
        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->brake = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
        }
        if (pvars->path != 0) {
            pvars->arrive_radius = 4.0f;
            if (walker_follow_path(boss, pvars->path)) {
                pvars->ai_flags |= 2;
            }
            pvars->arrive_radius = 1.0f;
        } else if (pvars->aim_state != 2) {

            scratch.v.x = pvars->wander_x;
            scratch.v.y = pvars->wander_y;
            scratch.v.z = 340.0f;
            scratch.v.w = 0.0f;
            if (walker_step_facing_point(boss, &scratch.v)) {
                pvars->ai_flags |= 2;
            }
        }
        break;
    case 18: {

        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->brake = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
            pvars->wander_x = boss->position.x;
            pvars->wander_y = boss->position.y;
        }
        scratch.v.x = pvars->wander_x;
        scratch.v.y = pvars->wander_y;
        scratch.v.z = 340.0f;
        scratch.v.w = 0.0f;
        if (vec_distance_xy(&boss->position, &scratch.v) < pvars->arrive_radius) {
            f32 ang = rand_angle();
            f32 r = rand_range(5.0f, 10.0f);

            scratch.v.x = fast_cos(ang) * r;
            scratch.v.y = fast_sin(ang) * r;
            vec_add_ab(&scratch.v, &scratch.v, &boss_arena_center_late);
            if (!point_in_shape_group(&scratch.v, pvars->area_index2)) {
                scratch.v = boss_arena_center_late;
            }
            pvars->wander_x = scratch.v.x;
            pvars->wander_y = scratch.v.y;
        }
        walker_step_facing_point(boss, &scratch.v);
        break;
    }
    case 19:
        if (moby_state_entered(boss)) {
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            pvars->brake = 1.0f;
            moby_anim_blend(boss, 7, 0, 8);
            boss->anim_speed = 1.0f;
            walker_set_path(boss, pvars->path, pvars->path_point, pvars->path_point);
            walker_follow_path(boss, pvars->path);
            pvars->cooldown = 8;
            pvars->unk_D3C = 0.125f;
        }
        if (pvars->goal_distance > pvars->arrive_radius) {
            walker_follow_path(boss, pvars->path);
        } else if (!timer_tick_short(&pvars->cooldown)) {
            f32 t = (f32)pvars->cooldown * pvars->unk_D3C;

            scratch.v = pvars->path[pvars->path_end_point + 1].v;
            b.v = boss->position;
            math_lerp_vec4(&boss->position, &scratch.v, &b.v, t);
        } else {
            pvars->ai_flags |= 2;
        }
        break;
    case 20:
        if (moby_state_entered(boss)) {
            PathEnt_T *pa;

            boss->opacity = 0x80;
            pa = map_path_table[pvars->path_index];
            walker_set_path(boss, pa, pa[0].n - 1, 0);
            camera_scripted_set(0, &boss->position, &boss->rotation, 1, 0, 0);
            camera_set_class_data_byte_tyhrranosis(0, 1);
            boss->mode_flags |= 0x41;
            pvars->weapon_attached = 0;
            pvars->walker_flags |= 0x404;
            walker_set_params(boss, 0.007f, 0.11000001f, 0.0050265486f, 0.041887905f);
            pvars->timer = 0x64;
            pvars->shots_fired = 0;
            pvars->attack_timer = 0;
            help_slots.H1248C = 0;
            help_slots.H12498 = 0;
            help_slots.H12480 = 0;
            moby_play_sound(1, 4, boss);
            pvars->sound_slot = -1;
            pvars->unk_D60 = boss->rotation;
        }
        hero.look_lockout = 3;
        boss_chase_camera_update(boss);
        boss_set_chase_speed(boss);
        if (boss->class_byte != 0xA) {
            moby_set_phase(boss, 0xA);
        }
        if (timer_tick_short(&pvars->timer) && pvars->sound_slot == -1) {
            class_sounds_stop(1, boss);
            pvars->sound_slot = moby_play_sound(8, 4, boss);
        }
        if (hero.pos.x > 265.0f && timer_tick_short(&pvars->attack_timer)) {
            if (help_slots.H1248C == 0) {
                if (!(help_slots.unk_1040 & (1 << level_current))) {
                    help_show(0x1861, 0x15A);
                }
            } else if (help_slots.H12498 == 0) {
                if (!(help_slots.unk_104C & (1 << level_current))) {
                    help_show(0x1862, 0x15B);
                }
            } else if (help_slots.H12480 == 0 && !(help_slots.unk_1034 & (1 << level_current))) {
                help_show(0x1860, 0x159);
            }
            pvars->attack_timer = 0x96;
        }
        if (walker_follow_path(boss, pvars->path)) {
            pvars->ai_flags |= 2;
        }
        break;
    case 21: {
        s32 n;
        f32 t;

        if (moby_state_entered(boss)) {
            pvars->walker_flags &= ~0x404;
            walker_set_params(boss, 0.008400001f, 0.14000002f, 0.0050265486f, 0.041887905f);
            pvars->brake = 1.0f;
            moby_anim_blend(boss, 9, 0, 8);
            boss->anim_speed = 0.75f;
        }
        n = 0;
        t = moby_anim_frame_number(boss);
        pvars->arrive_radius = 4.0f;
        if (t > 0.0f && t < 31.0f) {
            n = walker_follow_path(boss, pvars->path);
            boss_front_damage(boss);
        } else if (t > 31.0f && t < 40.0f) {
            walker_step_in_place(boss);
            boss_stomp_damage(boss);
            boss_front_damage(boss);
        } else if (t > 40.0f && t < 54.0f) {
            n = walker_follow_path(boss, pvars->path);
            boss_front_damage(boss);
        } else if (t > 54.0f && t < 71.0f) {
            walker_step_in_place(boss);
            boss_stomp_damage(boss);
            boss_front_damage(boss);
        } else if (t > 71.0f) {
            n = walker_follow_path(boss, pvars->path);
            boss_front_damage(boss);
        }
        if (n) {
            u8 *x = boss->behavior < 4 ? pvars->unk_C80 : pvars->unk_C9C;
            u8 *tb = boss->behavior < 4 ? boss_path_links_five : boss_path_links_ten;

            boss_redirect_walker(boss, x, boss->behavior < 4 ? 5 : 10, tb);
        }
        pvars->arrive_radius = 1.0f;
        if (boss->anim_flags & 2) {
            pvars->ai_flags |= 2;
        }
        break;
    }
    case 22: {
        s32 n;

        if (moby_state_entered(boss)) {
            pvars->heavy_hit_share = 1.5f;
        }
        n = enemy_knockback_update(boss, pvars->unk_D0);
        if (((n & 1) || pvars->health <= 0.0f) && hero.health > 0 && hero.state != 0x6A && hero.state != 0x7D) {
            boss_defeat(boss);
        } else if (n & 2) {
            pvars->heavy_hit_share = 0.05f;
            moby_set_state(boss, boss->prev_state, -1);
        }
        break;
    }
    case 23: {
        s32 n;

        if (moby_state_entered(boss)) {
            pvars->heavy_hit_share = 1.5f;
        }
        n = enemy_knockback_update(boss, pvars->unk_D0);
        if ((n & 1) || pvars->health <= 0.0f) {
            boss_defeat(boss);
        } else if (n & 2) {
            pvars->heavy_hit_share = 0.05f;
            moby_set_state(boss, boss->prev_state, -1);
        }
        break;
    }
    }

    switch (boss->class_byte) {
    case 1:
        if (moby_phase_entered(boss) || (weapon->anim_flags & 2)) {
            moby_anim_blend(weapon, 0, 0, 4);
        }
        break;
    case 2:
        if (moby_phase_entered(boss) || (weapon->anim_flags & 2)) {
            moby_anim_blend(weapon, 0, 0, 4);
        }
        if (boss_leave_aim_pose(boss)) {
            pvars->ai_flags |= 4;
            moby_set_phase(boss, 1);
        }
        break;
    case 3:
    case 4: {
        vu0_v4 *p;

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 2;
            pvars->sweeps_done = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            vec_sub_ab(&scratch.v, &weapon->position, hero_position);
            pvars->sweep_direction = vec3_dot(&weapon->matrix[1], &scratch.v) > 0.0f ? -1 : 1;
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            {
                f32 t = angle_sub(boss->rotation.z, 1.5707964f);

                angle_approach(&scratch.v, angle_sub(fast_atan2(hero.pos.x - weapon->position.x, hero.pos.y - weapon->position.y), t),
                              pvars->goal, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_sweep_aim(boss);
            boss_fire_bolts(boss, boss->class_byte == 4, 0);
            pvars->ai_flags |= 4;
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

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 2;
            pvars->sweeps_done = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            b.v = boss->behavior < 4 ? boss_arena_center_early : boss_arena_center_late;
            vec_sub_ab(&e.v, &weapon->position, &b.v);
            f.v.x = pvars->wander_x;
            f.v.y = pvars->wander_y;
            f.v.z = 340.0f;
            f.v.w = 0.0f;
            vec_sub_ab(&f.v, &f.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                g.v.x = fast_cos(ang);
                g.v.y = fast_sin(ang);
                g.v.z = 0.0f;
                r0 = vec3_dot(&g.v, &e.v);
                r1 = vec3_dot(&g.v, &f.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = angle_add((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            angle_approach(&scratch.v, angle_sub(boss->rotation.z, best), pvars->goal, 0.0050265486f, 0.0050265486f,
                              0.50265485f, 0);
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_fire_bolts(boss, boss->class_byte == 6, 0);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 7: {

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 0x25;
            pvars->shots_fired = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            moby_anim_blend(weapon, 0, 0, 8);
        }
        scratch.v = zero_vector;
        scratch.v.y = -0.017453292f;
        scratch.v.x = pvars->aim_angle;
        angle_approach(&scratch.v,
                          angle_sub(fast_atan2(hero.pos.x - weapon->position.x, hero.pos.y - weapon->position.y), boss->rotation.z),
                          pvars->goal, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
        pvars->aim_angle = scratch.v.x;
        if (boss_enter_aim_pose(boss, &scratch.v)) {
            matrix_from_angles_xyz(pvars->quat, &scratch.v);
            boss_fire_homing_shot(boss, 0, 0, 0, 0);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 8: {
        vu0_v4 *p;

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 0x25;
            pvars->sweeps_done = 0;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            vec_sub_ab(&scratch.v, &weapon->position, hero_position);
            pvars->sweep_direction = vec3_dot(&weapon->matrix[1], &scratch.v) > 0.0f ? -1 : 1;
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            {
                f32 t = angle_sub(boss->rotation.z, 1.5707964f);

                angle_approach(&scratch.v, angle_sub(fast_atan2(hero.pos.x - weapon->position.x, hero.pos.y - weapon->position.y), t),
                              pvars->goal, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_sweep_aim(boss);
            boss_fire_homing_shot(boss, 0, 0, 0, 1);
            pvars->ai_flags |= 4;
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

        if (moby_phase_entered(boss)) {
            pvars->cooldown = 0x25;
            if (pvars->aim_state == 0) {
                pvars->aim_angle = 0.0f;
            }
            moby_anim_blend(weapon, 0, 0, 8);
        }
        p = 0;
        if (pvars->aim_state == 2) {
            scratch.v = zero_vector;
            b.v = boss->behavior < 4 ? boss_arena_center_early : boss_arena_center_late;
            vec_sub_ab(&c.v, &weapon->position, &b.v);
            d.v.x = pvars->wander_x;
            d.v.y = pvars->wander_y;
            d.v.z = 340.0f;
            d.v.w = 0.0f;
            vec_sub_ab(&d.v, &d.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                e.v.x = fast_cos(ang);
                e.v.y = fast_sin(ang);
                e.v.z = 0.0f;
                r0 = vec3_dot(&e.v, &c.v);
                r1 = vec3_dot(&e.v, &d.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = angle_add((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            scratch.v.y = -0.017453292f;
            scratch.v.x = pvars->aim_angle;
            angle_approach(&scratch.v, angle_sub(boss->rotation.z, best), pvars->goal, 0.0050265486f, 0.0050265486f,
                              0.50265485f, 0);
            p = &scratch.v;
            pvars->aim_angle = scratch.v.x;
        }
        if (boss_enter_aim_pose(boss, p)) {
            boss_fire_homing_shot(boss, 0, 0, 0, 0);
            pvars->ai_flags |= 4;
        }
        break;
    }
    case 10:
        if (moby_phase_entered(boss)) {
            pvars->shots_fired = 0;
            pvars->cooldown = 0x25;
            moby_anim_blend(weapon, 4, 0, 0);
        }
        if (pvars->shots_fired >= 2) {
            s32 n = boss_is_hero_close_ahead(boss);

            if (rand_below(5) || n) {
                boss_fire_homing_shot(boss, 0, (n ^ 1) & 0xFF, n, 0);
                break;
            }
        }
        boss_fire_homing_shot(boss, 0, 0, 0, 1);
        break;
    case 11:
        if (moby_phase_entered(boss)) {
            moby_anim_blend(weapon, 0, 0, 8);
        }
        pvars->unk_BE8 = 1.5707964f;
        if (anim_frame_reached(weapon, 2.0f)) {
            boss_fire_homing_shot(boss, 1, 0, 0, 0);
        } else if (anim_frame_reached(weapon, 10.0f)) {
            moby_anim_blend(weapon, (weapon->prev_seq ^ 3) ? 3 : 4, 0, 8);
        }
        break;
    case 12:
        if (moby_phase_entered(boss)) {
            pvars->sweeps_done = 0;
            pvars->sweep_direction = -1;
            moby_anim_blend(weapon, 3, 0, 8);
        }
        if (pvars->sweeps_done == 0) {
            pvars->unk_BE8 = 0.43633232f;
            boss_sweep_aim(boss);
            if (anim_frame_reached(weapon, 2.0f)) {
                boss_fire_homing_shot(boss, 0, 0, 0, 1);
            } else if (anim_frame_reached(weapon, 10.0f)) {
                moby_anim_blend(weapon, (weapon->prev_seq ^ 3) ? 3 : 4, 0, 8);
            }
        } else {

            scratch.v = zero_vector;
            scratch.v.y = 0.0f;
            scratch.v.x = pvars->aim_angle;
            angle_approach(&scratch.v, scratch.v.y, pvars->goal, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            pvars->aim_angle = scratch.v.x;
            matrix_from_angles_xyz(pvars->quat, &scratch.v);
        }
        break;
    case 14:
        break;
    }

    if (pvars->health <= 0.0f && hero.health > 0 && hero.state != 0x6A && hero.state != 0x7D) {
        boss_defeat(boss);
    }
    moby_update_bounds(boss);
    if (pvars->aim_state == 1) {
        boss->bsphere.z += pvars->body_offset * 0.5f;
    }
}
/* localdecomp:end func_L09_003B8580 */

/* localdecomp:start func_L09_003BBB58 */
__asm__(".extern D_L09_001E009C, 16");
extern void fill_words(void *, s32, s32);
extern void joint_layer_hook(void *, s32, void *);

/* One-time set-up of the boss while its state is still 0: fills its enemy data, walker settings
   and joint layers, scales its health by a percentage (probably chosen by the attempt number)
   and attaches the weapon. Returns 1 if it ran, 0 if the boss was already set up. */
s32 boss_init(struct Moby *boss) {
    struct BossVars *pvars;
    u8 *weapon;
    struct StoryFlag *g;
    s32 i;
    if (boss->state != 0) {
        return 0;
    }
    pvars = boss->pvar;
    pvars->flags = 0;
    boss->collision = boss->pclass->collision;
    boss->mode_flags |= 0x2004;
    boss->update_dist = boss->draw_dist = 200;
    pvars->probe_range = 0.5f;
    pvars->probe_offset = 0.5f;
    pvars->repel = 0.15f;
    pvars->behavior = 0xFF;
    pvars->light_hit_sequence = 0xFF;
    pvars->heavy_hit_sequence = 4;
    pvars->state = 0x16;
    pvars->death_sequence = 4;
    pvars->finish_frame = 0xFF;
    pvars->death_stop_frame = 6;
    pvars->death_end_frame = 0x10;
    pvars->no_flinch = 1;
    pvars->heavy_hit_share = 0.05f;
    pvars->walker.clearance = 1.5f;
    pvars->unk_EC = 0;
    pvars->unk_F0 = 0;
    pvars->unk_F4 = 0;
    pvars->unk_F8 = 0;
    pvars->unk_FC = 0;
    pvars->light_hit_key = 0;
    pvars->heavy_hit_key = 0;
    pvars->death_key = 0;
    pvars->walker.radius = 1.0f;
    pvars->walker.step_up = 1.0f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.max_slope = 1.30899692f;
    pvars->walker.turn_limit = 1.04719758f;
    pvars->walker.gravity = 0.00392f;
    pvars->walker.stop_distance = 1.0f;
    pvars->walker.flags |= 2;
    pvars->damage.aim_height = 2.5f;
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 3;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;
    if (pvars->damage.max_health == 0 || pvars->damage.health <= *(f32 *)&pvars->unk_EC) {
        pvars->damage.max_health = 500;
        pvars->damage.health = 500.0f;
    }
    g = story_flags;
    if (g->unk_3C == 0) {
        g->unk_3C |= 1;
        objectives_refresh_all();
    }
    for (i = 0; i < 8; i++) {
        if ((u32)i < 8 && ((story_flags[0x3C] >> i) & 1)) {
            pvars->damage.health = pvars->damage.health * ((f32)((u8 *)pvars + i)[0xD44] * 0.01f);
            pvars->damage.max_health = pvars->damage.health;
            break;
        }
    }
    if (pvars->damage.damage == 0) {
        pvars->damage.damage = 3;
    }
    if (pvars->damage.damage2 == 0) {
        pvars->damage.damage2 = 2;
    }
    if (pvars->damage.damage3 == 0) {
        pvars->damage.damage3 = 5;
    }
    pvars->damage.look_distance = 0x28;
    pvars->damage.look_height = 0x60;
    fill_words(pvars->unk_280, 0, 0x480);
    fill_words(&pvars->layer_B80, 0, 0x80);
    fill_words(&pvars->layer_C00, 0, 0x40);
    joint_layer_hook(boss, 0x33, &pvars->layer_C00);
    fill_words(&pvars->layer_C00.rotation, 0, 0x40);
    joint_layer_hook(boss, 0x32, &pvars->layer_C00.rotation);
    weapon = moby_array + (pvars->moby_index << 8);
    if (weapon != 0) {
        moby_anim_blend(weapon, 0, 0, 0);
        pvars->unk_D2C = 1;
    }
    pvars->unk_D40 = 1;
    pvars->timer = 6000;
    pvars->unk_D41 = 0;
    pvars->unk_D43 = pvars->damage.health / 250.0f - 1.0f;
    moby_anim_blend(boss, 8, 0, 0);
    moby_set_state(boss, 1, 0);
    moby_set_phase(boss, 0);
    return 1;
}
/* localdecomp:end func_L09_003BBB58 */

/* localdecomp:start func_L09_003BBF10 */
__asm__(".extern D_L09_001E009C, 16");
__asm__(".extern D_L09_001E2B80, 16");
extern s32 D_L09_001E00D8_sda;
extern s32 boss_init(struct Moby *);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void boss_attach_weapon(u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Work done every frame before the boss's own states: set-up, camera distance, health gauge,
   incoming hits, item machines and joint layer. A hit cannot take health below the current phase
   threshold in one go. Returns 1 on the set-up frame, else 0. */
s32 boss_common_update(struct BossCommonBoss *boss) {
    struct BossVars *pvars;
    struct BossCommonBoss *weapon;
    u16 *member;
    u8 *machine;
    u8 saved_previous_state;
    if (boss_init(boss) != 0) {
        return 1;
    }
    pvars = boss->pvars;
    weapon = moby_array + (pvars->moby_index << 8);
    {
        struct CameraTransformTyhrranosi *g = camera_transform_tyhrranosis;
        if (g->boss != 0) {
            camera_set_distance(0, 0, 7.7f, 0.003f);
            camera_set_tilt(0, 0.0755727515f);
        }
    }
    if ((boss->unk_34 ^ 1) & 1) {
        hud_l01_health_gauge_show(9, 0, pvars->damage.health / (f32)pvars->damage.max_health);
        if ((boss->unk_34 ^ 1) & 1) {
            struct MobyHit *hit;
            saved_previous_state = boss->saved_previous_state;
            hit = damage_queue_get(boss, -1, 0);
            if (hit != 0) {
                f32 health = pvars->damage.health;
                f32 health_after = health - hit->damage;
                f32 threshold = (f32)pvars->damage.max_health * pvars->unk_D4C;
                if (health_after < threshold) {
                    hit->damage = health - threshold + 1.0f;
                }
                if (rand_below(5) == 0) {
                    moby_play_sound(7, 0, boss);
                }
            }
            enemy_take_hit(boss, pvars->unk_D0, 0, 0, 0);
            if ((u8)(boss->saved_previous_state - 0x16) < 2) {
                boss->saved_previous_state = saved_previous_state;
            }
        }
    }
    if (weapon != 0) {
        if (pvars->unk_D2C != 0) {
            boss_attach_weapon(boss);
        }
        weapon->light = boss->light;
    }
    if (pvars->damage.health > 0.0f) {
        if (timer_tick_short(&pvars->timer) != 0 || pvars->damage.health / 250.0f < (f32)pvars->unk_D43) {
            for (member = moby_groups[pvars->moby_group];
                 (pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= D_L09_001E00D8_sda && member != 0 &&
                 ((s16)member[-1] >= 0 || member == moby_groups[pvars->moby_group]);
                 member++) {
                machine = moby_array + ((*member & 0x7FFF) << 8);
                if (machine == 0) {
                    break;
                }
                item_machine_request_item(machine, 0);
            }
            pvars->timer = 6000;
            if (pvars->damage.health / 250.0f < (f32)pvars->unk_D43) {
                pvars->unk_D43--;
            }
        }
    }
    if (boss->in_view != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis, &boss->unk_00[16]) < 4096.0f) {
            moby_ground_probe(boss);
            boss->shadow_range = 0x3C;
        }
    }
    joint_layer_drive(boss, &pvars->layer_B80, 1, 0.0432000011f, 0.432000041f);
    return 0;
}
/* localdecomp:end func_L09_003BBF10 */

/* localdecomp:start func_L09_003BC288 */
__asm__(".extern D_L09_001E009C, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vendor_stock_add(s32);
extern void moby_set_triggered(void *, s32);
extern void progress_flag_set(s32);
extern void moby_killed(void *, s32, s32);

/* The boss's defeat: if the hero still has health, removes the weapon with a large explosion,
   unlocks a vendor item, sets a progress flag, awards the kill and switches the boss to
   sub-state 9. */
void boss_defeat(struct Moby *boss) {
    struct BossDefeatVars *pvars = boss->pvar;
    u8 *weapon = moby_array + (pvars->moby_index << 8);
    struct Hero *ratchet;
    if (boss->unk_7F != 0) {
        return;
    }
    ratchet = &hero;
    if (ratchet->health > 0
        && ratchet->state != 0x6A && ratchet->state != 0x7D) {
        ratchet->invulnerable_frames = 0x96;
        moby_remove(weapon);
        explosion_spawn(weapon + 0x10, 0, 5, 5, 5, 5, 10, 1, 1.3f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        tyhrranosis_boss_defeated_flag[0] = 1;
        objectives_refresh_all();
        vendor_stock_add(0x67);
        moby_set_triggered(moby_array + (pvars->moby_index2 << 8), 1);
        progress_flag_set(pvars->unk_D5C);
        moby_killed(boss, 0, 3);
        moby_set_state(boss, 1, 9);
        moby_set_phase(boss, 0);
    }
}
/* localdecomp:end func_L09_003BC288 */

/* localdecomp:start func_L09_003BC450 */
extern PathSearchEntry boss_route_legs[];
__asm__(".extern D_L09_0021E640, 16");
extern void route_seed_open_list(struct Moby *, PathSearchEntry *, PathSearchEntry *, s32 *, s32, s32 *, s32 *, vu0_v4 *);
extern s32 route_search_step(void *, void *, void *, s32 *, void *, s32 *);
extern void route_store_result(PathSearchEntry *, PathSearchEntry *, PathSearchEntry *, s32 *);
extern void boss_follow_route(u8 *, s32 *, s32, s32 *, s32);

/* Plans a route for the boss over its paths with an A* search and starts it on the first leg.
   Mode 0 aims at the hero, mode 1 at the path point farthest from the hero, mode 2 at a random
   point of one path. */
void boss_plan_route(u8 *boss, s32 path_ids, s32 path_count, s32 links, s32 mode) {
    PathSearchEntry open[10];
    PathSearchEntry closed[10];
    vu0_v4 target;
    PathSearchEntry goal;
    s32 next_id;
    s32 i;
    s32 j;
    s32 k;
    s32 best_point;
    f32 best_distance;
    f32 distance;
    f32 farthest;
    s32 *p;
    s32 *q;

    next_id = 0;
    for (k = 0; k < 10; k++) {
        closed[k].id.index = -1;
        open[k].id.index = -1;
        closed[k].node = -1;
        boss_route_legs[k].id.index = -1;
        boss_route_legs[k].node = -1;
        open[k].node = -1;
        closed[k].entry = -1;
        boss_route_legs[k].entry = -1;
        open[k].entry = -1;
        closed[k].exit = -1;
        boss_route_legs[k].exit = -1;
        open[k].exit = -1;
        closed[k].parent.index = -1;
        boss_route_legs[k].parent.index = -1;
        open[k].parent.index = -1;
        open[k].h = 0;
        open[k].g = 0;
        open[k].f = 0;
        closed[k].h = 0;
        closed[k].g = 0;
        closed[k].f = 0;
        boss_route_legs[k].f = boss_route_legs[k].g = boss_route_legs[k].h = 0;
    }
    if (mode == 0) {
        target = *(vu0_v4 *)hero_position;
    } else if (mode == 1) {
        farthest = 0.0f;
        for (i = 0; i < path_count; i++) {
            p = map_path_table[((s32 *)path_ids)[i]];
            best_point = -1;
            best_distance = 0.0f;
            for (j = 0; j < *p; j++) {
                distance = vec_distance_xy(hero_position, (u8 *)p + 0x10 + j * 16);
                if (best_distance < distance) {
                    best_distance = distance;
                    best_point = j;
                }
            }
            if (farthest < best_distance) {
                farthest = best_distance;
                target = ((vu0_v4 *)p)[best_point + 1];
            }
        }
    } else if (mode == 2) {
        q = map_path_table[((s32 *)path_ids)[path_count]];
        target = ((vu0_v4 *)q)[rand_below(*q) + 1];
    }
    /* Seed the open list, expand until the goal is reached or the search fails, then keep the
       chain of legs. */
    route_seed_open_list(boss, &goal, open, (s32 *)path_ids, path_count, (s32 *)links, &next_id, &target);
    while (route_search_step(&goal, open, closed, (s32 *)path_ids, (void *)links, &next_id) == 0) {
    }
    route_store_result(&goal, open, closed, (s32 *)links);
    boss_follow_route(boss, (s32 *)path_ids, path_count, (s32 *)links, mode);
}
/* localdecomp:end func_L09_003BC450 */

/* localdecomp:start func_L09_003BC790 */

/* Plans a new route towards the hero and restarts the reroute timer with a random delay of 5 to
   10 units of 50 ticks. The last argument is ignored. */
void boss_replan_to_hero(struct Moby *boss, s32 path_ids, s32 path_count, s32 links, s32 a4) {
    struct BossReplanToHeroVars *pvars = boss->pvar;
    boss_plan_route(boss, path_ids, path_count, links, 0);
    pvars->timer = (f32)rand_int(5, 10) * 50.0f;
}
/* localdecomp:end func_L09_003BC790 */

/* localdecomp:start func_L09_003BC7F0 */
typedef struct {
    s8 start_neighbors[4];
    u8 start_flags[4];
    s8 end_neighbors[4];
    u8 end_flags[4];
} PathExits;

/* Seed the route search from nearby path endpoints, or from both directions of the current path. */
void route_seed_open_list(struct Moby *moby, PathSearchEntry *goal, PathSearchEntry *open,
                       s32 *path_ids, s32 path_count, s32 *links, s32 *next_id, vu0_v4 *target)
{
    extern s32 path_nearest_point(void *, void *, u8);
    extern s32 route_estimate_cost(s32, s32, s8 *, s32 *);
    vu0_v4 probe;
    struct RouteSeedOpenListVars *pvars = moby->pvar;
    s32 *path, *testpath, *edgepath;
    s32 i, n, node, step;
    s32 near_node;
    s32 *near_path;
    f32 best, distance, dot;
    s8 *neighbors;
    u8 *flags;

    best = 99999997952.0f;
    for (i = 0; i < path_count; i++) {
        near_path = map_path_table[path_ids[i]];
        probe = moby->position;
        near_node = path_nearest_point(&probe, near_path, 0);
        distance = vec_distance_xy(&moby->position, &((SplinePath *) near_path)->points[near_node]);
        if (distance < best) {
            goal->node = near_node;
            best = distance;
            goal->id.index = i;
        }
    }
    best = 99999997952.0f;
    for (i = 0; i < path_count; i++) {
        near_path = map_path_table[path_ids[i]];
        probe = *target;
        near_node = path_nearest_point(&probe, near_path, 0);
        distance = vec_distance_xy(target, &((SplinePath *) near_path)->points[near_node]);
        if (distance < best) {
            goal->exit = near_node;
            best = distance;
            goal->entry = i;
        }
    }

    testpath = map_path_table[path_ids[goal->id.index]];
    if ((goal->node == 0 || goal->node == testpath[0] - 1) &&
        pvars->start_point == goal->node && pvars->goal_distance <= pvars->stop_distance) {
        if (goal->node == 0) {
            neighbors = ((PathExits *)links)[goal->id.index].start_neighbors;
            flags = ((PathExits *)links)[goal->id.index].start_flags;
        } else {
            neighbors = ((PathExits *)links)[goal->id.index].end_neighbors;
            flags = ((PathExits *)links)[goal->id.index].end_flags;
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            if (neighbors[i] == -1) {
                continue;
            }
            edgepath = map_path_table[neighbors[i]];
            open[n].id.index = (*next_id)++;
            open[n].node = neighbors[i];
            open[n].entry = flags[i] ? 0 : *edgepath - 1;
            open[n].exit = (open[n].node == goal->entry) ? goal->exit : (flags[i] ? *edgepath - 1 : 0);
            open[n].parent = (PathSearchId){ .index = -1 };
            open[n].g = (open[n].node == goal->entry) ? (flags[i] ? goal->exit : *edgepath - goal->exit - 1) : *edgepath;
            open[n].h = route_estimate_cost(open[n].node, open[n].exit, (s8 *)goal, path_ids);
            open[n].f = open[n].g + open[n].h;
            n++;
        }
        return;
    }

    path = map_path_table[path_ids[goal->id.index]];
    vec_sub_ab(&probe, &moby->position, &((SplinePath *) path)->points[goal->node]);
    probe.z = 0.0f;
    best = vec3_dot(moby->matrix, &probe);
    step = -1;
    if (goal->node < path[0] - 1) {
        step = 1;
    }
    probe = zero_vector;
    vec_sub_ab(&probe, &moby->position, &((SplinePath *) path)->points[(goal->node + step)]);
    dot = vec3_dot(moby->matrix, &probe);
    {
        PathSearchEntry *second = &open[1];
        open[0].node = second->node = goal->id.index;
        open[0].parent = second->parent = (PathSearchId){ .index = -1 };
    }
    open[0].id.index = (*next_id)++;
    open[1].id.index = (*next_id)++;
    if (step > 0) {
        open[0].exit = *(u8 *)path - 1;
    } else {
        open[0].exit = 0;
    }
    if (step <= 0) {
        open[1].exit = *(u8 *)path - 1;
    } else {
        open[1].exit = 0;
    }
    if (best < 0.0f) {
        open[0].entry = goal->node;
        if (dot < 0.0f) {
            open[1].entry = goal->node + step;
        } else {
            open[1].entry = goal->node;
        }
    } else {
        open[0].entry = goal->node + step;
        if (dot < 0.0f) {
            open[1].entry = goal->node + step;
        } else {
            open[1].entry = goal->node;
        }
    }
    if (goal->id.index == goal->entry) {
        if (step > 0 ? (open[0].entry <= goal->exit && goal->exit <= open[0].exit)
                     : (open[0].entry >= goal->exit && goal->exit >= open[0].exit))
            open[0].exit = goal->exit;
        else if (step < 0 ? (open[1].entry <= goal->exit && goal->exit <= open[1].exit)
                          : (open[1].entry >= goal->exit && goal->exit >= open[1].exit))
            open[1].exit = goal->exit;
    }
    open[0].g = abs_asm(open[0].exit - open[0].entry);
    {
        s32 cost = route_estimate_cost(open[0].node, open[0].exit, (s8 *)goal, path_ids);
        open[0].f = open[0].g + cost;
        open[1].g = abs_asm(open[1].exit - open[1].entry);
        open[0].h = cost;
    }
    node = route_estimate_cost(open[1].node, open[1].exit, (s8 *)goal, path_ids);
    node++;
    open[1].h = node;
    open[1].f = open[1].g + node;
}
/* localdecomp:end func_L09_003BC7F0 */

/* localdecomp:start func_L09_003BCE10 */
typedef struct {
    s8 neighbors[4];
    u8 fl0[4];
    s8 neighbors2[4];
    u8 fl1[4];
} PathLinks;

__asm__(".extern D_L09_0021E640, 16");
extern s32 route_estimate_cost(s32, s32, s8 *, s32 *);

/* One step of the A* search over the paths: moves the cheapest open entry to the closed list and
   adds or improves its neighbors. Returns 1 when the goal is in the open list, -1 when the
   search cannot continue and 0 to call again. */
s32 route_search_step(void *goal, void *openv, void *closedv, s32 *path_ids, void *nodes, s32 *counter) {
    s8 *goal_bytes = goal;
    PathSearchEntry *open = openv;
    PathSearchEntry *closed = closedv;
    PathLinks *links = nodes;
    PathSearchEntry current;
    s8 *neighbors;
    u8 *flags;
    s32 *point_count;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    u8 best;
    s32 idx;
    s32 nothing_open;
    s32 closed_full;
    s32 found;
    s32 in_open;
    s32 slot;

    closed_full = 1;
    best = 100;
    idx = -1;
    nothing_open = 1;
    for (i = 0; i < 10; i++) {
        if (open[i].node != -1 && open[i].f < best) {
            current = open[i];
            best = current.f;
            idx = i;
            nothing_open = 0;
        }
    }
    if (nothing_open) {
        return -1;
    }
    for (n = 0; n < 10; n++) {
        if (open[n].node == goal_bytes[2] && open[n].exit == goal_bytes[3]) {
            return 1;
        }
    }
    for (j = 0; j < 10; j++) {
        if (closed[j].node == -1) {
            closed_full = 0;
            closed[j] = current;
            open[idx].id.index = -1;
            open[idx].node = -1;
            open[idx].entry = -1;
            open[idx].exit = -1;
            open[idx].h = 0;
            open[idx].parent.index = -1;
            open[idx].g = 0;
            open[idx].f = 0;
            break;
        }
    }
    if (closed_full) {
        return -1;
    }
    if (current.exit == 0) {
        neighbors = links[current.node].neighbors;
        flags = links[current.node].fl0;
    } else {
        neighbors = links[current.node].neighbors2;
        flags = links[current.node].fl1;
    }
    for (k = 0; k < 4; k++) {
        if (neighbors[k] == -1) {
            continue;
        }
        point_count = map_path_table[path_ids[neighbors[k]]];
        found = 0;
        for (j = 0; j < 10; j++) {
            if (neighbors[k] == closed[j].node
                && closed[j].exit == (neighbors[k] == goal_bytes[2] ? goal_bytes[3] : (flags[k] ? *point_count - 1 : 0))) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        in_open = 0;
        slot = -1;
        for (n = 0; n < 10; n++) {
            if (neighbors[k] == open[n].node
                && open[n].exit == (neighbors[k] == goal_bytes[2] ? goal_bytes[3] : (flags[k] ? *point_count - 1 : 0))) {
                slot = n;
                in_open = 1;
                break;
            }
            if (open[n].node == -1 && slot == -1) {
                slot = n;
            }
        }
        if (!in_open) {
            open[slot].id.index = (*counter)++;
            open[slot].node = neighbors[k];
            open[slot].entry = flags[k] ? 0 : *point_count - 1;
            open[slot].exit = (open[slot].node == goal_bytes[2]) ? goal_bytes[3] : (flags[k] ? *point_count - 1 : 0);
            open[slot].parent.encoded = current.id.encoded;
            open[slot].g = (open[slot].node == goal_bytes[2]) ? current.g + (flags[k] ? goal_bytes[3] : *point_count - goal_bytes[3] - 1) : current.g + *point_count;
            open[slot].h = route_estimate_cost(open[slot].node, open[slot].exit, goal_bytes, path_ids);
            open[slot].f = open[slot].g + open[slot].h;
        } else if (((open[slot].node == goal_bytes[2]) ? current.g + (flags[k] ? goal_bytes[3] : *point_count - goal_bytes[3] - 1) : current.g + *point_count) < open[slot].g) {
            open[slot].entry = flags[k] ? 0 : *point_count - 1;
            open[slot].parent.encoded = current.id.encoded;
            open[slot].g = (open[slot].node == goal_bytes[2]) ? current.g + (flags[k] ? goal_bytes[3] : *point_count - goal_bytes[3] - 1) : current.g + *point_count;
            open[slot].h = route_estimate_cost(open[slot].node, open[slot].exit, goal_bytes, path_ids);
            open[slot].f = open[slot].g + open[slot].h;
        }
    }
    for (i = 0; i < 10; i++) {
        if (open[i].node == goal_bytes[2] && open[i].exit == goal_bytes[3]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L09_003BCE10 */
